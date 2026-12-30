/* cygnus-2.96: ac3cnv_alloc_hndl, return the first free slot of D_003FC7B8, or 0. The table has one slot;
 * retail still loops over it. */
#include "godhand/ac3Hdr.h"

extern Ac3CnvWork D_003FC7B8[];

__attribute__((section(".text.ac3cnv_alloc_hndl")))
Ac3CnvWork *ac3cnv_alloc_hndl(void)
{
    Ac3CnvWork *p;
    int i;

    for (i = 0; i < 1; i++) {
        p = &D_003FC7B8[i];
        if (p->used == 0)
            break;
    }
    return i != 1 ? p : 0;
}
