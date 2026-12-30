/* cygnus-2.96 matched TU. */
#include "godhand/mwsfsvr.h"

__attribute__((section(".text.mwPlySetMallocFn")))
void mwPlySetMallocFn(void *fn1, void *fn2, void *obj)
{
    MwsfsvrWork *w;

    w = GetD003EC7E0_3452B0();
    w->alloc = fn1;
    w->freep = fn2;
    w->obj = obj;
}
