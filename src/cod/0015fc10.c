/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/eeRegs.h"
#include "godhand/gameWork.h"
#include "godhand/roomStart.h"
#include "godhand/vblank.h"

extern void classCFILTER_TAG_initialize(void *);
extern void classCFILTER_TAG_Filter_main(void *);

/* sn-2.95.3-136 matched TU. The busy-wait do/while is a CALL-loop
   (jal sceGsSyncPath in the body) -> one errata pad nop
   (needs --call-loop-pad).
   `base = &D_00747A2C` materialises the symbol address in a register
   (lui/addiu) instead of folding %lo into the load, matching retail. */









__attribute__((section(".text.func_0015FC10")))
void func_0015FC10(void) {
    GameSys *base;

    D_00566E30 = 1;
    do {
        D_00566E30 = sceGsSyncPath(1, 0);
    } while (D_00566E30 != 0);

    base = &D_00747A2C;
    D_00752D08 = T1_COUNT;

    if ((GAMESYS_WORK(base)->unk590 & 0x04000000) == 0) {
        classCFILTER_TAG_initialize(&D_00586C00);
        classCFILTER_TAG_Filter_main(&D_00586C00);
    }

    D_00752D08 = D_00752D08 - T1_COUNT;
}
