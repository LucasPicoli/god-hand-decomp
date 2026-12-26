/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/adxHdr.h"
#include "godhand/adxbObj.h"

extern int (*D_003E9D48)(int a0, void *a1);
extern void func_0033F1A8(void *a0, void *a1);

__attribute__((section(".text.ADXB_DecodeHeaderAdx")))
int ADXB_DecodeHeaderAdx(ADX_BASIC *adxb, Sint8 *ibuf, Sint32 ibuflen)
{
    short dly0[2];
    short dly1[2];
    short q[4];
    short h;
    Uint8 v;
    Uint8 ch;
    short w0, w1, w2;

    adxb->hdcdflag = 1;
    if (ADX_DecodeInfo(ibuf, ibuflen, &h, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch,
                      &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl) < 0) {
        return 0;
    }
    if (adxb->code >= 5) {
        if (adxb->ahx == 0) {
            func_0033F1A8(&D_00456888, &D_004568A8);
            return -1;
        }
        adxb->bps = 8;
        adxb->blklen = adxb->nch * 0xC0;
        adxb->blknsmpl = 0x60;
        adxb->fmttype = ADXB_FMT_AHX;
        adxb->cof = 0;
        adxb->nloop = 0;
        adxb->lp_type = 0;
        adxb->lp_ins_nsmpl = 0;
        adxb->lp_spos = 0;
        adxb->lp_sofst = 0;
        adxb->lp_epos = 0;
        adxb->lp_eofst = 0;
        adxb->total_ndecsmpl = 0;
        if (ADX_DecodeInfoExVer(ibuf, ibuflen, &v, &ch) < 0) {
            return 0;
        }
        q[0] = 0;
        if (func_0033D090(adxb, v, ch, adxb->total_nsmpl, &q[1], &q[2], &q[3]) < 0) {
            return -1;
        }
        if (D_003E9D48 != 0) {
            D_003E9D48(adxb->ahx, q);
        }
    } else {
        if (ADX_DecodeInfoExVer(ibuf, ibuflen, &v, &ch) < 0) {
            return 0;
        }
        if (func_0033D090(adxb, v, ch, adxb->total_nsmpl, &w0, &w1, &w2) < 0) {
            return -1;
        }
        Obj33F8_StoreS16Trio_34_FA00(adxb->xpd, w0, w1, w2);
        if (ADX_DecodeInfoExADPCM2(ibuf, ibuflen, &adxb->cof) < 0) {
            return 0;
        }
        if (ADX_DecodeInfoExIdly(ibuf, ibuflen, dly0, dly1) < 0) {
            return 0;
        }
        ADXPD_SetCoef(adxb->xpd, adxb->sfreq, adxb->cof);
        ADXPD_SetDly(adxb->xpd, dly0, dly1);
        ADX_DecodeInfoExLoop(ibuf, ibuflen, &adxb->lp_ins_nsmpl, &adxb->nloop, &adxb->lp_type,
                             &adxb->lp_spos, &adxb->lp_sofst, &adxb->lp_epos, &adxb->lp_eofst);
        ADX_DecodeInfoAinf(ibuf, ibuflen, &adxb->ainfLen, adxb->ainf, &adxb->defOutVol,
                           adxb->defPan);
        adxb->fmttype = ADXB_FMT_ADX;
    }
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    return h;
}
