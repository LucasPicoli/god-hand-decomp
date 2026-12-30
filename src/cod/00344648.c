/* cygnus-2.96 matched TU. */
#include "godhand/mwsfsvr.h"

typedef struct W {
    char pad0[0x28];
    void *(*alloc)(void *obj, int n);
    void *(*freep)(void *obj, void *p);
    void *obj;
} W;

__attribute__((section(".text.mwsfcre_UsrMalloc")))
void *mwsfcre_UsrMalloc(int n)
{
    W *w;

    w = (W *)GetD003EC7E0_3452B0(); /* (W *): W has alloc and freep as functions */
    return w->alloc(w->obj, n);
}
