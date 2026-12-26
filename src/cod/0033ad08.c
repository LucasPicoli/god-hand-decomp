/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/adxbObj.h"

__attribute__((section(".text.ADXB_DecodeHeaderAc3")))
int ADXB_DecodeHeaderAc3(ADX_BASIC *adxb, Sint8 *ibuf, Sint32 ibuflen) {
    if (adxb->ac3 == 0) {
        return 0;
    }
    adxb->total_ndecsmpl = 0;
    adxb->hdcdflag = 1;
    adxb->blknsmpl = 0x600;
    adxb->nch = 1;
    adxb->bps = ADXB_DEF_BPS;
    adxb->total_nsmpl = ADXB_DEF_TOTAL;
    adxb->blklen = ADXB_DEF_BLKLEN;
    adxb->fmttype = ADXB_FMT_AC3;
    adxb->dp.nch = 1;
    adxb->dp.blksize = ADXB_DEF_BLKLEN;
    adxb->dp.blknsmpl = 0x600;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    adxb->cof = 0;
    adxb->nloop = 0;
    adxb->lp_type = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->lp_spos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_eofst = 0;
    adxb->sfreq = ADXB_DEF_SFREQ;
    return 1;
}

__attribute__((section(".text.sj_hexstr_to_val")))
int sj_hexstr_to_val(char *s) {
    int v;

    v = D_003E8C08[s[0]];
    v = (v << 4) + D_003E8C08[s[1]];
    v = (v << 4) + D_003E8C08[s[2]];
    v = (v << 4) + D_003E8C08[s[3]];
    v = (v << 4) + D_003E8C08[s[4]];
    v = (v << 4) + D_003E8C08[s[5]];
    v = (v << 4) + D_003E8C08[s[6]];
    return v;
}

typedef struct {
    char b[0x1800];
} Blk1800;

__attribute__((section(".text.CFT_MakeArgb8888ColAdjTbl")))
void CFT_MakeArgb8888ColAdjTbl(void *dst) {
    *(Blk1800 *)dst = *(Blk1800 *)D_003F0298;
}
