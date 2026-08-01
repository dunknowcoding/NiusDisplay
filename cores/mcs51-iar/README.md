# NiusDisplay 8051 Arduino core (IAR)

**A real Arduino core for the 8051.** `.ino` files compile, `Print` works with
virtual dispatch, and `arduino-cli` drives the whole thing.

```bash
./install.sh                       # into your sketchbook
arduino-cli board listall | grep 8051
arduino-cli compile -b niusrobotlab:mcs51:generic8051 <sketch>
```

## Why this is possible at all

The Arduino builder has **no GCC requirement**. `recipe.*` entries in
`platform.txt` are arbitrary command templates — which is how the official
STMicroelectronics STM8 core drives Cosmic's proprietary compiler. This core
does the same with IAR.

The only real blocker is C++, since `.ino` is compiled as C++. IAR's Extended
EC++ delivers it: classes, virtual dispatch, operator overloading **and**
templates.

## The five things that had to be right

Every one was found by the build failing, and none is discoverable from
documentation alone.

| # | Requirement | Failure if wrong |
|---|---|---|
| 1 | `--eec++` | plain `--ec++` has no templates |
| 2 | `--data_model=large` | *"free is not available in data models tiny && small"* |
| 3 | `--calling_convention=xdata_reentrant` | *"data model 'large' requires calling"* |
| 4 | Blank `preproc.*.flags` | icc8051 rejects Arduino's GCC flags: *"Unexpected command line arguments: -w -x -E -CC"* |
| 5 | `--dlib` + matching `dl-pli-nlxd` runtime | see below |

### The archive shim

The Arduino builder calls `recipe.ar.pattern` **once per object** and relies on
the archiver appending. GNU `ar rcs` does. **IAR's `xar` does not** — it
rebuilds the library from what it is given, discarding everything prior.

Measured, not assumed: an archive holding one object was 54383 bytes; after
"adding" a second it was **13670**. Only the last object survived.

The resulting error is thoroughly misleading:

```
Error[e46]: Undefined external "Print::write(char const *)"
```

— a method that plainly exists and plainly compiled. `tools/nius_xar.bat`
keeps a list file and rebuilds from all of it, de-duplicating so incremental
builds do not produce *"module already defined"*.

### Runtime model matching

`xlink` validates the runtime model one field at a time, so this took three
attempts:

```
Error[e117]: '__code_model' must be 'near', but module ?abort has 'banked'
Error[e117]: '__SystemLibrary' must be 'CLib', but module ?abort has 'DLib'
Error[e46]:  Undefined external "operator delete(void *)"
```

The last one is the interesting one. **IAR ships no EC++ CLib variant for
`xdata_reentrant`** — the `cl-ple-*` set stops at `nlec`/`nled` — so
`operator delete` and `?cstart_call_ctors` have nowhere to come from. DLib is
the library with C++ support, and `--dlib` must be on the *compile* line so
both sides agree.

### The linker configuration

`install.sh` derives it from IAR's stock `lnk51.xcl`, changing exactly one
line: the device include is a **relative** path, and the Arduino builder runs
`xlink` from the sketch build directory.

Writing one from scratch was the first attempt and does not scale — the device
description defines a large set of undocumented symbols and getting one wrong
gives `Error[e163]: the command line symbol "_IDATA_STACK_SIZE" is not defined`
one at a time. The stock file is transformed on the installing machine rather
than committed, because it belongs to a licensed product.

## What is deliberately absent

**No floating point in `Print`.** A software float library on an 8051 is larger
than most complete sketches. `print(1.5)` does not compile rather than silently
costing 4 KB.

**No `String` by default.** It works — `malloc`/`free` are available in the
large data model — but a heap on a part with 256 bytes of internal RAM
fragments fast. Include it and accept that.

**No `analogRead`, PWM or `attachInterrupt`.** The 8051 has no ADC and no
standard PWM; those belong to a specific derivative, not the family.

## Status

**Compile-verified only.** A sketch builds and links to a `.d51` image. Nothing
has been flashed to a physical 8051, and there is no upload recipe yet — bring
your own programmer.

## Requirements

IAR Embedded Workbench for 8051 (tested with 10.20.1). The licence is
PC-locked, so this core cannot be distributed as a self-contained package the
way a GCC-based one can.
