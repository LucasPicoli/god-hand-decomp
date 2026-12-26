/* cygnus-2.96, CRI ADX: stereo decode dispatch on the D_003EC660 mode flag. */
#include "godhand/globals.h"
#include "godhand/adxPd.h"

__attribute__((section(".text.ADX_DecodeSte4")))
int ADX_DecodeSte4(signed char *ibuf, int nblk, short *obufL, short *dlyL, short *obufR,
                   short *dlyR, short coef0, short coef1, short *key, short keyMul, short keyAdd)
{
    if (D_003EC660 == 0) {
        return ADX_DecodeSte4AsSte(ibuf, nblk, obufL, dlyL, obufR, dlyR, coef0, coef1, key, keyMul,
                                   keyAdd);
    }
    return func_003420E0(ibuf, nblk, obufL, dlyL, obufR, dlyR, coef0, coef1, key, keyMul, keyAdd);
}
