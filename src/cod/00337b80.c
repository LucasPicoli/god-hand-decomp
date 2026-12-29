/* cygnus-2.96: stream/SFD/sound singletons. */
#include "godhand/ps2rna.h"

__attribute__((section(".text.PS2RNA_SetSpu2CoreNo")))
void PS2RNA_SetSpu2CoreNo(RnaObj *rna, unsigned int core)
{
    if (D_003E0710 == 1 && D_003E0708 <= 0) {
        return;
    }
    if (core < 2 && rna->spu2Core != core) {
        rna->spu2CorePrev = rna->spu2Core;
        rna->spu2Core = core;
    }
}
