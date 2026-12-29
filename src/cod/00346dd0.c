/* cygnus-2.96: Sofdec stream record lookups (0x346DD0..). */

#include "godhand/mwsfd.h"

__attribute__((section(".text.MWSFD_IsColAdjFile")))
int MWSFD_IsColAdjFile(MwsfdHn *mw, int no)
{
    int i = no % MWSFD_SUD_NUM;

    if (mw->sud[i].state != 1) {
        return 0;
    }
    return mw->sud[i].type;
}

__attribute__((section(".text.MWSFD_GetFxType")))
int MWSFD_GetFxType(MwsfdHn *mw, int no)
{
    int i = no % MWSFD_SUD_NUM;

    if (mw->sud[i].state != 1) {
        return 0x11;
    }
    return mw->sud[i].ccs;
}
