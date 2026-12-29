# god-hand-decomp

[![Code (boot ELF)](https://decomp.dev/LucasPicoli/god-hand-decomp.svg?mode=shield&label=Code%20%28boot%20ELF%29&measure=matched_code_percent)](https://decomp.dev/LucasPicoli/god-hand-decomp)
[![Functions (boot ELF)](https://decomp.dev/LucasPicoli/god-hand-decomp.svg?mode=shield&label=Functions%20%28boot%20ELF%29&measure=matched_functions)](https://decomp.dev/LucasPicoli/god-hand-decomp)

Matching decompilation of *God Hand* (PS2, 2006, Clover Studio / Capcom). The
goal is C/C++ source that the original toolchain compiles back into the NTSC-U
retail master (`SLUS-21503`), byte for byte, from one source tree.

| key | serial | region | disc | boot ELF | status |
|-----|--------|--------|------|----------|--------|
| `us` | SLUS-21503 | NTSC-U | 1.00 | `SLUS_215.03` | matching (primary) |

The build is byte-identical to the retail boot ELF (`elf_sha256` in
[`config/versions.json`](./config/versions.json)), and every matched function in
it comes from C. The build matched retail before the first function was carved,
and each carve must keep it matching. At 100% matched code, the whole boot ELF
will come from C.

## Goal

Produce C/C++ that compiles back into a byte-identical `SLUS_215.03` plus
matching `.rel` overlays, using the original PS2 toolchain (ee-gcc 2.96 + the
SN linker + dvp-as). The project only decompiles the game. There is no port.

### Scope

"The full game" means the EE side of the disc: every piece below marked in scope.

| Piece | On the disc | Code | In scope | Counted by the badges | State today |
|---|---|---:|---|---|---|
| Boot ELF code | `SLUS_215.03` `.text` | 2.84 MB | yes | yes | being matched to C |
| Boot ELF data | `.data`, `.rodata`, `.sndata` | 675 KB of data | yes | no | from assembly; the C units define no data yet |
| VU microcode | 39 programs inside the boot ELF's `.data` | 55 KB | yes, as VU assembly (`.vsm`), since it was never C | no | rebuilt from bytes extracted from the disc; no `.vsm` source yet |
| EE overlays | 81 `.rel` files in `_DATA.AFS` | about 0.5 MB | yes | only `r207.rel` (884 B) | `r207.rel` rebuilt from assembly; 80 not rebuilt |
| IOP modules | `MODULES/IRX.IMS`, `MODULES/IOPRP310.IMG` | about 400 KB | no | no | shipped as the disc's binaries |

The badges cover the first row, so whole-game progress is lower than they show.
The overlays alone hold about a sixth of all EE code. The IOP modules are Sony SDK
modules, CRI's ADX driver and two sound drivers, and the project does not
decompile them. Everything else in `_DATA.AFS` is assets.

## How it works

This is a matching decompilation. The C must reproduce the exact bytes the
original compiler emitted. Equivalent code does not count.

- splat disassembles the retail boot ELF into one monolithic assembly file,
  `asm/cod/000000.s`. Each instruction's comment holds its retail bytes.
- Every function starts as raw assembly that C pulls in with `INCLUDE_ASM(...)`.
  Contributors rewrite functions in C one at a time, and real C replaces the
  `INCLUDE_ASM` line once it matches. This step is called carving.
- objdiff scores each compiled unit against the retail disassembly. A function
  matches when its compiled `.text` is identical, down to register allocation
  and instruction order.
- Every commit keeps the full ELF byte-identical to retail, and
  `matched_code_percent` never goes down. The project calls this rule the
  retail gate.

```
┌─────────────────────────────────────────────────────────────────┐
│  splat + ee-gcc 2.96 + dvp-as + ee-ld + objdiff + asm-differ    │
│  ground truth: disc_extract/SLUS_215.03 (sha256 1742f95b…f3cd)  │
└─────────────────────────────────────────────────────────────────┘
```

Inspirations:
- [decomp.me](https://decomp.me), for its shared scratches for matching work
- [recvx-decomp](https://github.com/fmil95/recvx-decomp), a PS2 matching decomp
  from the same era and publisher, used as a template

## Layout

```
.
├── God Hand (USA).iso       your own dump, gitignored
├── disc_extract/            extracted boot ELF + tables, gitignored
├── config/
│   ├── SLUS_215.03.yaml      splat config
│   ├── SLUS_215.03.lcf       ee-ld linker script
│   ├── symbol_addrs.txt      name → address map (seeded from Ghidra)
│   ├── reloc_addrs.txt
│   └── versions.json         per-version serials + retail hashes
├── src/                     decompiled C/C++
├── include/                 shared headers (sce/, cri/, capcom/, gh/)
├── asm/                     splat output, INCLUDE_ASM'd from src (gitignored)
├── bin/                     splat data dumps (gitignored)
├── expected/                disassembled-from-retail .o files (objdiff target, gitignored)
├── build/                   compile output (.o, .elf, .map), gitignored
├── tools/                   splat, m2c, asm-differ, objdiff, decomp-permuter (provisioned by setup)
├── scripts/                 build entry helpers + utilities
├── compile.py               top-level build entry point
└── objdiff.json             objdiff project (per-.o scoring)
```

## Setup

You need your own legally dumped NTSC-U disc. This repo ships no game data.
Never commit any.

```bash
# 1. Place your own dumped ISO at the repo root as 'God Hand (USA).iso',
#    then extract + verify the boot ELF and the .rel overlays:
./scripts/extract_iso.sh
python3 scripts/afs_extract.py

# 2. Provision the toolchain (ee-gcc 2.96 + SN linker + dvp-as, splat, m2c,
#    objdiff, asm-differ, decomp-permuter), the venv, and the git hooks:
./scripts/setup_toolchain.sh

# 3. One-time host dependency (the cross assembler the build calls):
#    install your distro's mipsel-linux-gnu binutils.

# 4. Split the boot ELF and the r207 overlay into asm, dump the ELF metadata the
#    link replays, and write the objdiff scoring project. Splat reads the loaded
#    image (.rom), not the ELF:
mkdir -p build
mipsel-linux-gnu-objcopy -O binary disc_extract/SLUS_215.03 build/SLUS_215.03.rom
./scripts/resplat.sh
.venv/bin/python -m splat split config/r207.yaml
.venv/bin/python scripts/extract_elf_metadata.py
.venv/bin/python compile.py --setup

# 5. Build and link. compile.py checks the ELF's sha256 against retail:
.venv/bin/python compile.py          # default version is 'us'

# 6. Sanity-check the tooling:
.venv/bin/python -m pytest tests/    # parsers, carve splitter, mappers
```

After step 5 you should have a `build/SLUS_215.03.elf` whose sha256 equals the
retail boot ELF. If that holds, your environment is correct.

## Nix dev environment

`nix develop` gives you a pinned toolchain: the compiler, wibo, objdiff,
cross-binutils, python and node. It works with `scripts/setup_toolchain.sh`, not
instead of it. The shellHook symlinks the pinned blobs into the gitignored paths
the script checks. The script then skips the downloads and only sets up the
venv, the Python tools, the assembler patches and the git hooks.

- **Linux (x86_64 or ARM).** Run `nix develop`, then
  `./scripts/setup_toolchain.sh`, then Setup steps 4 and 5. On x86_64 the i386
  compiler blobs run natively. On ARM they run under `qemu-i386`, which the
  shell sets up.
- **Without Nix.** Install the host prerequisites, run
  `./scripts/setup_toolchain.sh`, then Setup steps 4 and 5.
- **macOS.** The compiler is an i386 Linux binary, so run the Linux steps inside
  a `linux/amd64` container:

  ```bash
  docker run --platform linux/amd64 -v "$PWD":/src -w /src nixos/nix \
    nix develop --extra-experimental-features 'nix-command flakes' --command bash
  ```

- **Windows.** Use WSL2. WSL1 cannot run the 32-bit compiler. Clone inside the
  WSL filesystem, for example `~/`, not under `/mnt/c`, then follow the Linux
  steps.

## Measuring progress

Two measures track progress.

- `matched_code_percent` and `matched_functions` count matched bytes and
  matched functions. [objdiff](https://github.com/encounter/objdiff) diffs every
  compiled unit against the frozen retail disassembly and counts the `.text`
  bytes in C units that compile byte-identical to retail:

  ```bash
  python compile.py --setup     # build units + write objdiff.json
  scripts/progress.sh           # -> progress/report.json + headline
  ```

- Full-ELF byte identity is a pass or fail gate. The build compares the linked
  ELF's sha256 with the retail boot ELF. It passes only while every carved
  function reproduces retail exactly.

objdiff shows how much of the game is in C. The sha256 gate shows whether the
build still equals retail.

[decomp.dev/LucasPicoli/god-hand-decomp](https://decomp.dev/LucasPicoli/god-hand-decomp)
shows live progress.

## Contributing

Contributions are welcome. [`CONTRIBUTING.md`](./CONTRIBUTING.md) covers setup
and the steps that take one function from raw asm to a byte-identical match.
Small leaf functions make good first targets. Open an issue to coordinate on
something larger or to ask a question.

## Legal

This repository contains no copyrighted Capcom or Sony assets. The boot ELF hash
recorded in [`config/versions.json`](./config/versions.json) identifies the
legitimately dumped NTSC-U retail disc. The repository distributes no game data.
It does not redistribute the original PS2 SDK binaries that matching builds use
either. The setup script downloads them from public archives that the PS2
decomp community maintains.

Trademarks of *God Hand*, *Clover Studio*, and *Capcom* belong to their
respective holders. This project is for preservation, education, and
non-commercial research.

## License

The original code, tooling, and documentation in this repository are released
under the [MIT License](./LICENSE). This covers only the project's own authored
work: the reconstructed C, the build scripts, and the configuration.

It grants no rights to *God Hand* itself. The game, its code, and its assets
remain the property of Capcom. This is an independent, unofficial
reverse-engineering project, and it is not affiliated with, authorized by, or
endorsed by Capcom or Clover Studio. See [Legal](#legal) for what is and is not
distributed here.

### Third-party code

Some units transcribe library code that retail links in. Those units are not
the project's own work. Each one keeps its upstream copyright notice at the top
of the file, and that notice sets its terms, not the MIT License.

- newlib libc, from the stdio, stdlib and string directories: University of
  California notices (1988, 1990).
- newlib's `mprec.c`: David M. Gay's notice (AT&T, 1991).
- fdlibm in newlib's libm: Sun Microsystems notice (1993).
- libio from gcc 2.95: GNU General Public License with the libio linking
  exception, plus the University of California notice for `iovfscanf.c`.
- libgcc from EGCS and gcc 2.95 (`libgcc2.c`, `frame.c`, `tinfo2.cc`):
  GNU General Public License with the linking exception.
- libstdc++ `string` and SGI STL from EGCS, in `include/godhand/stlString.h`:
  GNU General Public License with the linking exception, and the Hewlett-Packard
  (1994) and Silicon Graphics (1996-1998) notices.

By contributing, you agree that your contributions are licensed under the same
MIT License.
