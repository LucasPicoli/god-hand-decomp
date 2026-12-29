/* cygnus-2.96 matched TU. */
#include "godhand/mwsfd.h"

extern void SetField_1_35FC58(int a0, int a1);

__attribute__((section(".text.mwsfsfx_DecideCompoMode")))
void mwsfsfx_DecideCompoMode(MwsfdHn *mw, int *frm) {
    int s1;
    if (mw->compoReq == 0) {
        int r = MWSFD_GetFxType(mw, frm[0xC]);
        if (r != -1)
            mw->compoMode = r;
        else
            mw->compoMode = 0x11;
        s1 = mw->compoMode;
    } else {
        s1 = mw->compoReq;
    }
    SetField_1_35FC58(func_00346C48(mw), s1);
}
