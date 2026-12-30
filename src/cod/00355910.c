/* cygnus-2.96 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/sftim.h"
#include "godhand/sif.h"

__attribute__((section(".text.viBufCreate")))
int viBufCreate(ViBuf *b, unsigned char *base, void *tagp, int nblk, void *ent, int nent)
{
    struct SemaParam sp;
    b->base = base;
    b->tagp = UNCACHED((unsigned int)tagp & 0x0FFFFFFF);
    b->ent = ent;
    b->nent = nent;
    b->nblk = nblk;
    b->size = nblk << 11;
    sp.initCount = 1;
    sp.maxCount = 1;
    b->sema = CreateSema(&sp);
    viBufReset(b);
    b->total = 0;
    return 1;
}
