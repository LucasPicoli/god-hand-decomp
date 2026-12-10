/* cygnus-2.96 matched TU. */

/* parked 497/502 (99.0%), cygnus-2.96 drop -freorder-blocks, insn delta +2. Residue: the beqz that
 * skips the non-intra matrix loop keeps an empty delay slot; retail fills it with the loop count li
 * 0x3F, and the loop label then needs no alignment nop. Loop spellings (raw, countdown,
 * function-scope k, barrier) and the permuter did not move it. */
/* cygnus-2.96, -freorder-blocks dropped (sibling parseEsc / func_00372028). */
#include "godhand/M2vHn.h"

extern void func_0036E200(void *a0);

#define REFILL()                                    \
    nxt = *p++;                                     \
    nxt <<= 8;                                      \
    nxt |= (unsigned char)*p++;                     \
    nxt <<= 8;                                      \
    nxt |= (unsigned char)*p++;                     \
    nxt <<= 8;                                      \
    nxt |= (unsigned char)*p++

#define GETBITS(n, dst)                                             \
    if (bitpos >= 32 - (n)) {                                       \
        bitpos -= 32 - (n);                                         \
        if (bitpos != 0) {                                          \
            acc |= nxt >> ((n) - bitpos);                           \
            (dst) = acc >> (32 - (n));                              \
            acc = nxt << bitpos;                                    \
        } else {                                                    \
            (dst) = acc >> (32 - (n));                              \
            acc = nxt;                                              \
        }                                                           \
        REFILL();                                                   \
    } else {                                                        \
        (dst) = acc >> (32 - (n));                                  \
        acc <<= (n);                                                \
        bitpos += (n);                                              \
    }

#define SKIPBITS(n)                                                 \
    bitpos += (n);                                                  \
    if (bitpos >= 32) {                                             \
        bitpos -= 32;                                               \
        acc = nxt << bitpos;                                        \
        REFILL();                                                   \
    } else {                                                        \
        acc <<= (n);                                                \
    }

#define SKIPMATRIX()                                                \
    {                                                               \
        int k;                                                      \
        for (k = 0; k < 64; k++) {                                  \
            SKIPBITS(8);                                            \
        }                                                           \
    }

/* Parses an MPEG-1/2 sequence_header (sizes, aspect ratio, frame rate, bit
 * rate, VBV size, quantiser matrix flags) into the decoder state at
 * ctx + 0x160, then derives the picture sizes and counts out-of-range
 * values as errors. */
__attribute__((section(".text.parseShc")))
char *parseShc(char *ctx, char *start)
{
    M2vSeq *d;
    char *p;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    int state;

    d = &((M2vHandle *)ctx)->seq;
    d->lastHeader = 1;
    d->shcCount = d->shcCount + 1;
    d->unk4A4 = 0;
    d->unk4A8 = 0;
    d->unk4AC = 0;
    state = d->expectedCode;
    if ((state != 0 && state != 0x40) || d->expectedExtId != 0) {
        d->errCount = d->errCount + 1;
    }
    func_0036E200(d);

    p = (char *)((int)start & ~3);
    bitpos = ((int)start - (int)p) * 8;

    acc = *p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    REFILL();

    acc <<= bitpos;
    if (bitpos != 0) {
        d->startCode = acc | (nxt >> (32 - bitpos));
        acc = nxt << bitpos;
    } else {
        d->startCode = acc;
        acc = nxt;
    }
    REFILL();

    GETBITS(12, d->horizontalSizeValue);
    GETBITS(12, d->verticalSizeValue);
    GETBITS(4, d->aspectRatio);
    GETBITS(4, d->frameRateCode);
    GETBITS(18, d->bitRateValue);
    GETBITS(1, d->markerBit);
    GETBITS(10, d->vbvBufferSizeValue);
    GETBITS(1, d->constrainedParameters);
    GETBITS(1, d->loadIntraQ);
    if (d->loadIntraQ) {
        SKIPMATRIX();
    }
    GETBITS(1, d->loadNonIntraQ);
    {
        int k = 63;
        if (d->loadNonIntraQ) {
            do {
                SKIPBITS(8);
            } while (--k >= 0);
        }
    }

    calcHvSize((int *)d);
    func_0036E378(d);
    if (d->horizontalSize == 0) {
        d->errCount = d->errCount + 1;
    }
    if (d->verticalSize == 0) {
        d->errCount = d->errCount + 1;
    }
    if (d->aspectRatio - 1 >= 4) {
        d->errCount = d->errCount + 1;
    }
    if (d->frameRateCode - 1 >= 8) {
        d->errCount = d->errCount + 1;
    }
    d->expectedCode = 0x10;
    d->expectedExtId = 1;

    return start + ((bitpos + (p - start) * 8 - 64 + 7) / 8);
}
