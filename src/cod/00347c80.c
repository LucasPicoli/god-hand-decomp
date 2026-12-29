/* cygnus-2.96 matched TU. */

#include "godhand/mwsfd.h"
#include "godhand/globals.h"
#include "godhand/lsc.h"

/* Forward a request to the handle's stream, or report a bad handle state. */
__attribute__((section(".text.MwsfdHn_forwardStmRequest")))
void MwsfdHn_forwardStmRequest(MwsfdHn *mw, char *fname, int ofst, int nsct)
{
    if (GetField0OrZero_346828(mw) != 1) {
        MWSFSVM_Error(D_004590D8);
        return;
    }
    func_00335638(mw->lsc, fname, 0, ofst, nsct);
}
