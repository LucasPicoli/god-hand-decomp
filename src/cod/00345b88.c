/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"


__attribute__((section(".text.func_00345B88")))
int func_00345B88(MwsfdHn *mw) {
    SftimHn *h = mw->sfd;
    int r;
    int ret;
    if (h == 0) {
        return 0;
    }
    r = SFD_GetPaStat(h);
    if (r == 0) {
        ret = 0;
        goto out;
    }
    if (r == 1) {
        ret = 1;
        goto out;
    }
    MWSFSVM_Error(D_00457EC8, r);
    ret = 0;
out:
    return ret;
}
