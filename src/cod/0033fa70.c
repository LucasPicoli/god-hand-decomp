/* cygnus-2.96 cannot reproduce these three; sn-2.95.3-136 matches all three.
 * They were carved out of src/cod/0033f8.c, which is pinned to cygnus-2.96.
 * A TU carries one compiler key, so the three live here. */
#include "godhand/adxPd.h"

/* Queues a mono pass on a free decoder; returns 0 when it isn't free. */
__attribute__((section(".text.func_0033FA70")))
int func_0033FA70(AdxDec *dec, signed char *ibuf, int nblk, short *obufL, short *obufR) {
    if (dec->stat != ADXPD_STAT_FREE) {
        return 0;
    }
    dec->ibuf = ibuf;
    dec->nblk = nblk;
    dec->nch = 1;
    dec->obufL = obufL;
    dec->obufR = obufR;
    return 1;
}

/* The same for stereo. */
__attribute__((section(".text.ADXPD_EntrySte")))
int ADXPD_EntrySte(AdxDec *dec, signed char *ibuf, int nblk, short *obufL, short *obufR) {
    if (dec->stat != ADXPD_STAT_FREE) {
        return 0;
    }
    dec->ibuf = ibuf;
    dec->nblk = nblk;
    dec->nch = 2;
    dec->obufL = obufL;
    dec->obufR = obufR;
    return 1;
}

/* The same as func_0033FA70; ADXB_EvokeExpandPl2 uses this one. */
__attribute__((section(".text.func_0033FAD0")))
int func_0033FAD0(AdxDec *dec, signed char *ibuf, int nblk, short *obufL, short *obufR) {
    if (dec->stat != ADXPD_STAT_FREE) {
        return 0;
    }
    dec->ibuf = ibuf;
    dec->nblk = nblk;
    dec->nch = 1;
    dec->obufL = obufL;
    dec->obufR = obufR;
    return 1;
}
