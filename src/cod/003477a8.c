/* cygnus-2.96: mwPlyEntryFname, queues a file name on an open handle,
 * counting successful requests and flagging the handle on failure. */
#include "godhand/mwsfd.h"
#include "godhand/globals.h"
extern int func_003355C8(void *lsc, char *fname);

__attribute__((section(".text.mwPlyEntryFname")))
void mwPlyEntryFname(MwsfdHn *hn, char *fname)
{
    if (GetField0OrZero_346828(hn) != 1) {
        MWSFSVM_Error(D_00458E80);
        return;
    }
    if (fname == 0) {
        MWSFSVM_Error(D_00458EB0);
        return;
    }
    if (func_003355C8(hn->lsc, fname) < 0) {
        hn->stat = 4;
        MWSFSVM_Error(D_00458EE0, fname);
        return;
    }
    hn->nreq++;
}
