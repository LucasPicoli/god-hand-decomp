/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"

__attribute__((section(".text.ADXB_ExecOneWav8")))
void ADXB_ExecOneWav8(ADX_BASIC *adxb)
{
    AdxDecPara *dp;
    Sint16 *pcmbuf_l;
    Sint16 *pcmbuf_r;
    Uint8 *ibuf;
    Sint32 ndata;
    Sint32 i;

    dp = &adxb->dp;
    ibuf = (Uint8 *)dp->ibuf;
    if (adxb->stat == 1) {
        if (Obj33F8_GetWord_C_FA68(adxb->xpd) == 0) {
            adxb->getwrfunc(adxb->getwrobj, &dp->wpos, &dp->nroom, &dp->lp_nsmpl);
            ndata = dp->pcmbsize - dp->wpos;
            if (dp->nroom < ndata) ndata = dp->nroom;
            if (dp->niblk < ndata) ndata = dp->niblk;
            pcmbuf_l = dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                pcmbuf_r = dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = (ibuf[i * 2] + 0xff80) << 8;
                    pcmbuf_r[i] = (ibuf[i * 2 + 1] + 0xff80) << 8;
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = (ibuf[i] + 0xff80) << 8;
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = ndata;
            adxb->ndeclen = ndata * adxb->nch;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}
