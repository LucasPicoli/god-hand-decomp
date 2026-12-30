/* sn-2.95.3-136 matched TU. */
#include "godhand/eeRegs.h"
#include "godhand/globals.h"
#include "godhand/sync.h"
#include "godhand/vu0.h"

/* Reset VIF0 and VU0, then send VIF0 the two quadwords at D_003C3CA0. */
__attribute__((section(".text.func_0030ABD8")))
void func_0030ABD8(void)
{
    VIF0_MARK = 0;
    VIF0_ERR = 0;
    VIF0_FBRST = 1;
    VU0_RESET();
    GH_SYNC_P();
    VIF0_FIFO = D_003C3CA0[0];
    VIF0_FIFO = D_003C3CA0[1];
}
