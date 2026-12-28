/* cygnus-2.96 matched TU — CRI libadxe, recovered from recvx-decomp (CC0). */
#include "godhand/adxbObj.h"

__attribute__((section(".text.ADXB_EvokeExpandSte")))
void ADXB_EvokeExpandSte(ADX_BASIC *adxb, Sint32 nblk) {
    AdxDecPara *dp;
    AdxDec *xpd;
    Sint16 *obuf_l;
    dp = &adxb->dp;
    xpd = adxb->xpd;
    obuf_l = dp->pcmbuf;
    obuf_l += dp->wpos;
    ADXPD_EntrySte(xpd, dp->ibuf, nblk * 2, obuf_l, obuf_l + dp->pcmbdist);
    ADXPD_Start(xpd);
}
