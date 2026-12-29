/* cygnus-2.96 matched TU. */

#include "godhand/mwsfd.h"
#include "godhand/globals.h"
#include "godhand/lsc.h"

extern int GetField0OrZero_346828(MwsfdHn *mw);

/* Forward a request to the handle's stream, or report a bad handle state. */
__attribute__((section(".text.MwsfdHn_forwardStmRequest")))
void MwsfdHn_forwardStmRequest(MwsfdHn *mw, int a1, int a2, int a3)
{
    if (GetField0OrZero_346828(mw) != 1) {
        MWSFSVM_Error(D_004590D8);
        return;
    }
    /* a1 is the file name: mwsfHn.h and the callers in 00347968.c still pass it as an int. */
    func_00335638(mw->stm, (char *)a1, 0, a2, a3);
}
