/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/rand.h"

/* Chooses an enemy's next state. With no hit points left it dies (Em_endFlinchDown). Else, if
 * cEm00_startHitUnitAim returns nonzero, nothing more is done. Else mode 1: the counter phase,
 * with hitFlash 5, if func_00274150 returns nonzero or unk1734 is positive. Else by enemy number:
 * phase 0xD for 0x223, 0x260, 0x264, 0x265 and 0x26A; for 0x220 to 0x222, 0xD if func_0026F1D8
 * returns nonzero, else 0xE; for any other the counter phase if slowFlinch is set, func_0026F1D8
 * returns 0, playerDist is under 6.25 and irand() & 3 is nonzero, else 0xD. */
__attribute__((section(".text.func_00274FE8")))
void func_00274FE8(cEm00 *self)
{
    if (self->hp <= 0) {
        Em_endFlinchDown(self);
        return;
    }
    if (cEm00_startHitUnitAim(self)) {
        return;
    }
    if (func_00274150(self) || self->unk1734 > 0.0f) {
        cEm00_setState(self, 1, CEM00_PHASE_COUNTER, 0);
        self->hitFlash = 5.0f;
        return;
    }
    switch (self->emNo) {
    default:
        if (self->slowFlinch != 0 && !func_0026F1D8(self) && self->playerDist < 6.25f &&
            (irand() & 3) != 0) {
            cEm00_setState(self, 1, CEM00_PHASE_COUNTER, 0);
            self->hitFlash = 5.0f;
        } else {
            cEm00_setState(self, 1, 0xD, 0);
        }
        return;
    case 0x223:
    case 0x260:
    case 0x264:
    case 0x265:
    case 0x26A:
        cEm00_setState(self, 1, 0xD, 0);
        return;
    case 0x220:
    case 0x221:
    case 0x222:
        if (func_0026F1D8(self)) {
            cEm00_setState(self, 1, 0xD, 0);
        } else {
            cEm00_setState(self, 1, 0xE, 0);
        }
        return;
    }
}
