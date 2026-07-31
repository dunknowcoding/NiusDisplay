# Toolchain setup

Everything installs to `C:\embd_toolchains\` or into the Arduino15 package tree.
**Nothing is installed inside this repository.**

Verify any time with:

```bash
conda run -n embedded python tools/compile_matrix.py
```

A target is "supported" only when it shows `PASS` there. `SKIP` rows always
state why.

---

## 1. Arduino cores

Board Manager URLs are registered in **both** config files, which arduino-cli
and Arduino IDE 2 keep separately:

- `%LOCALAPPDATA%\Arduino15\arduino-cli.yaml` (used by `arduino-cli`)
- `%USERPROFILE%\.arduinoIDE\arduino-cli.yaml` (used by the IDE)

Keep them in sync or the IDE and CLI will disagree about what is installable.

```bash
arduino-cli core update-index
arduino-cli core install energia:msp430      # MSP430
arduino-cli core install MightyCore:avr      # wide AVR coverage
```

### MSP430 — use the fork, not Energia

Energia itself is dead (last release 1.8.10E23, Dec 2019), **and as of May 2026
its AWS-hosted tool files are offline**, so a stock Energia install now fails
outright. Use [Andy4495/TI_Platform_Cores_For_Arduino][ti-cores] (v1.5.0,
May 2026), which rehosts the tools on GitHub and installs into the stock IDE:

```text
https://raw.githubusercontent.com/Andy4495/TI_Platform_Cores_For_Arduino/main/json/package_energia_optimized_index.json
```

Note it ships **msp430-gcc 4.6.6** (ancient mspgcc). Fine for Arduino sketches;
the Tier 3 bare-metal port uses the standalone 9.3.1 toolchain instead.

### chipKIT (PIC32) — needs a manual fix

`arduino-cli core install chipKIT:pic32` **fails**:

```text
Cannot install tool chipKIT:pic32-tools@1.43-pic32gcc:
searching package root dir: no unique root dir in archive, found '...\bin' and '...\lib'
```

The core was last released Sept 2019 and its `pic32-tools` archive puts `bin/`
and `lib/` at the top level, which modern arduino-cli rejects. The compiler
itself is fine — only the packaging is wrong. Install the four components by
hand (arduino-cli then picks them up and compiles normally):

```bash
S="$LOCALAPPDATA/Arduino15/staging/packages"      # archives land here after the failed install
P="$LOCALAPPDATA/Arduino15/packages/chipKIT"

mkdir -p "$P/tools/pic32-tools/1.43-pic32gcc" "$P/tools/pic32prog/v2.1.46" \
         "$P/tools/drivers-windows/v2" "$P/hardware/pic32"

# NOTE: --force-local, or MSYS tar reads "C:" as a remote hostname.
tar --force-local -xzf "$S/pic32-tools-143-3-win32-image.tar.gz" \
    -C "$P/tools/pic32-tools/1.43-pic32gcc"
tar --force-local -xzf "$S/pic32prog-win32-2.1.46.tar.gz" --strip-components=1 \
    -C "$P/tools/pic32prog/v2.1.46"
unzip -q -o "$S/chipKIT_USB_drivers_windows_v2.zip" -d "$P/tools/drivers-windows/v2"
unzip -q -o "$S/chipkit-core-16778056.master-v2.1.0.zip" -d "$P/hardware"
mv "$P/hardware/pic32" "$P/hardware/pic32-tmp"
mkdir -p "$P/hardware/pic32" && mv "$P/hardware/pic32-tmp" "$P/hardware/pic32/2.1.0"
```

**Repeat this whenever Arduino15 is reset.**

---

## 2. Bare-metal toolchains

| Toolchain | Version | Install | C++ |
|---|---|---|---|
| SDCC (8051) | 4.5.0 | already present, `C:\Program Files\SDCC` | **no** |
| IAR EW8051 | 10.20.1 | already present, PC-locked license | **yes**, `--eec++` |
| arm-none-eabi-gcc | — | MSYS2 ucrt64 | yes |
| MSP430-GCC | 9.3.1 | unzip to `C:\embd_toolchains\msp430\` | yes |
| RISC-V GCC (xPack) | 15.2.0 | unzip to `C:\embd_toolchains\riscv\` | yes |
| TI C2000 CGT | 25.11.1.LTS | silent installer, below | yes |

```powershell
# TI C2000 — InstallBuilder, installs silently without elevation
Start-Process 'C:\embd_toolchains\_downloads\ti_cgt_c2000_25.11.1.LTS_windows-x64_installer.exe' `
  -ArgumentList '--mode','unattended','--prefix','C:\embd_toolchains\c2000\25.11.1.LTS' -Wait
```

### Microchip XC8 / XC16 / XC32 — two gotchas

Both must be satisfied or the install fails:

1. **Elevation is required** — even `--help` refuses to run without it.
2. **`--netservername ""` is mandatory**, even for a non-network licence.
   Omit it and the unattended install exits **1** having written only an
   *encrypted* `<errorDump>` trace, which tells you nothing. Nothing in the
   output points at the missing flag.

There is also a PowerShell trap: passing the arguments as an **array** silently
drops the empty `""` value and reintroduces failure 2. Pass the whole argument
line as a **single string** so the empty value survives.

```powershell
$dl   = 'C:\embd_toolchains\_downloads'
$jobs = @(
  @{ exe = "$dl\xc8-v3.00-full-install-windows-x64-installer.exe";   dest = 'C:\embd_toolchains\pic\xc8\v3.00'  },
  @{ exe = "$dl\xc16-v2.10-full-install-windows64-installer.exe";    dest = 'C:\embd_toolchains\pic\xc16\v2.10' },
  @{ exe = "$dl\xc32-v6.00-full-install-windows-x64-installer.exe";  dest = 'C:\embd_toolchains\pic\xc32\v6.00' }
)
foreach ($j in $jobs) {
  # NOTE: single string, not an array - see above.
  $a = '--mode unattended --unattendedmodeui none --netservername "" ' +
       ('--LicenseType FreeMode --prefix "{0}"' -f $j.dest)
  Start-Process -FilePath $j.exe -Verb RunAs -Wait -ArgumentList $a
}
```

Installer sizes: XC8 100 MB, XC16 119 MB, **XC32 1.4 GB**.

XC8 and XC16 have **no C++ compiler at all**, which is why PIC16/18 and
PIC24/dsPIC33 are Tier 3 (C shim + makefile) rather than Arduino targets.
XC32 does support C++; chipKIT still provides the Tier 1 Arduino path for
PIC32, and XC32 is the modern bare-metal toolchain beside it.

---

## 3. FPGA simulation

```bash
/c/msys64/usr/bin/pacman -S --noconfirm --needed \
  mingw-w64-ucrt-x86_64-verilator mingw-w64-ucrt-x86_64-iverilog mingw-w64-ucrt-x86_64-gtkwave
```

**Both tools must be launched through MSYS2's bash**, never Git Bash or bare
PowerShell:

```bash
/c/msys64/usr/bin/bash.exe -lc 'export PATH=/ucrt64/bin:$PATH; verilator --lint-only foo.v'
```

- `verilator` is a perl wrapper; Git Bash's perl has no `Pod::Usage` in `@INC`
  and the wrapper aborts at `BEGIN`.
- `iverilog` links MSYS2 ucrt64 DLLs; launched bare it dies with
  `0xC0000139 STATUS_ENTRYPOINT_NOT_FOUND` before it runs.

---

## 4. Python environment

```bash
conda create -y -n embedded python=3.12 pillow numpy requests pyyaml jinja2 pytest
```

Shared by NiusDisplay and NiusDispVis. Pillow assembles APNG/GIF output from
simulator frames.

---

## Known platform quirks

- **MSYS `tar` and drive letters** — `tar -tzf C:/foo.tar.gz` fails with
  `Cannot connect to C: resolve failed` because `C:` parses as a remote host.
  Always pass `--force-local`.
- **SDCC vtables need `__reentrant`** — the default mcs51 convention passes
  arguments in registers with a static local overlay, so a function called
  through a pointer with several arguments fails with *"error 92: Functions
  called via pointers must be 'reentrant'"*. Every vtable signature in the
  portable core carries the `ND_REENTRANT` macro for this reason.

[ti-cores]: https://github.com/Andy4495/TI_Platform_Cores_For_Arduino
