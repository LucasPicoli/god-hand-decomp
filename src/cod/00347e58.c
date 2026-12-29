/* cygnus-2.96 matched TU. */
/* mwPlyLinkStm, as its error strings (D_004591A0, D_004591D0) name it. */
#include "godhand/globals.h"
#include "godhand/mwsfHn.h"
#include "godhand/mwsfd.h"

/* Set the handle's stream link switch, and the one of both stream slots. Turning it on while it is
 * off also sets SFD concat play (an error is reported if that fails). Turning it off while it is on
 * sets the byte at 0x71, on which func_003490B0 ends the SFD supply once the stream is idle. An
 * invalid handle is reported and nothing is changed. */
__attribute__((section(".text.mwPlyLinkStm")))
void mwPlyLinkStm(MwsfdHn *mw, int on)
{
    void *sfd;
    signed char *lnk;

    if (GetField0OrZero_346828(mw) != 1) {
        MWSFSVM_Error(D_004591A0);
        return;
    }
    /* Loaded before the tests, as retail does (0x347EA8): with mw->sfd at the call, 5 words of 48
     * differ. */
    sfd = mw->sfd;
    if (mw->busy == 1 && on == 0)
        mw->stopReq = 1;
    /* Retail reads the switch again after the store (0x347EB4). A plain second mw->busy is folded
     * into the first, 49 for 48 instructions, so it is read through a pointer. */
    lnk = &mw->busy;
    if (*lnk == 0 && on == 1 && SFD_SetConcatPlay(sfd) != 0)
        MWSFSVM_Error(D_004591D0);
    MWSST_SetLnkSw(&mw->slot[0], on);
    MWSST_SetLnkSw(&mw->slot[1], on);
    mw->busy = on;
}
