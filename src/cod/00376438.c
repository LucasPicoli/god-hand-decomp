/* sn-2.95.3-136 matched TU. */
#include "godhand/SndSlot.h"

/* Steps the slot's script one update. It counts down the current wait; once that has run out it
 * runs commands until one has a wait or the script sets SND_SLOT_CHECK. A handler that returns 0
 * moves pc on to the next command before the command at pc is loaded; any other result loads the
 * command at pc again. Retail counts down in two places (0x376490, 0x3764B0), so it is written
 * twice. */
__attribute__((section(".text.ssqCtlPodMain")))
void ssqCtlPodMain(SndSlot *slot)
{
    int ret;

    while (1) {
        if (slot->wait == 0) {
            ret = D_003F2188[slot->sub](slot, &slot->trk[slot->kind]);
            if (slot->state & SND_SLOT_CHECK) {
                break;
            }
            if (ret == 0) {
                slot->pc++;
            }
            slot->wait = slot->pc->wait;
            slot->kind = slot->pc->kind;
            slot->sub = slot->pc->sub;
            if (slot->wait != 0) {
                slot->wait--;
                return;
            }
        } else {
            slot->wait--;
            return;
        }
    }
}
