/* cygnus-2.96 matched TU. */
#include "godhand/M2vHn.h"

/* Reads the next big-endian word into nxt; the (unsigned char) casts zero-extend the
 * bytes, as parseShc's REFILL does. */
#define REFILL() \
    nxt = *p++; \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++; /* zero-extends */ \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++; /* zero-extends */ \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++ /* zero-extends */

/* Parses an MPEG-1/2 sequence_end_code: counts it, counts an error when the
 * parser expected another header (any state but 0 or 0x80, or a pending
 * extension), reads the code into seqEndCode and clears the expected header.
 * Returns the address past the code. ctx is the decoder handle and the reads
 * go through byte pointers, as in parseShc. */
__attribute__((section(".text.parseSec")))
char *parseSec(char *ctx, char *start)
{
    M2vSeq *d;
    char *p;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    int state;

    d = &((M2vHandle *)ctx)->seq;   /* ctx is the handle, passed as char * as to parseShc */
    d->lastHeader = 1;
    d->secCount = d->secCount + 1;
    state = d->expectedCode;
    if ((state != 0 && state != 0x80) || d->expectedExtId != 0) {
        d->errCount = d->errCount + 1;
    }

    p = (char *)((int)start & ~3);  /* the aligned word holding start */
    bitpos = ((int)start - (int)p) * 8;    /* start's bit offset in that word */

    /* The first word, as REFILL reads it (the casts zero-extend each byte). */
    acc = *p++;
    acc <<= 8;
    acc |= (unsigned char)*p++; /* zero-extends */
    acc <<= 8;
    acc |= (unsigned char)*p++; /* zero-extends */
    acc <<= 8;
    acc |= (unsigned char)*p++; /* zero-extends */
    REFILL();

    acc <<= bitpos;
    if (bitpos != 0) {
        d->seqEndCode = acc | (nxt >> (32 - bitpos));
        acc = nxt << bitpos;
    } else {
        d->seqEndCode = acc;
        acc = nxt;
    }
    REFILL();

    d->expectedCode = 0;
    d->expectedExtId = 0;
    return start + ((bitpos + (p - start) * 8 - 64 + 7) / 8);
}
