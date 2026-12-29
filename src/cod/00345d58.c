/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

extern void MWSFD_SetProhibitServer(int a0);
extern void func_00345DF0(void *a0);
extern void mw_sfd_start_ex(void *a0);
extern void MWSFCRE_SetSupplySj(void *a0);
extern void Forward345D58_345D40(void *a0, int a1);
extern void MWSFPLY_ReqStartAfs(void *a0, int a1, int a2);
extern void func_0036CA38(void *a0, int a1);
extern void MWSST_SetOutVol(void *a0, int a1);

/* MATCH via cygnus-2.96. */







__attribute__((section(".text.mwply_StartSj")))
void mwply_StartSj(MwsfdHn *mw, SjObj *sj) {
    if (GetField0OrZero_346828(mw) != 1) {
        MWSFSVM_Error(D_00458038);
        return;
    }
    MWSFD_SetProhibitServer(1);
    func_00345DF0(mw);
    mw->playSj = sj;
    mw->unk1D0[1] = 0;
    mw->unk1D0[0] = 2;
    mw->unk1D0[2] = 0;
    mw->unk1D0[3] = 0;
    mw_sfd_start_ex(mw);
    MWSFD_SetProhibitServer(0);
    MWSFCRE_SetSupplySj(mw);
}

/* MATCH via cygnus-2.96. */






__attribute__((section(".text.mwPlyStartAfs")))
void mwPlyStartAfs(MwsfdHn *mw, int patid, int fid) {
    if (GetField0OrZero_346828(mw) != 1) {
        MWSFSVM_Error(D_00458110);
        return;
    }
    Forward345D58_345D40(mw, mwPlyGetInputSj(mw));
    MWSFPLY_ReqStartAfs(mw, patid, fid);
}

/* MATCH via cygnus-2.96. */





__attribute__((section(".text.mwPlySetOutVol")))
void mwPlySetOutVol(MwsfdHn *mw, int vol) {
    if (GetField0OrZero_346828(mw) != 1) {
        MWSFSVM_Error(D_00458628);
        return;
    }
    func_0036CA38(mw, vol);
    MWSST_SetOutVol(&mw->slot[0], vol);
    MWSST_SetOutVol(&mw->slot[1], vol);
}
