# Contributing to god-hand-decomp

This is a matching decompilation of *God Hand* (PS2, 2006, Clover Studio /
Capcom). The goal is C/C++ source that the original toolchain compiles into
the same boot ELF and `.rel` overlays as the retail disc, byte for byte.

> Contributions are welcome. This guide covers setup and the matching loop for
> one function. Small leaf functions make good first contributions (see §4).
> Open an issue to coordinate on something larger or to ask a question. By
> submitting a contribution you agree to license it under the project's
> [MIT License](./LICENSE).

---

## 1. How matching works

Read this section first.

You are not porting the game, and you are not rewriting it loosely. You are
reproducing the exact bytes the original compiler emitted. Two ideas drive the
project.

- **The retail gate.** Every commit must keep the build byte-identical to
  retail, and `matched_code_percent` may only go up. That number is the share
  of the boot ELF's `.text` bytes that compile byte-identical to retail.
  `scripts/session_check.sh` checks both. A change that fails either check
  does not land.

- **Carving.** The game starts as one large disassembly, `asm/cod/000000.s`
  (the "monolithic"). Functions come out of it one at a time. Until a function
  matches, its C source pulls in the raw assembly with `INCLUDE_ASM(...)`. When
  you match it, real C replaces the `INCLUDE_ASM` line. That replacement is
  called carving the function.

A function matches when the compiler, given your C and the project's exact
flags, emits identical machine code. Equivalent code is not enough. Register
allocation and instruction order must be identical too.

The project reports three figures:

| Metric | What it means |
|---|---|
| `matched_code_percent` | % of the boot ELF's `.text` bytes byte-identical to retail. Overlays do not count. |
| `matched_functions` | count of functions that match |
| full-ELF sha256 gate | pass or fail: does the whole built ELF still equal retail? |

Run `scripts/progress.sh` to regenerate the current numbers. Never type them by
hand.

---

## 2. One-time setup

Follow [README → Setup](./README.md#setup). In short: supply your own legally
dumped NTSC-U disc, extract it, set up the toolchain with
`./scripts/setup_toolchain.sh` (or run `nix develop` first), split the ELF and
the r207 overlay, then build. A fresh build already reproduces the retail boot
ELF byte for byte. If yours does, your environment is correct.

All Python tooling runs under the repo's virtualenv. Prefix Python commands
with `.venv/bin/python`. Some examples below leave it out to stay short.

---

## 3. Repository layout

You will use these paths often:

| Path | What it is |
|---|---|
| `asm/cod/000000.s` | the monolithic: raw disassembly of the whole game, with the retail bytes in each instruction's comment |
| `src/cod/*.c` | decompiled C. Each file is a translation unit (TU) holding one or more functions. |
| `include/` | shared headers: `sce/` (SDK), `cri/`, `capcom/`, `gh/` (game) |
| `compile_config.json` | the build manifest: which functions are carved, which compiler each TU uses, flags per TU |
| `config/symbol_addrs.txt` | name-to-address map, seeded from Ghidra. Record the names you learn here. |
| `expected/build/*.o` | the objdiff target: object files disassembled from retail |
| `compile.py` | the build entry point |
| `objdiff.json` | the objdiff scoring project (byte diff per `.o`) |

The repo root holds multi-GB files and trees: the ISO, `tools/`, `build/` and
`asm/`. Never run `find /`, `find ~`, or `grep -r` above the project. Use
`git grep` or `rg` from the project root. Both respect `.gitignore` and skip
the large trees. If you need `find`, use `scripts/proj-find.sh`.

---

## 4. The per-function workflow

This loop takes one function from `INCLUDE_ASM` to a byte-identical C match.

### Step 0. Pick a target

Start with small leaf functions: no calls, simple control flow. Getters,
setters, small constructors and math helpers are good examples. Leave large
dispatchers, VU0 microcode and 64-bit runtime shifts until later. Those often
hit cases the toolchain cannot reproduce.

To find a target, scan the `glabel func_*` entries in `asm/cod/000000.s` or the
named entries in `config/symbol_addrs.txt`. Pick a `func_XXXXXXXX` (the default
name, built from the address) or a name you recognise.

### Step 1. Read the target

The monolithic holds the retail bytes and disassembly of every function. In
`asm/cod/000000.s`, a function sits between `glabel func_002772A8` and
`endlabel func_002772A8`. The third field of each `/* ... */` comment holds the
raw retail bytes. Those bytes are your target.

### Step 2. Write first-pass C with m2c

`m2c` turns MIPS back into rough C. Its output will not match, but it gives you
the control flow, the struct offsets and the call signatures:

```bash
.venv/bin/python tools/m2c/m2c.py --target mipsee-gcc-c <asm-for-the-function>
```

Then clean it up. Name the locals, replace raw offsets with struct field
accesses (Ghidra helps here), and declare the externs it uses. Large functions
with many jump tables take more work. You may need to reassemble the jump
tables and add by hand the labels that splat leaves out.

### Step 3. Compile one unit and diff it

Build the single TU and diff its `.o` against the retail target with objdiff.
This loop needs no full relink:

```bash
# compile one TU (no link)
.venv/bin/python compile.py --single-file src/cod/002772.c

# unit = the TU path minus its extension, symbol = the function name
tools/objdiff-cli diff -p . -u src/cod/002772 func_002772A8
```

`asm-differ` (in `tools/asm-differ/`) does the same job in an interactive
side-by-side view.

Read the diff for structure. A different register or a reordered load almost
always means the C structure is wrong. It rarely means you must fight the
compiler. Common fixes: reorder the local declarations, store an address
directly instead of through a temp, change how long a return value stays live,
or correct a cast.

Some functions came from a different compiler in the SDK. `compile_config.json`
records the compiler for each TU. If a function will not match under the
default (`cygnus-2.96`), try another one:

- `sn-2.95.3-136`, the SN compiler, reproduces functions with an `sq`
  prologue.
- `ee-2.9-991111`, an older cc1, reproduces the statically linked newlib:
  mprec/dtoa and much of the libc/libm region. Those prologues save
  callee-saved registers with 64-bit `sd` into 16-byte stack slots. Neither
  other compiler emits that.
- The same `ee-2.9-991111` toolchain ships a `cc1plus`. The build selects it
  for C++ TUs (`.cc`/`.cpp`). It covers the C++ iostream/streambuf/filebuf
  runtime, which uses the same `sd` prologue.

### Step 4. Close a near match with decomp-permuter

When you have the right instructions in the wrong order or with the wrong
registers, the permuter mutates your C until it finds a byte-identical
version:

```bash
tools/decomp-permuter/import.py ...        # uses permuter_settings.toml
tools/decomp-permuter/permuter.py <workdir>
```

`permuter_settings.toml` already holds the project's `ee-gcc 2.96` flags. Use
the permuter to close small gaps. It will not produce a match from scratch.

### Step 5. Carve it in and verify

When the unit matches, carve the function. Replace its `INCLUDE_ASM(...)` line
in `src/cod/` with your C, add its `carved_funcs` entry to
`compile_config.json`, then rebuild and confirm the full ELF still equals
retail:

```bash
.venv/bin/python compile.py            # rebuild + main-ELF sha256 gate (must equal retail)
scripts/session_check.sh               # full retail gate check, must pass
```

`session_check.sh` builds the ELF, checks its sha256 against retail, confirms
the objdiff score did not drop, validates the carve, and runs the
forced-register check.

---

## 5. Rules

1. **Pass the retail gate.** Never commit a change that lowers
   `matched_code_percent` or breaks the build. `scripts/session_check.sh`
   checks both.

2. **No forced registers.** Do not write `register T x __asm__("$N");` to force
   a register. A diff in registers alone means your C structure is wrong. Fix
   the structure and run the permuter. If the function still will not match,
   submit an honest `INCLUDE_ASM("nonmatching", ...)`. A pinned register is
   not a match. `scripts/check_forced_regs.py` fails on any pin, and its
   allowlist stays empty.

3. **Name what you understand, in the same commit.** Names do not change the
   matched percentage, but they are most of what the project delivers, and
   they make the code readable. When you work out what a function, global or
   struct is, put the name in `config/symbol_addrs.txt`, the C source,
   `carved_funcs` and Ghidra, all in the commit that matched it. A new carve
   needs its `config/symbol_addrs.txt` line even if it keeps its `func_` name.
   `scripts/check_naming_sync.py` fails when the source, `carved_funcs` and
   `symbol_addrs.txt` disagree, and the PR checks run it.

4. **One focused change per commit.** Start the commit subject with a short
   context tag in brackets, for example `[func-match] func_002772A8: ...`.
   Keep unrelated small fixes out of a match commit.

5. **A non-matching decomp still counts.** If a function will not match, land
   readable C with its structure and names worked out, under
   `INCLUDE_ASM("nonmatching", name)`. Someone can bring it to a match later.
   An honest non-match beats a faked match.

6. **`goto` is allowed only when nothing else matches.** Try the clean forms
   first (if/else, loops, early return, a single exit). Keep a `goto` only if
   they change the bytes. Use forward jumps to a shared exit or cleanup label
   only: no backward jumps, and no jumping into a block. Put a one-line
   comment on the label saying the clean form was tried and does not match. If
   a `goto` version reaches only 90-99%, write the clean form behind
   `#ifdef NON_MATCHING`, with `INCLUDE_ASM("nonmatching", name)` in the
   `#else`.

   One exception: a unit that transcribes one named upstream file (newlib,
   fdlibm, libio) keeps that file's gotos and labels, backward jumps
   included. Every goto and label must exist upstream under the same name.
   One comment at the top of the unit names the source file and release,
   says the control flow is upstream's, and lists each difference from
   upstream. The labels then need no comment of their own. Keep the
   upstream copyright notice verbatim at the top of the unit.

---

## 6. Submitting work

### Fork and pull request

Work in a branch on your fork, then open a pull request against `main` on the upstream repo. Review and merge happen on the pull request, and your commits keep your authorship.

These make a PR easier to merge:

- **One focused change per PR.** A single matched function, a batch of names, or a single new tool. Smaller PRs get reviewed and merged sooner.
- **Open an issue first for tooling or workflow changes.** Discuss new scripts, build system changes and workflow additions in an issue before you write them, so no work is lost if the direction changes.
- **Ask when unsure.** If you do not know whether something is worth doing, open an issue before you spend time on it.

Function matches and naming fixes need no issue. Open the PR directly.

### Figures in a PR

A PR often says why the C has its shape: "`a || b` is 2 instructions short",
"without the local, 2 words differ". Measure each of those figures with
`scripts/count_diff.py`, and quote the command, so a reviewer can rerun it:

```bash
# compile a variant with the unit's own settings and compare one function
.venv/bin/python scripts/count_diff.py src/cod/001ebb78.c DogRace_startDogs \
    --variant /tmp/nolocal.c
DogRace_startDogs: 2 words differ (of 55)
  at 0x1EBC28 0x1EBC30
```

Run `compile.py` once first. Leave out `--variant` to measure the unit itself.
The script prints one of three results:

- `matches retail`.
- `N words differ (of M)`. The variant has retail's length, and word i is
  compared with word i.
- `N for M instructions`. The lengths differ. The script gives no word count,
  because one missing instruction shifts every word after it.

A relocated word is compared with only the relocation's bits masked: the low
16 for `%hi`/`%lo`, the low 26 for `jal`. A `%lo` load into the wrong register
still counts as a differing word. Main-ELF functions only.

### Using AI tools

You may use AI tools (code assistants, chat models, agents) to help with a contribution. The rules below apply to every PR, whatever produced the code.

1. **Readable code.** AI output gets the same bar as hand-written code. Use the typed structs and named constants from `include/`, give variables and functions real names, and replace raw offsets and magic numbers with named fields. Keep one short comment per function. Do not submit raw m2c or model output as it came.
2. **No tool attribution.** Do not add `Co-authored-by` or `Co-Authored-By` trailers to commits. Do not add "Generated with ..." lines or tool logos to commits, PR descriptions, issues, or code comments. Do not commit tool config files (`CLAUDE.md`, `.cursor/`, and similar). This project is not a billboard for AI tools.
3. **You are the author.** You must read and understand every line before you push. Build it, run `scripts/session_check.sh`, and be ready to explain any line in review.
4. **The gate decides, not the tool.** A model saying a function "matches" is not evidence. The full-ELF sha256 gate and `scripts/session_check.sh` are. Never report a match you have not built and checked yourself.
5. **The same rules apply.** No forced registers (§5.2), no hand-typed percentages, one focused change per PR. Assistants often reach for `register ... __asm__` pins. Remove them.
6. **Licensing is yours.** Your contribution is MIT-licensed (see the top of this guide). Check that the tool did not copy code from another project under an incompatible license, and do not paste retail game data or Sony SDK material into a prompt or a commit.
7. **Reviewer discretion.** Maintainers may close a PR that looks unreviewed by its author, such as bulk submissions, off-topic changes, or code the author cannot explain.

---

## 7. Measuring progress

```bash
scripts/progress.sh                      # regenerate report + print headline
```

Never type the matched percentage by hand. Regenerate it.

### Browsing the code

`scripts/code_views.py` builds HTML pages for looking around the boot ELF: a
call graph explorer, functions by call-graph height, calls between subsystems
and headers, size against callers, and a treemap of what isn't matched yet.

```bash
python3 scripts/code_views.py            # writes build/code_views/index.html
```

It needs the split in `asm/` (README setup step 4) and no build. The pages are
self-contained and hold names, addresses and sizes, no game data. A clean build
removes the pages; run the script again. Most subsystems are inferred from a
function's neighbours in the ELF, and each function says what its subsystem
rests on.

The same pages are online at
<https://lucaspicoli.github.io/god-hand-decomp/code_views/>. CI has no `asm/`,
so it renders them from `progress/code_views.json`, which `scripts/progress.sh`
writes next to `report.json`. You don't need to commit either one: the
maintainer regenerates both after a merge. If your PR does commit `report.json`,
commit `code_views.json` with it, because a test fails when the two disagree.

If you keep notes on your drafts, `--notes FILE` adds two pages: unmatched bytes
by blocker, and size against `count_diff.py` distance. The script's docstring
gives the file's format.

---

## 8. Quick reference

| Task | Command |
|---|---|
| See a function's retail bytes and disassembly | read `asm/cod/000000.s` between its `glabel` and `endlabel` |
| First-pass C from asm | `tools/m2c/m2c.py --target mipsee-gcc-c <asm>` |
| Compile one TU only | `compile.py --single-file src/cod/<x>.c` |
| See where the bytes differ | `tools/objdiff-cli diff -p . -u <tu> <name>` |
| Close a near match | `tools/decomp-permuter/permuter.py <workdir>` |
| Measure a variant for a PR figure | `scripts/count_diff.py <unit.c> <name> --variant <file>` |
| Build the ELF + sha256 gate | `compile.py` |
| Full retail gate check | `scripts/session_check.sh` |
| Progress headline | `scripts/progress.sh` |
| Browse the call graph and what's left | `scripts/code_views.py` |

Start by matching one small function end to end. It covers the whole loop in
an afternoon.
