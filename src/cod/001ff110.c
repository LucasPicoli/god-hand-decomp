/* sn-2.95.3-136 matched TU. */
#include "godhand/cDataManager.h"

__attribute__((section(".text.func_001FF110")))
void func_001FF110(cDataSlot *slot) {
    switch (slot->state) {
    case 1:
        UpdateStateReady_1FF238(slot);
        break;
    case 5:
        slot->state = 6;
        break;
    case 6:
        slot->state = 7;
        break;
    case 7:
        cDataManager_retireSlot(slot);
        break;
    case 0:
    case 2:
    case 4:
    case 8:
        break;
    }
}
