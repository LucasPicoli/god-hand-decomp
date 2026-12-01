/* cygnus-2.96 matched TU. */
#include "godhand/M2vHn.h"

#define REFILL() \
    nxt = *p++; \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++; \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++; \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++

#define GETBITS(n, field) \
    if (bitpos >= 32 - (n)) { \
        bitpos -= 32 - (n); \
        if (bitpos != 0) { \
            acc |= nxt >> ((n) - bitpos); \
            (field) = acc >> (32 - (n)); \
            acc = nxt << bitpos; \
        } else { \
            (field) = acc >> (32 - (n)); \
            acc = nxt; \
        } \
        REFILL(); \
    } else { \
        (field) = acc >> (32 - (n)); \
        acc <<= (n); \
        bitpos += (n); \
    }

/* Parses an MPEG-1 group_of_pictures_header (time code, closed_gop, broken_link) into decoder state at ctx + 0x160. */
__attribute__((section(".text.func_00372028")))
char *func_00372028(char *ctx, char *start)
{
    M2vSeq *d;
    char *p;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    int state;

    /* ctx is the M2V handle; its callers pass it as char *. */
    d = &((M2vHandle *)ctx)->seq;
    d->lastHeader = 2;
    d->gopCount = d->gopCount + 1;
    d->unk4A4 = 0;
    d->unk4A8 = 0;
    d->unk4AC = 0;
    state = d->expectedCode;
    if ((state != 0 && state != 8) || d->expectedExtId != 0) {
        d->errCount = d->errCount + 1;
    }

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
        d->gopStartCode = acc | (nxt >> (32 - bitpos));
        acc = nxt << bitpos;
    } else {
        d->gopStartCode = acc;
        acc = nxt;
    }
    REFILL();

    GETBITS(1, d->dropFrame);
    GETBITS(5, d->hours);
    GETBITS(6, d->minutes);
    GETBITS(1, d->markerBit);
    GETBITS(6, d->seconds);
    GETBITS(6, d->pictures);
    GETBITS(1, d->closedGop);
    GETBITS(1, d->brokenLink);

    return start + ((bitpos + (p - start) * 8 - 64 + 7) / 8);
}
