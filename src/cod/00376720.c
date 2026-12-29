/* sn-2.95.3-136 matched TU. */
#include "godhand/SndSlot.h"

/* Counts down each waiting cue of the slot, and plays the ones whose delay is 0. */
__attribute__((section(".text.ssqCtlTrkControl")))
void ssqCtlTrkControl(SndSlot *slot)
{
    int i;
    SndCueSlot *cue;

    for (i = 0; i < SNDCUE_NUM; i++) {
        cue = &slot->trk[i];
        if (cue->flags == 0 || (cue->flags & SNDCUE_F_FIRED))
            continue;
        if (cue->delay == 0) {
            cue->flags |= SNDCUE_F_FIRED;
            func_00376B80(slot, cue);
        } else {
            cue->delay--;
        }
    }
}
