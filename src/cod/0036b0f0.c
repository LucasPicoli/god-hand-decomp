/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"
#include "godhand/MpvHandle.h"
#include "godhand/mpvBits.h"

/* The end of the bytes in use: bitpos bits into the word that starts 8 bytes before p. The helper
 * is our guess, as its name is: written in place at both uses, 4 words differ (of 378), and with
 * one variable for both, as mpvhdec_DecGscSj has it, 112. */
static inline char *bitsEnd(char *p, int bitpos)
{
    return p + ((bitpos + 7) >> 3) - 8;
}

/* Read one direction's motion vector coding into *mv, a pointer the caller holds as retail does
 * (0x36B3C4, 0x36B4CC); r is the caller's scratch. */
#define GET_MVCODE(mv)                          \
    MPV_GETBIT((mv)->fullPel);                  \
    MPV_GETBITS(r, 3);                          \
    r--;                                        \
    (mv)->shift = 27 - r;                       \
    (mv)->rSize = r;                            \
    (mv)->f = 1 << r

/* Decodes a picture header from sj: the temporal reference, the picture type and the VBV delay,
 * the place in display order from the handle's picture counts, and the motion vector coding,
 * forward for P and B pictures and backward for B. Then skips the extra information bytes, each
 * behind a 1 bit, and the 0 bit after them, and gives the rest of the chunk back to sj. Returns 0,
 * or -3, with the chunk not given back, when the extra information reaches the chunk's end. */
__attribute__((section(".text.mpvhdec_DecPscSj")))
int mpvhdec_DecPscSj(MpvHandle *hn, SjObj *sj)
{
    SjChunk tail;
    MpvPicAtr *atr = &hn->picAtr;
    SjChunk *ck;
    char *p;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    unsigned int code;
    unsigned int picType;

    hn->cur = MPV_UDCH_PSC;
    ck = &hn->ck;
    sj->vt->getChunk(sj, 1, 0x7FFFFFFF, ck);
    p = (char *)((int)ck->data & ~3);   /* (int): the address rounded down to a word (0x36B144) */
    bitpos = ((int)ck->data - (int)p) * 8;
    p += 4;                             /* the start code */
    MPV_LOADW(nxt);
    mpvAlignP(&acc, nxt, bitpos);
    MPV_LOADW(nxt);
    MPV_GETBITS(atr->ofs, 10);
    /* Stored once for both ways through the macro (0x36B2E0): read straight into atr->picType, 380
     * for 378 instructions. Retail reads it back below (0x36B368). */
    MPV_GETBITS(code, 3);
    atr->picType = code;
    MPV_GETBITS(hn->c, 16);

    picType = atr->picType;
    if (picType == 1 || picType == 2) {
        hn->unk400 = 0;
        hn->unk3FC++;
        atr->unk68 = hn->unk3FC << 16;
    } else {
        hn->unk400++;
        atr->unk68 = ((hn->unk3FC - 1) << 16) | hn->unk400;
    }
    if (picType == 2 || picType == 3) {
        MpvMvCode *mv = &hn->mvFwd;
        int r;

        GET_MVCODE(mv);
    }
    if (picType == 3) {
        MpvMvCode *mv = &hn->mvBwd;
        int r;

        GET_MVCODE(mv);
    }
    hn->unk2D4 = hn->unk2DC;

    for (;;) {
        if ((acc >> 31) == 0) {
            MPV_SKIPBITS(1);
            break;
        }
        MPV_SKIPBITS(9);
        /* (char *): the chunk's data is a Sint8 * */
        if (bitsEnd(p, bitpos) - (char *)hn->ck.data >= hn->ck.len)
            return -3;
    }
    /* (char *): as above */
    SJ_SplitChunk(ck, bitsEnd(p, bitpos) - (char *)hn->ck.data, ck, &tail);
    sj->vt->putChunk(sj, 0, ck);
    sj->vt->ungetChunk(sj, 1, &tail);
    return 0;
}
