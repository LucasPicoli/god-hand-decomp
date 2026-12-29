/* cygnus-2.96 */
#include "godhand/mwsfd.h"

extern void func_00348E18(void *);
extern void mwsfsvr_StartSfd(void *);

__attribute__((section(".text.mwsfsvr_StartPlayback")))
void mwsfsvr_StartPlayback(MwsfdHn *mw)
{
    int *flag = &mw->slot[1].flag;
    if (mw->slot[0].flag == 1 || *flag == 1)
        func_00348E18(mw);
    else
        mwsfsvr_StartSfd(mw);
}
