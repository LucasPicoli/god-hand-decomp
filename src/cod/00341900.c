/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"

extern Sint32 ADX_DecodeInfoAu(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen, Sint8 *code,
                               Sint8 *bps, Sint8 *blksize, Sint8 *nch, Sint32 *sfreq,
                               Sint32 *total_nsmpl, Sint32 *nsmpl_blk, Sint32 *cdc);

__attribute__((section(".text.ADXB_DecodeHeaderAu")))
Sint32 ADXB_DecodeHeaderAu(ADX_BASIC *adxb, Sint8 *ibuf, Sint32 ibuflen)
{
    Sint16 dlen;
    Sint32 cdc;

    adxb->hdcdflag = 1;
    if (ADX_DecodeInfoAu(ibuf, ibuflen, &dlen, &adxb->code, &adxb->bps, &adxb->blklen,
                         &adxb->nch, &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl,
                         &cdc) < 0) {
        return 0;
    }
    adxb->cof = 0;
    adxb->lp_eofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_spos = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->lp_type = 0;
    adxb->nloop = 0;
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->fmttype = ADXB_FMT_AU;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    adxb->total_ndecsmpl = 0;
    adxb->cdctype = cdc;
    return dlen;
}
