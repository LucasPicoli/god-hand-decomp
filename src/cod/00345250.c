/* cygnus-2.96 matched TU. */
#include "godhand/mwsfd.h"

__attribute__((section(".text.MWSFD_GetTotalFrmNum")))
int MWSFD_GetTotalFrmNum(MwsfdHn *mw)
{
    int i = mw->stmNo % MWSFD_SUD_NUM;

    if (mw->sud[i].state != 1)
        return 0;
    return mw->sud[i].totalFrm;
}
