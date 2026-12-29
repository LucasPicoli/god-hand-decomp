/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"

__attribute__((section(".text.ADXB_ExecOneWav4")))
void ADXB_ExecOneWav4(ADX_BASIC *adxb)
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
                    pcmbuf_l[i] = ibuf[i * 4] | (ibuf[i * 4 + 2] << 8);
                    pcmbuf_r[i] = ibuf[i * 4 + 1] | (ibuf[i * 4 + 3] << 8);
                }
            } else {
                for (i = 0; i < ndata; i++) {
                    pcmbuf_l[i] = ibuf[i * 2] | (ibuf[i * 2 + 1] << 8);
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

/* One decode step of a WAV stream, by its sample coding; another coding decodes nothing. */
__attribute__((section(".text.ADXB_ExecOneWav")))
void ADXB_ExecOneWav(ADX_BASIC *adxb)
{
    if (adxb->cdctype == ADXB_CDC_4BIT) {
        ADXB_ExecOneWav4(adxb);
    } else if (adxb->cdctype == ADXB_CDC_PCM8) {
        ADXB_ExecOneWav8(adxb);
    } else if (adxb->cdctype == ADXB_CDC_PCM16) {
        func_0033E0A8(adxb);
    }
}
