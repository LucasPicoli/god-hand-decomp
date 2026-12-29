/* ee-2.9-991111 matched TU. */

#include "godhand/sync.h"
#include "godhand/eeKernel.h"
#include "godhand/eetypes.h"
#include "godhand/eeRegs.h"


__attribute__((section(".text.VSync")))
void VSync(void)
{
    int stat;

    stat = DIntr();
    INTC_STAT = 4;
    GH_SYNC();
    if (stat) {
        EIntr();
    }
    while ((INTC_STAT & 4) == 0) {
        ;
    }
    stat = DIntr();
    INTC_STAT = 4;
    GH_SYNC();
    if (stat) {
        EIntr();
    }
}
