import scripts.count_diff as cd

ASM = """\
glabel f
    /* 0 00100000 A0FFBD27 */  addiu      $sp, $sp, -0x60
    /* 4 00100004 0800E003 */  jr         $ra
    /* 8 00100008 00000000 */  nop
endlabel f
    /* C 0010000C 00000000 */  nop
.align 3
glabel g
"""

LW_LO = 0x8C820010    # lw $v0, %lo(sym)($a0) with retail's resolved low 16 bits
JAL = 0x0C040000


def test_retail_words_reads_body_and_pad():
    vaddr, words, pad = cd.retail_words("f", ASM)
    assert vaddr == 0x100000
    assert words == [0x27BDFFA0, 0x03E00008, 0]
    assert pad == [0]


def test_match_and_pad_folded_in():
    assert cd.count([1, 2], [0], [1, 2, 0], {}) == ("matches retail", [])


def test_relocated_bits_masked_but_register_counts():
    # Unresolved object: low 16 bits are 0. Masked, so equal.
    assert cd.count([LW_LO, JAL], [], [LW_LO & ~0xFFFF, JAL & ~0x3FFFFFF], {0: 16, 1: 26})[0] == "matches retail"
    # Same load into $v1 instead of $v0: still a differing word.
    wrong_reg = (LW_LO & ~0xFFFF) | (3 << 16)
    assert cd.count([LW_LO], [], [wrong_reg], {0: 16}) == ("1 word differs (of 1)", [0])


def test_length_mismatch_reports_both_lengths():
    assert cd.count([1, 2, 3], [], [1, 3], {}) == ("2 for 3 instructions", [])
