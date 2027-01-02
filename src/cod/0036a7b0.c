/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"
#include "godhand/MpvHandle.h"
#include "godhand/mpvBits.h"

/* Skip a quantizer matrix, 64 bytes. bitpos is raised before acc is shifted, as retail has it
 * (0x36ACFC, 0x36AD50). The macro is our guess. */
#define SKIP_MATRIX()                           \
    for (i = 63; i >= 0; i--) {                 \
        if (bitpos >= 24) {                     \
            bitpos -= 24;                       \
            mpvAlignP(&acc, nxt, bitpos);       \
            MPV_LOADW(nxt);                     \
        } else {                                \
            bitpos += 8;                        \
            acc <<= 8;                          \
        }                                       \
    }

/* Decodes a sequence header from sj: the picture size, the aspect ratio and picture rate codes,
 * the bit rate and the VBV buffer size, and the constrained parameters flag. Skips the two
 * quantizer matrices when they are there. Counts the header, clears the handle's picture counts,
 * works out the size in macroblocks, copies four of the values to the picture attributes and
 * gives the rest of the chunk back to sj. Returns 0. */
__attribute__((section(".text.mpvhdec_DecShcSj")))
int mpvhdec_DecShcSj(MpvHandle *hn, SjObj *sj)
{
    SjChunk tail;
    MpvPicAtr *atr = &hn->picAtr;
    SjChunk *ck = &hn->ck;
    char *p;
    char *end;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    unsigned int v;
    int i;

    hn->cur = MPV_UDCH_SHC;
    atr->unk34++;
    hn->unk3FC = 0;
    hn->unk400 = 0;
    atr->unk68 = 0;
    sj->vt->getChunk(sj, 1, 0x7FFFFFFF, ck);
    p = (char *)((int)ck->data & ~3);   /* (int): the address rounded down to a word (0x36A820) */
    bitpos = ((int)ck->data - (int)p) * 8;
    p += 4;                             /* the start code */
    MPV_LOADW(nxt);
    mpvAlignP(&acc, nxt, bitpos);
    MPV_LOADW(nxt);
    MPV_GETBITS(atr->width, 12);
    MPV_GETBITS(atr->height, 12);
    MPV_GETBITS(hn->unk2A4, 4);
    /* Stored once for both ways through the macro (0x36AAD0). */
    MPV_GETBITS(v, 4);
    atr->rate = v;
    MPV_GETBITS(hn->bitRate, 18);
    MPV_SKIPBITS(1);                    /* the marker bit */
    MPV_GETBITS(hn->blocks, 10);
    MPV_GETBIT(hn->unk2B0);
    MPV_GETBIT(v);
    if (v != 0) {
        SKIP_MATRIX();
    }
    MPV_GETBIT(v);
    if (v != 0) {
        SKIP_MATRIX();
    }

    /* The end of the bytes in use: bitpos bits into the word that starts 8 bytes before p. */
    end = p + ((bitpos + 7) >> 3) - 8;
    atr->f08 = (atr->width + 15) >> 4;
    atr->f0C = (atr->height + 15) >> 4;
    hn->unk344 = atr->f0C * atr->f08 - 1;
    atr->unk48 = hn->bitRate;
    atr->unk4C = hn->blocks;
    atr->unk59 = hn->unk2A4;
    atr->unk5A = hn->unk2B0;
    SJ_SplitChunk(ck, end - (char *)hn->ck.data, ck, &tail);    /* (char *): a byte count */
    sj->vt->putChunk(sj, 0, ck);
    sj->vt->ungetChunk(sj, 1, &tail);
    return 0;
}
