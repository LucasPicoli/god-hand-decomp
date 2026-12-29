/* cygnus-2.96 matched TU. */
#include "godhand/adxHdr.h"
#include "godhand/adxbObj.h"

__attribute__((section(".text.ADXB_ExecOneAuUlaw")))
void ADXB_ExecOneAuUlaw(ADX_BASIC *adxb)
{
    AdxDecPara *dp;
    Uint16 *pcmbuf_l;
    Uint16 *pcmbuf_r;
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
            pcmbuf_l = (Uint16 *)dp->pcmbuf + dp->wpos;
            if (adxb->nch == 2) {
                pcmbuf_r = (Uint16 *)dp->pcmbuf + (dp->pcmbdist + dp->wpos);
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = D_003EC460[ibuf[i * 2]];
                    pcmbuf_r[i] = D_003EC460[ibuf[i * 2 + 1]];
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = D_003EC460[ibuf[i]];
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

/* One decode step of an AU stream, by its sample coding; an unknown one is taken as 16-bit. */
__attribute__((section(".text.ADXB_ExecOneAu")))
void ADXB_ExecOneAu(ADX_BASIC *adxb)
{
    if (adxb->cdctype == ADXB_CDC_ULAW) {
        ADXB_ExecOneAuUlaw(adxb);
    } else if (adxb->cdctype == ADXB_CDC_PCM8) {
        func_00341B98(adxb);
    } else {
        func_00341A00(adxb);
    }
}
