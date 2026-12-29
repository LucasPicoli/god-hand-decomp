/* sn-2.95.3-136 matched TU. */

#include "godhand/cSnd.h"
#include "godhand/gameWork.h"

/* Load the sound-effect bank of the enemy group that enemy id belongs to into a free slot.
 * Returns the slot, or -1 when nothing was loaded: a cutscene is running, id is outside
 * EMSE_BASE to EMSE_END - 1, the group already has a slot, no slot is free, or the load failed. */
__attribute__((section(".text.func_002CB278")))
int func_002CB278(cSnd *self, int id)
{
    int slot;
    int owner;

    if (D_007474A0.flags5E4 & SYSFLAG_EVENT_RUNNING)
        return -1;
    if (id < EMSE_BASE || id >= EMSE_END)
        return -1;
    /* Retail compares the result without keeping it (0x2CB2CC) and loads a new -1 for the
     * later uses (0x2CB2C8), which fits slot being set again below. That it goes into slot is
     * our guess. */
    slot = cSnd_EmSeFind(self, id);
    if (slot == -1) {
        slot = cSnd_FindFreeSe(self);
        if (slot != -1) {
            /* called before cSnd_GetSeData, with its result kept (0x2CB2E8, 0x2CB2F0) */
            owner = cSnd_getEmSeGroupOwner(self, id);
            return cSeData_LoadNumbered(cSnd_GetSeData(self, slot), slot, owner) ? slot : -1;
        }
    }
    return -1;
}
