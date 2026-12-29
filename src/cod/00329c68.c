/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/adxPly.h"
#include "godhand/mwsfd.h"

extern void NoOp_33E6A8(void);
extern void NoOp_33E6B0(void);
extern void SndVol_applyRate(void *o, float f, int a1, int a2);
extern void MWSFD_SetReqSvrBdrHn(MwsfdHn *mw, int a1);
extern void mwPlyReleaseSeamless(void *a0);

__attribute__((section(".text.ADXT_SetReloadTime")))
void ADXT_SetReloadTime(void *o, float f, int a1, int a2) {
    NoOp_33E6A8();
    SndVol_applyRate(o, f, a1, a2);
    NoOp_33E6B0();
}

__attribute__((section(".text.adxt_start_stm")))
void adxt_start_stm(AdxPly *adxt, char *fname, void *dir, int ofst, int nsct) {
    func_00328C80(adxt->stm, adxt->minsct << 11, adxt->maxsct << 11);
    ADXSTM_SetEos(adxt->stm, D_003D1404);
    ADXSTM_EntryEosFunc(adxt->stm, 0, 0);
    func_003280D8(adxt->stm, 0);
    ADXSTM_StopNw(adxt->stm);
    ADXSTM_ReleaseFileNw(adxt->stm);
    ADXSTM_BindFileNw(adxt->stm, fname, dir, ofst, nsct);
    func_003281C8(adxt->stm);
    adxt_start_sj(adxt, adxt->sjf);
}

__attribute__((section(".text.mwsfsvr_ExecForceSvrBdr")))
void mwsfsvr_ExecForceSvrBdr(MwsfdHn *mw) {
    int i;
    for (i = 0; i < 10; i++) {
        MWSFD_SetReqSvrBdrHn(mw, 1);
        ADXM_WaitVsync();
        MWSFD_SetReqSvrBdrHn(mw, 0);
        if (mw->forceSvrBdr != 1) break;
    }
}

__attribute__((section(".text.mwPlyReleaseLp")))
void mwPlyReleaseLp(MwsfdHn *mw) {
    if (GetField0OrZero_346828(mw) != 1) {
        MWSFSVM_Error(D_00458FD8);
        return;
    }
    mwPlySetSeamlessLp(mw, 0);
    mwPlyReleaseSeamless(mw);
    mw->lpStat = 4;
}
