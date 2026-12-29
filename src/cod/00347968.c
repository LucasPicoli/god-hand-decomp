/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

extern int func_00335950(void *lsc);
extern void func_00347AF8(MwsfdHn *mw, int patid, int fid);

__attribute__((section(".text.mwPlyStartFnameRangeLp")))
void mwPlyStartFnameRangeLp(MwsfdHn *mw, char *fname, int ofst, int nsct) {
    int r = GetField0OrZero_346828(mw);
    if (r != 1) {
        MWSFSVM_Error(D_00459110);
        return;
    }
    MWSFPLY_RecordFname(mw, fname);
    func_00335950(mw->lsc);
    MwsfdHn_forwardStmRequest(mw, fname, ofst, nsct);
    mwPlySetSeamlessLp(mw, 1);
    mwPlyStartSeamless(mw);
    mw->lpMode = 3;
    mw->lpOfst = ofst;
    mw->lpNsct = nsct;
    mw->lpOn = r;
    if (mw->lpRestart == 0) {
        mw->lpStat = r;
    }
}

__attribute__((section(".text.mwPlyStartFnameLp")))
void mwPlyStartFnameLp(MwsfdHn *mw, char *fname) {
    int r = GetField0OrZero_346828(mw);
    if (r != 1) {
        MWSFSVM_Error(D_00458F78);
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error(D_00458FA8);
        return;
    }
    MWSFPLY_RecordFname(mw, fname);
    func_00335950(mw->lsc);
    mwPlyEntryFname(mw, mw->fname);
    mwPlySetSeamlessLp(mw, 1);
    mwPlyStartSeamless(mw);
    mw->lpMode = r;
    mw->lpOn = r;
    if (mw->lpRestart == 0) {
        mw->lpStat = r;
    }
}

__attribute__((section(".text.mwPlyStartAfsLp")))
void mwPlyStartAfsLp(MwsfdHn *mw, int patid, int fid) {
    int r = GetField0OrZero_346828(mw);
    if (r != 1) {
        MWSFSVM_Error(D_004590A8);
        return;
    }
    func_00335950(mw->lsc);
    func_00347AF8(mw, patid, fid);
    mwPlySetSeamlessLp(mw, 1);
    mwPlyStartSeamless(mw);
    mw->lpMode = 2;
    mw->lpPatid = patid;
    mw->lpFid = fid;
    mw->lpOn = r;
    if (mw->lpRestart == 0) {
        mw->lpStat = r;
    }
}
