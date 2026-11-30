"""The extern_jtbl / extern_double compare: the compiler's deleted copy must
equal the retail bytes it is replaced by."""
from __future__ import annotations

import importlib.util
import struct
from pathlib import Path

import pytest

import compile as cm

REPO = Path(__file__).resolve().parent.parent


def _load_wrapper(name: str):
    spec = importlib.util.spec_from_file_location(name.replace("-", "_"), REPO / "scripts" / name)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def _elf(load_vaddr: int, load: bytes, check: bytes) -> bytes:
    """A minimal ELF32 LE: one PT_LOAD, plus .shstrtab and .gh_retail_check."""
    shstr = b"\0.shstrtab\0.gh_retail_check\0"
    ph_off, load_off = 52, 0x100
    shstr_off = load_off + len(load)
    check_off = shstr_off + len(shstr)
    sh_off = (check_off + len(check) + 3) & ~3
    hdr = bytearray(52)
    hdr[:4] = b"\x7fELF"
    struct.pack_into("<II", hdr, 28, ph_off, sh_off)
    struct.pack_into("<HHHHH", hdr, 42, 32, 1, 40, 3, 1)
    ph = struct.pack("<8I", 1, load_off, load_vaddr, load_vaddr, len(load), len(load), 7, 0x1000)
    sh = (bytes(40)
          + struct.pack("<10I", 1, 3, 0, 0, shstr_off, len(shstr), 0, 0, 1, 0)
          + struct.pack("<10I", 11, 1, 0, 0, check_off, len(check), 0, 0, 8, 0))
    out = bytearray(hdr + ph)
    out += bytes(load_off - len(out)) + load + shstr + check
    out += bytes(sh_off - len(out)) + sh
    return bytes(out)


class _Log:
    def info(self, msg):
        pass


def _record(addr: int, words: list[int]) -> bytes:
    return struct.pack("<II", addr, 4 * len(words)) + struct.pack(f"<{len(words)}I", *words)


def test_equal_tables_pass(tmp_path):
    load = struct.pack("<4I", 0x100010, 0x100020, 0x100030, 0)
    elf = tmp_path / "a.elf"
    elf.write_bytes(_elf(0x200000, load, _record(0x200000, [0x100010, 0x100020]) + bytes(4)
                         + _record(0x200008, [0x100030])))
    cm._verify_retail_checks(elf, _Log())


def test_a_wrong_case_label_fails(tmp_path):
    load = struct.pack("<2I", 0x100010, 0x100020)
    elf = tmp_path / "a.elf"
    elf.write_bytes(_elf(0x200000, load, _record(0x200000, [0x100020, 0x100010])))
    with pytest.raises(cm.BuildError, match="differ from the retail"):
        cm._verify_retail_checks(elf, _Log())


@pytest.mark.parametrize("wrapper", ["ee-cc-wrap.py", "sn-cc-wrap.py"])
def test_wrappers_record_the_deleted_table(wrapper, tmp_path):
    w = _load_wrapper(wrapper)
    s = ("\tjr\t$2\n\t.rdata\n\t.align\t2\n$L5:\n\t.word\t$L6\n\t.word\t$L7\n"
         "\t.section .text.f,\"ax\",@progbits\n$L6:\n\tlui\t$2,%hi($L5)\n$L7:\n")
    if wrapper == "ee-cc-wrap.py":
        path = tmp_path / "t.s"
        path.write_text(s)
        checks = w._externalize_jump_tables(path, ["D_0041B660"])
        text = path.read_text()
    else:
        text, checks = w._externalize_jump_tables(s, ["D_0041B660"])
    assert "%hi(D_0041B660)" in text and ".rdata" not in text
    assert len(checks) == 1
    rec = checks[0]
    assert '.section\t.gh_retail_check,""' in rec
    assert "\t.word\tD_0041B660\n\t.word\t8\n\t.word\t$L6\n\t.word\t$L7\n" in rec


def test_a_discarded_section_fails(tmp_path):
    elf = tmp_path / "a.elf"
    elf.write_bytes(_elf(0x200000, bytes(8), b""))
    cm._verify_retail_checks(elf, _Log(), 0)
    with pytest.raises(cm.BuildError, match="config asks for 2"):
        cm._verify_retail_checks(elf, _Log(), 2)


def test_discarded_plain_text_fails(tmp_path):
    head = "Archive member included\n\nDiscarded input sections\n\n"
    tail = "\nMemory Configuration\n\n .text          0x00100000      0x40 build/src/b.o\n"
    m = tmp_path / "a.map"
    m.write_text(head + " .text          0x00000000        0x0 build/src/a.o\n" + tail)
    cm._verify_no_discarded_text(m)
    m.write_text(head + " .text          0x00000000       0x20 build/src/a.o\n" + tail)
    with pytest.raises(cm.BuildError, match="build/src/a.o"):
        cm._verify_no_discarded_text(m)
