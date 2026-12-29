/* sn-2.95.3-136 matched TU. */
/* func_001034E0: picks the player's next state from the pad.
 * Unless flags5D8 bit 0x2000000 is set, the first that applies: 0x621, 0x622 or 0x623 counting
 * down gives phase 5 (step argument 0..2); 0x61E (second stick flicked) sets hitFlash 5 and
 * gives phase 4 (argument 0..3 by the stick's angle); padBtn & 4 gives phase 3; 0x61F gives
 * phase 1 or 2 if the angle at 0x608 is under 70 or over 120 degrees. Otherwise phase 0; the
 * mode is 0 in every case. Returns 0 when already in the chosen phase 0..3, else 1. */

#include "godhand/gameWork.h"
#include "godhand/player.h"

/* The new phase is stored by cGameObj_setPhase: with cGameObj_setState, 154 instructions for
 * retail's 159; with the four stores written out, 103 words differ (of 159). */

__attribute__((section(".text.func_001034E0")))
int func_001034E0(cGameObj *self)
{
    pl00 *pl = (pl00 *)Getplayer();

    if (!(GAMEWORK_AT(flags5D8) & 0x2000000)) {
        if (pl->unk621 != 0) {
            cGameObj_setPhase(self, 0, 5, 0);
            return 1;
        }
        if (pl->unk622 != 0) {
            cGameObj_setPhase(self, 0, 5, 1);
            return 1;
        }
        if (pl->unk623 != 0) {
            cGameObj_setPhase(self, 0, 5, 2);
            return 1;
        }
        if (pl->unk61E != 0) {
            if (pl->unk614 < 0.7853982f) {
                self->hitFlash = 5.0f;
                cGameObj_setPhase(self, 0, 4, 0);
                return 1;
            } else if (2.3561945f < pl->unk614) {
                self->hitFlash = 5.0f;
                cGameObj_setPhase(self, 0, 4, 1);
                return 1;
            } else if (0.0f < pl->unk610) {
                self->hitFlash = 5.0f;
                cGameObj_setPhase(self, 0, 4, 2);
                return 1;
            } else {
                self->hitFlash = 5.0f;
                cGameObj_setPhase(self, 0, 4, 3);
                return 1;
            }
        }
        if (D_007474A0.padBtn & 4) {
            if (self->mode == 0 && self->phase == 3)
                return 0;
            cGameObj_setPhase(self, 0, 3, 0);
            return 1;
        }
        if (pl->unk61F != 0) {
            if (pl->unk608 < 1.2217305f) {
                if (self->mode == 0 && self->phase == 1)
                    return 0;
                cGameObj_setPhase(self, 0, 1, 0);
                return 1;
            }
            if (2.0943952f < pl->unk608) {
                if (self->mode == 0 && self->phase == 2)
                    return 0;
                cGameObj_setPhase(self, 0, 2, 0);
                return 1;
            }
        }
    }
    if (self->mode == 0 && self->phase == 0)
        return 0;
    cGameObj_setPhase(self, 0, 0, 0);
    return 1;
}
