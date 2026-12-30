/* cygnus-2.96 matched TU. */
#include "godhand/mwsfsvr.h"

__attribute__((section(".text.mwsfcre_UsrFree")))
void mwsfcre_UsrFree(void *p)
{
    MwsfsvrWork *w;

    w = GetD003EC7E0_3452B0();
    w->freep(w->obj, p);
}
