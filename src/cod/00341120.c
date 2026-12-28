/* cygnus-2.96 matched TU. */
/* ADX decode, swap-copy path: byteswap the input halfwords into the left and right PCM rings, then publish the result through the add-write callback. */
#include "godhand/adxbObj.h"

__attribute__((section(".text.AdxDecodeSwapCopy")))
void AdxDecodeSwapCopy(ADX_BASIC *adxb)
{
    AdxDecPara *dp;
    Uint16 *pcmbuf_l;
    Uint16 *pcmbuf_r;
    Uint16 tmp;
    Uint16 *ibuf;
    Sint32 ndata;
    Sint32 i;

    dp = &adxb->dp;
    ibuf = (Uint16 *)dp->ibuf;
    if (adxb->stat == 1) {
        if (Obj33F8_GetWord_C_FA68(adxb->xpd) == 0) {
            adxb->getwrfunc(adxb->getwrobj, &dp->wpos, &dp->nroom, &dp->lp_nsmpl);
            ndata = dp->pcmbsize - dp->wpos;
            if (dp->nroom < ndata) ndata = dp->nroom;
            if (dp->niblk < ndata) ndata = dp->niblk;
            pcmbuf_l = (Uint16 *)dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                pcmbuf_r = (Uint16 *)dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < ndata; i++) {
                    tmp = ibuf[i * 2];
                    pcmbuf_l[i] = (tmp >> 8) | ((tmp << 8) & ~0xFF);
                    tmp = ibuf[i * 2 + 1];
                    pcmbuf_r[i] = (tmp >> 8) | ((tmp << 8) & ~0xFF);
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = (ibuf[i] >> 8) | ((ibuf[i] << 8) & ~0xFF);
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = ndata;
            adxb->ndeclen = ndata * adxb->nch * 2;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}
