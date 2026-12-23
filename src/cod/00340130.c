/* cygnus-2.96: DTR_ExecServer, waits out pending SIF DMA on the stream slots: if any active slot
 * still has a transfer in flight, try again later; otherwise finish every used slot. */
#include "godhand/criDtr.h"

extern int SifDmaStat(int id);
extern void func_0033FDC0(DtrObj *slot);
extern void func_00332778(void);

__attribute__((section(".text.DTR_ExecServer")))
void DTR_ExecServer(void)
{
    DtrObj *slot;
    int i;

    slot = D_003EBC20;
    for (i = 0; i < DTR_MAX_OBJ; i++, slot++) {
        if (slot->stat == 1 && slot->trnflg == slot->stat) {
            if (SifDmaStat(slot->dmaId) >= 0)
                return;
        }
    }
    slot = D_003EBC20;
    for (i = 0; i < DTR_MAX_OBJ; i++, slot++) {
        if (slot->used == 1)
            func_0033FDC0(slot);
    }
    func_00332778();
}
