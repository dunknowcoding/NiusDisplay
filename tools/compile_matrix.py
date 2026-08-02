#!/usr/bin/env python3
"""Compile NiusDisplay across every available toolchain.

This is the honest measure of the word "universal": a target counts as
supported only when it appears here with a PASS. Run it from the repo root:

    python tools/compile_matrix.py                                  # everything ready
    python tools/compile_matrix.py --group arduino
    python tools/compile_matrix.py --sketch examples/st7789_hello_basic

Toolchains marked "blocked" in tools/toolchains.json are reported as SKIP
with their reason, never silently omitted.
"""

from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
LOCK = None

# Every artefact this run produces lives under a directory named for THIS
# process. The machine also runs other arduino-cli and MSYS work, so nothing
# here may share a path with anything outside this run.
RUN_ID = f"r{os.getpid()}"
CFG = REPO / "tools" / "toolchains.json"
WORK = REPO / "_work" / "matrix"
MSYS_BASH = os.environ.get("MSYS_BASH", "bash")

PASS, FAIL, SKIP = "PASS", "FAIL", "SKIP"

# A sketch that exercises exactly the C++ the NiusDisplay facade relies on:
# abstract base, virtual dispatch, templates, member init lists. If a
# toolchain cannot build this, it cannot host the library.
SMOKE_INO = """\
#include <Arduino.h>

class Surface {
public:
  virtual ~Surface() {}
  virtual void pixel(int x, int y, unsigned int c) = 0;
  void box(int x, int y, int w, int h, unsigned int c) {
    for (int j = 0; j < h; j++)
      for (int i = 0; i < w; i++) pixel(x + i, y + j, c);
  }
};

template <typename T> struct Buf { T v; Buf(T a) : v(a) {} T get() const { return v; } };

class Dummy : public Surface {
  unsigned char acc;
public:
  Dummy() : acc(0) {}
  void pixel(int x, int y, unsigned int c) { acc ^= (unsigned char)(x + y + c); }
  unsigned char value() const { return acc; }
};

static Dummy surf;
static Buf<int> buf(7);

void setup() { surf.box(0, 0, 8, 8, 0xF800); }
void loop()  { surf.box(1, 1, 2, 2, (unsigned int)(surf.value() + buf.get())); }
"""

SMOKE_CPP = """\
class Surface {
public:
  virtual ~Surface() {}
  virtual void pixel(int x, int y, unsigned c) = 0;
  void box(int x, int y, int w, int h, unsigned c) {
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) pixel(x + i, y + j, c);
  }
};
template <typename T> struct Buf { T v; Buf(T a) : v(a) {} T get() const { return v; } };
class Dummy : public Surface {
  unsigned char acc;
public:
  Dummy() : acc(0) {}
  void pixel(int x, int y, unsigned c) { acc ^= (unsigned char)(x + y + c); }
  unsigned char value() const { return acc; }
};
static Dummy d;
static Buf<int> b(7);
int main(void) { d.box(0, 0, 4, 4, 0xF800); return d.value() + b.get(); }
"""

SMOKE_C = """\
/* C-only path: the same shape via a function-pointer vtable, which is what
   the NiusDuino shim gives Tier 3 targets that have no C++ compiler.
 *
 * ND_REENTRANT exists because of a real 8051 constraint discovered by
 * compiling: SDCC's default mcs51 calling convention passes arguments in
 * registers and places locals in a static overlay, so any function called
 * THROUGH A POINTER with more than a couple of arguments fails with
 *   "error 92: Functions called via pointers must be 'reentrant'".
 * Marking the vtable signature __reentrant moves it to a stack frame.
 * Every vtable entry in the portable core must carry this macro.
 */
#if defined(SDCC) || defined(__SDCC)
#  define ND_REENTRANT __reentrant
#else
#  define ND_REENTRANT
#endif

struct Surface;
struct SurfaceVt { void (*pixel)(struct Surface *, int, int, unsigned) ND_REENTRANT; };
struct Surface { const struct SurfaceVt *vt; unsigned char acc; };

static void dummy_pixel(struct Surface *s, int x, int y, unsigned c) ND_REENTRANT {
  s->acc ^= (unsigned char)(x + y + c);
}
static const struct SurfaceVt DUMMY_VT = { dummy_pixel };

static void box(struct Surface *s, int x, int y, int w, int h, unsigned c) {
  int i, j;
  for (j = 0; j < h; j++) for (i = 0; i < w; i++) s->vt->pixel(s, x + i, y + j, c);
}

struct Surface g_surf;
void nd_smoke(void) { g_surf.vt = &DUMMY_VT; g_surf.acc = 0; box(&g_surf, 0, 0, 4, 4, 0xF800u); }
"""


def acquire_lock():
    """Refuse to run two matrices at once.

    The corruption this prevents was originally blamed on arduino-cli's global
    caches, and that turned out to be wrong. Measuring it -- watching the
    mtimes under AppData/Local/arduino/cores across a build -- shows that
    passing --build-path keeps the compiled core archive INSIDE the build
    directory and never touches the global cache at all.

    The actual cause was this script: build paths were unique per TARGET but
    not per RUN, so two matrices building the same target wrote the same
    intermediates. The failures were badly misleading -- the linker reported
    "undefined reference to pinMode" from inside the Arduino core's own
    SPI.cpp, which reads as a serious library bug and is nothing of the kind --
    and three debugging sessions went into chasing them.

    RUN_ID now makes every path private to one process, so this lock is no
    longer what prevents corruption; it just stops two runs fighting over the
    same _work tree and doubling the machine's load. Other arduino-cli work
    elsewhere on this machine is unaffected either way.
    """
    global LOCK
    lock_path = WORK / "matrix.lock"
    lock_path.parent.mkdir(parents=True, exist_ok=True)
    try:
        LOCK = open(lock_path, "x")
    except FileExistsError:
        # A stale lock from a killed run should not block forever.
        age = time.time() - lock_path.stat().st_mtime
        if age < 3600:
            print(f"error: another compile_matrix is running "
                  f"(lock held {age:.0f}s ago at {lock_path})", file=sys.stderr)
            print("       two matrices at once share this repo's _work tree.",
                  file=sys.stderr)
            print("       (Separate arduino-cli runs elsewhere on this machine "
                  "are fine: every", file=sys.stderr)
            print("       build here uses a private --build-path and a pinned "
                  "cache.)", file=sys.stderr)
            sys.exit(2)
        lock_path.unlink()
        LOCK = open(lock_path, "x")
    LOCK.write(str(time.time()))
    LOCK.flush()


def release_lock():
    global LOCK
    if LOCK is None:
        return
    try:
        LOCK.close()
        (WORK / "matrix.lock").unlink(missing_ok=True)
    except OSError:
        pass


def load_cfg() -> dict:
    def expand(value):
        if isinstance(value, str):
            return os.path.expandvars(value)
        if isinstance(value, list):
            return [expand(item) for item in value]
        if isinstance(value, dict):
            return {key: expand(item) for key, item in value.items()}
        return value

    return expand(json.loads(CFG.read_text(encoding="utf-8")))


def cxx_command(command: str) -> str:
    if command.endswith("gcc.exe"):
        return command[:-7] + "g++.exe"
    if command.endswith("gcc"):
        return command[:-3] + "g++"
    return command


def run(cmd, cwd=None, timeout=900):
    """Run a command, returning (ok, combined_output).

    The environment is pinned so a matrix run cannot collide with other
    arduino-cli or MSYS work happening on the same machine:

      ARDUINO_BUILD_CACHE_PATH  arduino-cli otherwise keeps a compiled core.a
                                cache under AppData/Local/arduino/cores that
                                EVERY invocation shares. Passing --build-path
                                already keeps the core archive inside the build
                                directory -- verified by watching that folder's
                                mtimes across a build -- but pinning the cache
                                too costs nothing and removes the question.

      TMPDIR / TEMP / TMP       anything that falls back to a system temp
                                directory lands in our own instead.

    What is deliberately NOT isolated is the Arduino15 data directory. It holds
    the installed cores and is READ during a build; copying it per run would
    cost gigabytes. It is only written by `core install` and `lib install`, so
    the one real conflict is running those DURING a matrix, which is rare and
    obvious.
    """
    env = dict(os.environ)
    scratch = WORK / "build" / RUN_ID / "tmp"
    scratch.mkdir(parents=True, exist_ok=True)
    env["ARDUINO_BUILD_CACHE_PATH"] = str(scratch / "cache")
    env["TMPDIR"] = env["TEMP"] = env["TMP"] = str(scratch)
    try:
        p = subprocess.run(
            cmd, cwd=cwd, capture_output=True, text=True,
            timeout=timeout, errors="replace", env=env,
        )
        return p.returncode == 0, (p.stdout or "") + (p.stderr or "")
    except FileNotFoundError as e:
        return False, f"executable not found: {e}"
    except subprocess.TimeoutExpired:
        return False, f"timed out after {timeout}s"


def write(path: Path, text: str) -> Path:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")
    return path


# --------------------------------------------------------------------------
# Groups
# --------------------------------------------------------------------------

def check_arduino(cfg, sketch: Path | None) -> list[tuple]:
    a = cfg["arduino"]
    results = []
    if sketch is None:
        sketch_dir = WORK / "smoke_ino" / "smoke_ino"
        write(sketch_dir / "smoke_ino.ino", SMOKE_INO)
        sketch = sketch_dir

    for name, spec in a["fqbns"].items():
        fqbn = spec["fqbn"]

        # An upstream core that cannot build even an empty sketch is reported
        # as SKIP with its reason, not FAIL: failing on it would mask genuine
        # NiusDisplay regressions in the same run.
        if spec.get("status") in ("blocked", "incompatible"):
            results.append((f"arduino/{name}", SKIP, fqbn, "",
                            spec.get("blocker", spec["status"])))
            continue

        t0 = time.time()
        # A private build path per target. arduino-cli otherwise shares a
        # global sketch cache keyed by path hash, so two runs of the matrix --
        # or a matrix run alongside an IDE build -- race on the same
        # intermediate files and fail with spurious "No such file or
        # directory" errors that look like real compile failures.
        bp = WORK / "build" / RUN_ID / f"arduino_{name}"
        ok, out = run([a["cli"], "compile", "-b", fqbn, "--warnings", "none",
                       "--library", str(REPO), "--build-path", str(bp),
                       str(sketch)])
        dt = time.time() - t0
        results.append((f"arduino/{name}", PASS if ok else FAIL, fqbn,
                        f"{dt:.1f}s", "" if ok else tail(out)))
    return results


def check_bare(cfg) -> list[tuple]:
    b = cfg["bare"]
    results = []
    d = WORK / "bare"
    cpp = write(d / "smoke.cpp", SMOKE_CPP)
    c = write(d / "smoke.c", SMOKE_C)

    def add(key, status, detail, note=""):
        results.append((f"bare/{key}", status, detail, "", note))

    for key, spec in b.items():
        if key.startswith("_") or not isinstance(spec, dict):
            continue          # documentation entries, not toolchains
        if spec.get("status") == "blocked":
            add(key, SKIP, spec.get("planned_root", "-"), spec.get("blocker", "blocked"))
            continue

        if key == "sdcc_8051":
            ok, out = run(["sdcc", "-mmcs51", "-c", str(c)], cwd=d)
            add(key, PASS if ok else FAIL, "sdcc -mmcs51 (C only)", "" if ok else tail(out))

        elif key == "iar_8051":
            ok, out = run([spec["cmd"], spec["cxx_flag"], "-I", spec["inc"],
                           str(cpp), "-o", str(d / "iar.r51")], cwd=d)
            add(key, PASS if ok else FAIL, "icc8051 --eec++ (C++)", "" if ok else tail(out))

        elif key == "c2000":
            root = Path(spec["root"])
            ok, out = run([str(root / spec["cmd"]), spec["target_flag"],
                           f"--include_path={root / 'include'}", "-c", str(cpp)], cwd=d)
            add(key, PASS if ok else FAIL, "cl2000 -v28 (C++)", "" if ok else tail(out))

        elif key in ("msp430_gcc", "riscv_gcc"):
            root = Path(spec["root"])
            gpp = cxx_command(str(root / spec["cmd"]))
            extra = ["-mmcu=msp430f5529"] if key == "msp430_gcc" else ["-march=rv32imac", "-mabi=ilp32"]
            ok, out = run([gpp, "-c", "-ffreestanding", "-fno-exceptions", "-fno-rtti",
                           *extra, str(cpp), "-o", str(d / f"{key}.o")], cwd=d)
            add(key, PASS if ok else FAIL, f"{Path(gpp).name} (C++)", "" if ok else tail(out))

        elif key in ("xc8", "xc16", "xc32"):
            root = Path(spec["root"])
            cc = str(root / spec["cmd"])
            devs = spec.get("devices") or []
            if devs:
                # XC8 and XC16 refuse to run without a named part.
                args = [cc, f"-mcpu={devs[0]}", "-c", str(c),
                        "-o", str(d / f"{key}.o")]
                label = f"{Path(cc).name} -mcpu={devs[0]}"
            else:
                # XC32 v6 unbundled device support: -mprocessor now also needs
                # -mdfp and a downloaded pack. Device-independent compilation
                # needs neither, which is all the matrix requires.
                args = [cc, "-c", str(c), "-o", str(d / f"{key}.o")]
                label = f"{Path(cc).name} (device-independent)"
            ok, out = run(args, cwd=d)
            add(key, PASS if ok else FAIL, label, "" if ok else tail(out))

        elif key == "arm_gcc":
            gpp = cxx_command(spec["cmd"])
            ok, out = run([gpp, "-c", "-mcpu=cortex-m4", "-mthumb", "-ffreestanding",
                           "-fno-exceptions", "-fno-rtti", str(cpp),
                           "-o", str(d / "arm.o")], cwd=d)
            add(key, PASS if ok else FAIL, "arm-none-eabi-g++ (C++)", "" if ok else tail(out))
    return results


def check_examples(cfg) -> list[tuple]:
    """Compile every example on a spread of representative boards.

    The `arduino` group proves a core can build a generic C++ sketch. This
    proves the EXAMPLES a user will actually open still build against the
    library as it changes, which is the thing that silently rots.

    Boards are a deliberate spread rather than the full matrix: AVR is the
    tightest target and catches flash and RAM regressions, ESP32 and RP2040
    catch 32-bit and toolchain differences, and running all 17 per example
    would make the group too slow to run often.
    """
    a = cfg["arduino"]
    boards = [
        ("uno",    a["fqbns"]["avr_uno"]["fqbn"]),
        ("esp32",  a["fqbns"]["esp32"]["fqbn"]),
        ("rp2040", a["fqbns"]["rp2040"]["fqbn"]),
    ]
    results = []
    examples = sorted(p for p in (REPO / "examples").glob("*") if p.is_dir())

    if not examples:
        return [("examples/-", SKIP, "none yet", "", "")]

    for ex in examples:
        for label, fqbn in boards:
            t0 = time.time()
            bp = WORK / "build" / RUN_ID / f"ex_{ex.name}_{label}"
            ok, out = run([a["cli"], "compile", "-b", fqbn, "--warnings", "none",
                           "--library", str(REPO), "--build-path", str(bp),
                           str(ex)])
            dt = time.time() - t0
            # Surface the AVR figures: they are the ones that constrain design.
            note = ""
            if ok and label == "uno":
                for line in out.splitlines():
                    if "Sketch uses" in line or "Global variables" in line:
                        note += line.strip().split(" (")[0].replace("Sketch uses ", "flash ") \
                                             .replace("Global variables use ", "ram ") + "  "
            results.append((f"examples/{ex.name}@{label}", PASS if ok else FAIL,
                            fqbn.split(":")[-1], f"{dt:.1f}s",
                            note.strip() if ok else tail(out)))
    return results


def check_core(cfg) -> list[tuple]:
    """Compile the real library sources on every bare-metal toolchain.

    The `bare` group proves a toolchain runs at all, using a smoke file. This
    group proves the toolchain compiles NiusDisplay itself, which is the claim
    the README actually makes. Kept separate so a broken toolchain and a
    broken library are distinguishable at a glance.
    """
    b = cfg["bare"]
    results = []
    d = WORK / "core"
    d.mkdir(parents=True, exist_ok=True)
    sources = sorted((REPO / "src" / "core").glob("*.c"))
    sources += sorted((REPO / "src" / "panels").rglob("*.c"))
    sources += sorted((REPO / "src" / "modules").glob("*.c"))
    sources += sorted((REPO / "src" / "touch").glob("*.c"))
    sources += sorted((REPO / "src" / "ui").glob("*.c"))
    inc = str(REPO / "src" / "core")
    panel_incs = [str(d) for d in sorted((REPO / "src" / "panels").glob("*"))
                  if d.is_dir()]
    panel_incs.append(str(REPO / "src" / "modules"))
    panel_incs.append(str(REPO / "src" / "touch"))
    panel_incs.append(str(REPO / "src" / "ui"))

    if not sources:
        return [("core/-", SKIP, "no sources yet", "", "")]

    def add(key, status, detail, note=""):
        results.append((f"core/{key}", status, detail, "", note))

    for key, spec in b.items():
        if key.startswith("_") or not isinstance(spec, dict):
            continue
        if spec.get("status") == "blocked":
            add(key, SKIP, "-", spec.get("blocker", "blocked"))
            continue

        failed, label = [], key
        for src in sources:
            stem = src.stem
            if key == "sdcc_8051":
                args = ["sdcc", "-mmcs51", "-I", inc, *sum((["-I", i] for i in panel_incs), []), "-c", str(src),
                        "-o", str(d / f"{stem}.rel")]
                label = "sdcc -mmcs51"
            elif key == "iar_8051":
                # The C sources are C99; IAR builds them as C, not EC++.
                args = [spec["cmd"], "-I", spec["inc"], "-I", inc,
                        *sum((["-I", i] for i in panel_incs), []),
                        str(src), "-o", str(d / f"{stem}.r51")]
                label = "icc8051"
            elif key == "c2000":
                root = Path(spec["root"])
                args = [str(root / spec["cmd"]), spec["target_flag"],
                        f"--include_path={root / 'include'}",
                        f"--include_path={inc}",
                        *[f"--include_path={i}" for i in panel_incs],
                        "-c", str(src)]
                label = "cl2000 -v28"
            elif key in ("msp430_gcc", "riscv_gcc"):
                root = Path(spec["root"])
                extra = (["-mmcu=msp430f5529"] if key == "msp430_gcc"
                         else ["-march=rv32imac", "-mabi=ilp32"])
                args = [str(root / spec["cmd"]), *extra, "-I", inc, *sum((["-I", i] for i in panel_incs), []), "-c",
                        str(src), "-o", str(d / f"{stem}.{key}.o")]
                label = Path(spec["cmd"]).name
            elif key in ("xc8", "xc16", "xc32"):
                root = Path(spec["root"])
                cc = str(root / spec["cmd"])
                devs = spec.get("devices") or []
                dev = [f"-mcpu={devs[0]}"] if devs else []
                args = [cc, *dev, "-I", inc, *sum((["-I", i] for i in panel_incs), []), "-c", str(src),
                        "-o", str(d / f"{stem}.{key}.o")]
                label = Path(cc).name
            elif key == "arm_gcc":
                args = [spec["cmd"], "-mcpu=cortex-m4", "-mthumb", "-I", inc,
                        *sum((["-I", i] for i in panel_incs), []),
                        "-c", str(src), "-o", str(d / f"{stem}.arm.o")]
                label = "arm-none-eabi-gcc"
            else:
                continue

            ok, out = run(args, cwd=d)
            if not ok:
                failed.append(f"{stem}: {tail(out)}")

        add(key, PASS if not failed else FAIL,
            f"{label} x{len(sources)}", "" if not failed else failed[0])
    return results


def check_fpga(cfg) -> list[tuple]:
    """Lint every RTL module and RUN every testbench.

    Lint alone would pass a module that is syntactically perfect and
    functionally wrong -- which is exactly what happened: the SPI master
    linted clean under -Wall while holding bit 7 on MOSI for all eight bits,
    so every octet went out as 0x00 or 0xFF. Only simulation found it.
    """
    f = cfg["fpga"]
    results = []
    d = WORK / "hdl" / RUN_ID
    d.mkdir(parents=True, exist_ok=True)

    rtl = sorted((REPO / "hdl" / "rtl").glob("*.v"))
    tbs = sorted((REPO / "hdl" / "tb").glob("tb_*.v"))

    def add(key, status, detail, note=""):
        results.append((f"fpga/{key}", status, detail, "", note))

    if not rtl:
        add("rtl", SKIP, "no RTL yet")
        return results

    # Both tools MUST be launched through MSYS2's bash with /ucrt64/bin on
    # PATH. verilator's wrapper is a perl script and Git Bash's perl lacks
    # Pod::Usage; iverilog links against ucrt64 DLLs and dies without them.
    # A login shell also resets the working directory, hence the explicit cd.
    bash = f.get("bash", MSYS_BASH)
    repo = str(REPO).replace("\\", "/").replace("G:", "/g").replace("C:", "/c")

    def msys(cmd):
        return run([bash, "-lc", f"export PATH=/ucrt64/bin:$PATH; cd {repo} || exit 1; {cmd}"])

    for v in rtl:
        rel = v.relative_to(REPO).as_posix()
        ok, out = msys(f"verilator --lint-only -Wall {rel}")
        add(f"lint/{v.stem}", PASS if ok else FAIL, "verilator -Wall",
            "" if ok else tail(out))

    for tb in tbs:
        rel = tb.relative_to(REPO).as_posix()
        srcs = " ".join(x.relative_to(REPO).as_posix() for x in rtl)
        vvp = f"_work/matrix/hdl/{RUN_ID}/{tb.stem}.vvp"
        ok, out = msys(f"iverilog -g2012 -o {vvp} {rel} {srcs}")
        if not ok:
            add(f"sim/{tb.stem}", FAIL, "iverilog", tail(out))
            continue
        # vvp writes its VCD to the cwd, so run it from the work directory.
        # vvp writes its VCD to the cwd, so run from the per-run dir.
        ok, out = msys(f"cd _work/matrix/hdl/{RUN_ID} && vvp {tb.stem}.vvp")
        passed = "PASS:" in out and "FAIL" not in out
        add(f"sim/{tb.stem}", PASS if (ok and passed) else FAIL,
            "vvp", "" if passed else tail(out))

    return results


def check_tests(cfg) -> list[tuple]:
    """Build and RUN the host unit tests. Building is not enough: the packed
    octet path is dead code where CHAR_BIT is 8, so it has to be executed."""
    gcc = cfg["host"]["gcc"]["cmd"]
    out_dir = WORK / "tests"
    out_dir.mkdir(parents=True, exist_ok=True)
    results = []

    # Link the whole portable core plus the recording HAL, so suites exercise
    # the real nd_bus/nd_panel paths rather than a mock of them.
    support = [str(p) for p in sorted((REPO / "tests").glob("nd_*.c"))]
    core = [str(p) for p in sorted((REPO / "src" / "core").glob("*.c"))]
    # Panel drivers, so driver suites link against the real driver rather than
    # a copy of its tables.
    panels = [str(p) for p in sorted((REPO / "src" / "panels").rglob("*.c"))]
    panels += [str(p) for p in sorted((REPO / "src" / "modules").glob("*.c"))]
    panels += [str(p) for p in sorted((REPO / "src" / "touch").glob("*.c"))]
    panels += [str(p) for p in sorted((REPO / "src" / "ui").glob("*.c"))]
    incs = ["-I", str(REPO / "tests"), "-I", str(REPO / "src" / "core")]
    for d in sorted((REPO / "src" / "panels").glob("*")):
        if d.is_dir():
            incs += ["-I", str(d)]
    incs += ["-I", str(REPO / "src" / "modules")]
    incs += ["-I", str(REPO / "src" / "touch")]
    incs += ["-I", str(REPO / "src" / "ui")]

    suites = sorted((REPO / "tests").glob("test_*.c"))
    for src in suites:
        exe = out_dir / (src.stem + ".exe")
        ok, out = run([gcc, "-std=c99", "-Wall", "-Wextra", "-Werror",
                       *incs, *support, *core, *panels, str(src), "-o", str(exe)])
        if not ok:
            results.append((f"tests/{src.stem}", FAIL, "build", "", tail(out)))
            continue
        ok, out = run([str(exe)])
        summary = ""
        for line in out.splitlines():
            if line.startswith("TOTAL:"):
                summary = line.strip()
        results.append((f"tests/{src.stem}", PASS if ok else FAIL,
                        summary or "ran", "", "" if ok else tail(out, 6)))
    return results


def check_host(cfg) -> list[tuple]:
    h = cfg["host"]
    d = WORK / "host"
    cpp = write(d / "smoke.cpp", SMOKE_CPP)
    gpp = h["gcc"].get("cxx", cxx_command(h["gcc"]["cmd"]))
    ok, out = run([gpp, "-std=c++17", "-Wall", str(cpp), "-o", str(d / "smoke.exe")])
    return [("host/gcc", PASS if ok else FAIL, "g++ -std=c++17", "", "" if ok else tail(out))]


def tail(s: str, n: int = 3) -> str:
    lines = [l.strip() for l in s.strip().splitlines() if l.strip()]
    return " | ".join(lines[-n:])[:300]


GROUPS = {
    "tests": check_tests,
    "host": check_host,
    "arduino": check_arduino,
    "bare": check_bare,
    "core": check_core,
    "examples": check_examples,
    "fpga": check_fpga,
}


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--group", choices=list(GROUPS) + ["all"], default="all")
    ap.add_argument("--sketch", type=Path, default=None,
                    help="Arduino sketch directory to build instead of the smoke sketch")
    args = ap.parse_args()

    cfg = load_cfg()
    WORK.mkdir(parents=True, exist_ok=True)

    acquire_lock()
    groups = list(GROUPS) if args.group == "all" else [args.group]
    rows: list[tuple] = []
    for g in groups:
        fn = GROUPS[g]
        rows += fn(cfg, args.sketch) if g == "arduino" else fn(cfg)

    width = max(len(r[0]) for r in rows) + 2
    print()
    print(f"{'TARGET'.ljust(width)}{'RESULT'.ljust(8)}DETAIL")
    print("-" * (width + 8 + 40))
    for name, status, detail, dt, note in rows:
        line = f"{name.ljust(width)}{status.ljust(8)}{detail}"
        if dt:
            line += f"  ({dt})"
        print(line)
        if note:
            print(f"{''.ljust(width)}        -> {note}")

    n_pass = sum(1 for r in rows if r[1] == PASS)
    n_fail = sum(1 for r in rows if r[1] == FAIL)
    n_skip = sum(1 for r in rows if r[1] == SKIP)
    print("-" * (width + 8 + 40))
    print(f"{n_pass} passed, {n_fail} failed, {n_skip} skipped")

    return 1 if n_fail else 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    finally:
        release_lock()
