/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

extern void mwPlyExecInfiniteLoopServer(int a0);
extern int Forward349480_349468(int a0);

/* MATCH via cygnus-2.96 +drop-freorder. */



__attribute__((section(".text.mwPlyGetSfdHn")))
SftimHn *mwPlyGetSfdHn(MwsfdHn *mw) {
    if (GetField0OrZero_346828(mw) != 1) {
        MWSFSVM_Error(D_00458238);
        return 0;
    }
    return mw->sfd;
}

/* MATCH via cygnus-2.96 +drop-freorder. */



__attribute__((section(".text.mwPlyGetInputSj")))
SjObj *mwPlyGetInputSj(MwsfdHn *mw) {
    if (GetField0OrZero_346828(mw) != 1) {
        MWSFSVM_Error(D_00458758);
        return 0;
    }
    return mw->inputSj;
}

/* MATCH via cygnus-2.96 +drop-freorder. */



__attribute__((section(".text.MWSFSVR_MainThrdProc")))
int MWSFSVR_MainThrdProc(int a0) {
    int r;
    int c;
    mwPlyExecInfiniteLoopServer(a0);
    c = MWSFSVR_GetDecSvrFromIprm();
    r = 0;
    if (c == 1) {
        r = Forward349480_349468(a0);
    }
    return r;
}
