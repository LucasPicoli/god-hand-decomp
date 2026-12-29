/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

extern void Forward345D58_345D40(MwsfdHn *mw, SjObj *sj);
extern void MWSFPLY_SetFlowLimit(void *a0);
extern void func_003358B8(void *lsc);
extern void MWSFCRE_SetSupplySj(void *a0);
extern void ADXSTM_ReleaseFileNw(void *a0);
extern void ADXSTM_BindFileNw(void *a0, int a1, int a2, int a3, int a4);
extern void ADXSTM_SetEos(void *a0, void *a1);
extern void SFX_SetClipping(void *a0, int a1, int a2, int a3, int a4, int a5);
extern void sfxcnv_MakeDstBufInf(void *a0, int a1, int a2, void *a3, int a4);

__attribute__((section(".text.mwPlyStartSeamless")))
void mwPlyStartSeamless(MwsfdHn *mw) {
    SjObj *sj;

    if (GetField0OrZero_346828(mw) != 1) {
        MWSFSVM_Error(D_00458F10);
        return;
    }
    mwPlyLinkStm(mw, 1);
    Forward345D58_345D40(mw, mw->inputSj);
    MWSFPLY_SetFlowLimit(mw);
    func_003358B8(mw->lsc);
    sj = mw->playSj;
    if (sj != 0) {
        sj->vt->reset(sj);
    }
    MWSFCRE_SetSupplySj(mw);
    mw->latch = 0;
}

__attribute__((section(".text.MWSTM_SetFileRange")))
void MWSTM_SetFileRange(void *a0, int a1, int a2, int a3, void *a4) {
    ADXSTM_ReleaseFileNw(a0);
    ADXSTM_BindFileNw(a0, a1, a2, a3, (int)a4);
    ADXSTM_SetEos(a0, a4);
}

__attribute__((section(".text.SFX_Make1PlaneCftDstBuf")))
int SFX_Make1PlaneCftDstBuf(void *a0, int a1, int a2, int *a3, int a4, int a5, int a6, int a7) {
    SFX_SetClipping(a0, a1, a4, a5, a6, a7);
    sfxcnv_MakeDstBufInf(a0, a1, a2, a3, 0);
    *a3 = 1;
    return 1;
}
