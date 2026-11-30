#!/usr/bin/env python3
"""text_coverage — the progress denominator must account for all of retail .text.

``total_code`` in progress/report.json is the sum of function sizes, taken from
our own build, so code that sits in no function would leave the denominator
without anyone seeing it. This check splits retail ``.text`` into:

  functions   bytes inside a function symbol of some objdiff unit's target .o
  fragments   non-zero bytes outside every function: allowed only in a monolith
              part, at most one run per `fragment` or `dlabel` block in that part
  zero        zero bytes outside every function (alignment inside an object)
  link pad    retail .text minus the units' .text (ld's zero fill between them)

objdiff also lists a `dlabel` block in .text as an unmatched function (3 today,
220 B), so the report's function bytes run 220 B above the "functions" figure.

It fails when a non-zero run sits in a C unit or outnumbers its part's blocks,
when a linked .text input belongs to no objdiff unit, or when the sum is off.

Exit codes: 0 pass, 1 fail, 77 skip (objdiff.json, expected/build or the map
is absent).
"""
from __future__ import annotations

import json
import re
import struct
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
RETAIL = ROOT / "disc_extract" / "SLUS_215.03"
MAP = ROOT / "build" / "SLUS_215.03.map"
_BLOCK = re.compile(r"^(?:fragment|dlabel) ", re.M)


def _sections(data: bytes):
    shoff, = struct.unpack_from("<I", data, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
    secs = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
    base = secs[shstrndx][4]
    name = lambda s: data[base + s[0]:data.index(b"\0", base + s[0])].decode()
    return secs, [name(s) for s in secs]


def text_runs(path: Path) -> tuple[int, int, int, list[int]]:
    """Return (text bytes, function bytes, zero bytes, non-zero run lengths)."""
    data = path.read_bytes()
    secs, names = _sections(data)
    text = {i: data[s[4]:s[4] + s[5]] for i, s in enumerate(secs)
            if s[1] == 1 and (names[i] == ".text" or names[i].startswith(".text."))}
    cover = {i: bytearray(len(b)) for i, b in text.items()}
    for s in secs:
        if s[1] != 2:                                   # SHT_SYMTAB
            continue
        for k in range(s[5] // 16):
            _, val, size, info, _, shndx = struct.unpack_from("<IIIBBH", data, s[4] + k * 16)
            if info & 0xF == 2 and shndx in cover:      # STT_FUNC
                cover[shndx][val:val + size] = b"\1" * size
    total = func = zero = 0
    runs: list[int] = []
    for i, b in text.items():
        c = cover[i]
        total += len(b)
        func += sum(c)
        j = 0
        while j < len(b):
            if c[j]:
                j += 1
                continue
            k = j
            while k < len(b) and not c[k]:
                k += 1
            if any(b[j:k]):
                runs.append(k - j)
            else:
                zero += k - j
            j = k
    return total, func, zero, runs


def main() -> int:
    objdiff = ROOT / "objdiff.json"
    if not objdiff.is_file() or not MAP.is_file() or not RETAIL.is_file():
        print("objdiff.json, the link map or the retail ELF is absent")
        return 77
    units = [u for u in json.loads(objdiff.read_text())["units"]
             if not u["name"].startswith("rel/")]
    if not all((ROOT / u["target_path"]).is_file() for u in units):
        print("expected/build is not populated (run compile.py --setup)")
        return 77

    secs, names = _sections(RETAIL.read_bytes())
    retail_text = secs[names.index(".text")][5]
    lo = secs[names.index(".text")][3]

    problems: list[str] = []
    tot = func = zero = frag = 0
    for u in units:
        t, f, z, runs = text_runs(ROOT / u["target_path"])
        tot, func, zero, frag = tot + t, func + f, zero + z, frag + sum(runs)
        if not runs:
            continue
        src = ROOT / u["base_path"].replace(".o", ".s")
        blocks = len(_BLOCK.findall(src.read_text())) if src.is_file() else 0
        if not u["name"].startswith("asm/cod/000000.part") or len(runs) > blocks:
            problems.append(f"{u['name']}: {sum(runs)} B of code in {len(runs)} run(s) "
                            f"outside every function, {blocks} fragment/dlabel block(s)")

    bases = {u["base_path"] for u in units}
    text = MAP.read_text(errors="replace")
    text = text[text.index("Linker script and memory map"):]
    for sec, addr, size, obj in re.findall(
            r"^ (\.\S+)\s*\n?\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+\.o)", text, re.M):
        if lo <= int(addr, 16) < lo + retail_text and int(size, 16) and obj not in bases:
            problems.append(f"{obj} {sec}: {int(size, 16)} B linked into .text, in no objdiff unit")

    pad = retail_text - tot
    if pad < 0:
        problems.append(f"the units hold {tot} B of .text, more than retail's {retail_text}")
    print(f"retail .text {retail_text} B = functions {func} + fragments/data {frag} "
          f"+ zero in objects {zero} + link pad {pad}")
    for p in problems[:20]:
        print("  " + p)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
