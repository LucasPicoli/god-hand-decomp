/* cygnus-2.96 matched TU. */
#include "godhand/mwsfsvr.h"

__attribute__((section(".text.mwsfcre_UsrMalloc")))
void *mwsfcre_UsrMalloc(int n)
{
    MwsfsvrWork *w;

    w = GetD003EC7E0_3452B0();
    return w->alloc(w->obj, n);
}
