/* ADXB decoder: free, default parameters, field getters and the snapshot of the block decoder. */
#include "godhand/criStm.h"
#include "godhand/adxbObj.h"

/* ── CALL CHAIN (4) — deferred ─────────────────────────── */
/* Release the block decoder and clear the whole object. */
__attribute__((section(".text.ADXB_Destroy")))
void ADXB_Destroy(ADX_BASIC *self) {
    if (self) {
        AdxDec *xpd = self->xpd;
        self->xpd = 0;
        ADXPD_Destroy(xpd);
        func_003A52F0(self, 0, sizeof(*self));
        self->used = 0;
    }
}

/* ── MEDIUM (1) — large initializer ───────────────────────────────────────*/
/* Fills the decoder's default stream parameters: 16-bit stereo at 48000 Hz in
 * 0x400-sample blocks with no end, the work block pointed at the output ring,
 * the default format copied in and the loop fields cleared. */
__attribute__((section(".text.ADXB_SetDefPrm")))
void ADXB_SetDefPrm(ADX_BASIC *self) {
    self->blknsmpl = ADXB_DEF_BLKNSMPL;
    self->hdcdflag = 1;
    self->sfreq = ADXB_DEF_SFREQ;
    self->nch = ADXB_DEF_NCH;
    self->bps = ADXB_DEF_BPS;
    self->total_nsmpl = ADXB_DEF_TOTAL;
    self->blklen = ADXB_DEF_BLKLEN;
    self->fmttype = self->defFmt;
    self->dp.nch = ADXB_DEF_NCH;
    self->dp.blksize = ADXB_DEF_BLKLEN;
    self->dp.blknsmpl = ADXB_DEF_BLKNSMPL;
    self->dp.pcmbuf = self->pcmbuf;
    self->dp.pcmbsize = self->pcmbsize;
    self->dp.pcmbdist = self->pcmbdist;
    self->curwpos = 0;
    self->cof = 0;
    self->nloop = 0;
    self->lp_type = 0;
    self->lp_ins_nsmpl = 0;
    self->lp_spos = 0;
    self->lp_sofst = 0;
    self->lp_epos = 0;
    self->lp_eofst = 0;
    self->total_ndecsmpl = 0;
}


/* ── ACCESSOR / BRANCHED_LEAF (15) ─────────────────────────────────────── */
__attribute__((section(".text.Obj33C8_SetFields_78_7C")))
void Obj33C8_SetFields_78_7C(ADX_BASIC *self, AdxbGetWrFn getwrfunc, void *getwrobj) {
    self->getwrfunc = getwrfunc;
    self->getwrobj = getwrobj;
}

__attribute__((section(".text.Obj33C8_GetShort_98")))
int Obj33C8_GetShort_98(ADX_BASIC *self) {
    return self->fmttype;
}

__attribute__((section(".text.Obj33C8_GetField_14")))
int Obj33C8_GetField_14(ADX_BASIC *self) {
    return self->sfreq;
}

__attribute__((section(".text.Obj33C8_GetByte_D")))
int Obj33C8_GetByte_D(ADX_BASIC *self) {
    return self->bps;
}

__attribute__((section(".text.Obj33C8_GetField_10")))
int Obj33C8_GetField_10(ADX_BASIC *self) {
    return self->blknsmpl;
}

__attribute__((section(".text.Obj33C8_GetField_18")))
int Obj33C8_GetField_18(ADX_BASIC *self) {
    return self->total_nsmpl;
}

__attribute__((section(".text.Obj33C8_GetShort_24")))
int Obj33C8_GetShort_24(ADX_BASIC *self) {
    return self->nloop;
}

__attribute__((section(".text.Obj33C8_GetField_28")))
int Obj33C8_GetField_28(ADX_BASIC *self) {
    return self->lp_spos;
}

__attribute__((section(".text.Obj33C8_GetField_2C_OrZeroIfNull")))
int Obj33C8_GetField_2C_OrZeroIfNull(ADX_BASIC *self) {
    if (!self) return 0;
    return self->lp_sofst;
}

__attribute__((section(".text.Obj33C8_GetField_30")))
int Obj33C8_GetField_30(ADX_BASIC *self) {
    return self->lp_epos;
}

__attribute__((section(".text.Obj33C8_GetField_34")))
int Obj33C8_GetField_34(ADX_BASIC *self) {
    return self->lp_eofst;
}

/* Size of the ADX AINF chunk, 0 without one. */
__attribute__((section(".text.ADXB_GetAinfLen")))
int ADXB_GetAinfLen(ADX_BASIC *self) {
    return self->ainfLen;
}

/* AINF volume offset. */
__attribute__((section(".text.ADXB_GetDefOutVol")))
short ADXB_GetDefOutVol(ADX_BASIC *self) {
    return self->defOutVol;
}

/* AINF pan offset of one channel. Byte arithmetic, not defPan[ch]: sn-2.95.3 emits other bytes for the index form. */
__attribute__((section(".text.ADXB_GetDefPan")))
short ADXB_GetDefPan(ADX_BASIC *self, int ch) {
    return *(short *)((char *)self->defPan + ch * 2);
}

/* ── CALL CHAIN (continued) ─────────────────────────────────────────────── */
/* Keep the block decoder's delay samples and key values. */
__attribute__((section(".text.ADXB_TakeSnapshot")))
void ADXB_TakeSnapshot(ADX_BASIC *self) {
    ADXPD_GetDly(self->xpd, self->snapDly0, self->snapDly1);
    Obj33F8_LoadU16Trio_34_FA10(self->xpd, &self->snapKey[0], &self->snapKey[1], &self->snapKey[2]);
}

/* Copy the kept delay samples and key values back into the block decoder. */
__attribute__((section(".text.ADXB_RestoreSnapshot")))
void ADXB_RestoreSnapshot(ADX_BASIC *self)
{
    ADXPD_SetDly(self->xpd, self->snapDly0, self->snapDly1);
    Obj33F8_StoreS16Trio_34_FA00(self->xpd, self->snapKey[0], self->snapKey[1], self->snapKey[2]);
}
