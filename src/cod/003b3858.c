/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/eeKernel.h"

/* ee-2.9-991111 matched TU. */

__attribute__((section(".text._sceFsIobSemaMK")))
void _sceFsIobSemaMK(void)
{
    struct SemaParam sp;

    if (D_003FAEE8 == -1) {
        sp.option = (unsigned int)&D_00460080;
        sp.initCount = 1;
        sp.maxCount = 1;
        D_003FAEE8 = CreateSema(&sp);
        sp.option = (unsigned int)&D_00460090;
        D_003FAEEC = CreateSema(&sp);
    }
}
