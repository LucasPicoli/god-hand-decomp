/* cygnus-2.96 matched TU. */
#include "godhand/mwsfd.h"
#include "godhand/mwsfsvr.h"

/* mwsfd create check: -1 when prm->unk18[0] is 0 and the server work has no alloc or no freep
 * function, else 0. */
__attribute__((section(".text.mwsfcre_IsOkUsrMalloc")))
int mwsfcre_IsOkUsrMalloc(MwsfdCrePrm *prm)
{
    MwsfsvrWork *work = GetD003EC7E0_3452B0();

    int ret = 0;

    if (prm->unk18[0] == 0) {
        /* two tests: as one || test, 21 for 20 instructions */
        if (work->alloc == 0)
            ret = -1;
        if (work->freep == 0)
            ret = -1;
    }
    return ret;
}
