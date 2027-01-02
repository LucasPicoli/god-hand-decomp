/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cCoreSave.h"
#include "godhand/player.h"
#include "godhand/rand.h"

/* The names are guesses from what this function does with the values. */
#define COUNTER_TURN_MAX        1.5707964f  /* pi / 2 */
#define COUNTER_FLASH           2.0f
#define PHASE_STRIKE_BACK       0x70        /* func_0023E6B0 */

/* Whether the enemy strikes back at the hit it just took: 1 on a counter, else 0. Once the checks
 * that rule it out have passed, unk17BA picks the odds; all but 3 need game level 2. A counter is
 * the strike back or the counter phase (CEM00_PHASE_TWIN_COUNTER for enemies 0x220 to 0x222, else
 * CEM00_PHASE_HIT_COUNTER), and restores hp from the counter vital, except for 3's counter
 * phase. */
__attribute__((section(".text.func_0020D398")))
int func_0020D398(cEm00 *self)
{
    int go = 0;
    int stepArg = 0;
    cGameObj *player = Getplayer();

    if (self->unk1740 > 0.0f) {
        return 0;
    }
    /* (char *): as cEm00Fn.h declares it */
    if (Obj0000_Get_Field_5FC_NE_Zero_12C748((char *)player) != 0) {
        return 0;
    }
    if (!(self->emFlags2 & CEM00_FLAG2_COUNTER_ALL)) {
        if (self->emNo == 0x256 || self->emNo == 0x27E) {
            if (self->mode == 0 && self->phase == PHASE_STRIKE_BACK) {
                return 0;
            }
        }
        if (self->unk760 > COUNTER_TURN_MAX) {
            return 0;
        }
        if (self->seqFlags & CEM00_SEQ_NO_COUNTER) {
            return 0;
        }
    }
    if (func_0026F1D8(self) != 0) {
        return 0;
    }
    if (self->counterVital <= 0) {
        return 0;
    }
    if (self->seqFlags & 0x8) {
        return 0;
    }
    if (self->seqFlags & 0x20) {
        return 0;
    }
    if (self->seqFlags & 0x4) {
        return 0;
    }
    if (self->emFlags & EMFLAG_RUSH) {
        return 0;
    }
    switch (cDamageTake_getKind(self->take)) {
    case 0x09:
    case 0x0A:
    case 0x1A:
        if (self->unk17BA < 2) {
            return 0;
        }
        break;
    case 0x02:
    case 0x05:
    case 0x06:
    case 0x07:
        stepArg = 1;
        if (self->unk17BA != 3) {
            return 0;
        }
        break;
    case 0x01:
    case 0x03:
    case 0x04:
    case 0x08:
    case 0x0E:
    case 0x11:
    case 0x12:
    case 0x19:
    case 0x2D:
        break;
    case 0x55:  /* retail's table D_004322C0 goes up to it (0x20D4D0); without it 1 word differs */
    default:
        return 0;
    }
    if (!(self->emFlags2 & CEM00_FLAG2_ALWAYS_COUNTER) && D_005CB000.mode != 0) {
        return 0;
    }
    switch (self->unk17BA) {
    case 0:
    default:
        if (cCoreSave_getGameLevel(&D_00569B70) < 2) {
            return 0;
        }
        if (self->counterReady >= 2) {
            /* kind 0x2D rolls twice (0x20D5A8, 0x20D5D0) */
            if ((cDamageTake_getKind(self->take) == 0x2D && fRand0_1() < 0.2f) ||
                fRand0_1() < 0.2f) {
                /* written out here and twice below, each arm with its return, as retail has it
                 * (0x20D5FC, 0x20D704, 0x20D828); through one helper, 394 instructions for 415 */
                switch (self->emNo) {
                default:
                    Em_restoreCounterVital(self);
                    self->hitSeSlot = -1;
                    self->hitSeKey = 0;
                    cEm00_setState(self, 0, CEM00_PHASE_HIT_COUNTER, 0);
                    return 1;
                case EM_NO_TWIN_A:
                case EM_NO_TWIN_B:
                case EM_NO_TWIN_C:
                    Em_restoreCounterVital(self);
                    self->hitSeSlot = -1;
                    self->hitSeKey = 0;
                    cEm00_setState(self, 0, CEM00_PHASE_TWIN_COUNTER, 1);
                    return 1;
                }
            }
        }
        break;
    case 1:
        if (cCoreSave_getGameLevel(&D_00569B70) < 2) {
            return 0;
        }
        if ((irand() & 3) == 0) {
            go = 1;
        } else {
            go = 0;
        }
        if (cDamageTake_getKind(self->take) == 0x2D) {
            if (fRand0_1() < 0.2f) {
                switch (self->counterReady) {
                case 0:
                default:
                    break;
                case 1:
                case 2:
                case 3:
                    switch (self->emNo) {
                    default:
                        Em_restoreCounterVital(self);
                        self->hitSeSlot = -1;
                        self->hitSeKey = 0;
                        cEm00_setState(self, 0, CEM00_PHASE_HIT_COUNTER, 0);
                        return 1;
                    case EM_NO_TWIN_A:
                    case EM_NO_TWIN_B:
                    case EM_NO_TWIN_C:
                        Em_restoreCounterVital(self);
                        self->hitSeSlot = -1;
                        self->hitSeKey = 0;
                        cEm00_setState(self, 0, CEM00_PHASE_TWIN_COUNTER, 1);
                        return 1;
                    }
                }
            }
            if ((irand() & 3) == 0) {
                go = 1;
            }
        }
        break;
    case 2:
        if (cCoreSave_getGameLevel(&D_00569B70) < 2) {
            return 0;
        }
        if ((irand() & 3) == 0) {
            go = 1;
        } else {
            go = 0;
        }
        if (cDamageTake_getKind(self->take) == 0x2D) {
            if (fRand0_1() < 0.2f) {
                switch (self->counterReady) {
                case 0:
                default:
                    break;
                case 1:
                case 2:
                case 3:
                    switch (self->emNo) {
                    default:
                        Em_restoreCounterVital(self);
                        self->hitSeSlot = -1;
                        self->hitSeKey = 0;
                        cEm00_setState(self, 0, CEM00_PHASE_HIT_COUNTER, 0);
                        return 1;
                    case EM_NO_TWIN_A:
                    case EM_NO_TWIN_B:
                    case EM_NO_TWIN_C:
                        Em_restoreCounterVital(self);
                        self->hitSeSlot = -1;
                        self->hitSeKey = 0;
                        cEm00_setState(self, 0, CEM00_PHASE_TWIN_COUNTER, 1);
                        return 1;
                    }
                }
            }
            go = 1;
        }
        break;
    case 3:
        if (self->emFlags2 & CEM00_FLAG2_ALWAYS_COUNTER) {
            go = 1;
            if (fRand0_1() < 0.15f) {
                cEm00_setState(self, 0, CEM00_PHASE_HIT_COUNTER, 0);
                return 1;
            }
        }
        if ((irand() & 3) == 0) {
            go = 1;
        }
        if (cDamageTake_getKind(self->take) == 0x2D) {
            go = 1;
            if (fRand0_1() < 0.25f) {
                cEm00_setState(self, 0, CEM00_PHASE_HIT_COUNTER, 0);
                return 1;
            }
        }
        if (self->emFlags2 & CEM00_FLAG2_COUNTER_ALL) {
            if (fRand0_1() < 0.1f) {
                cEm00_setState(self, 0, CEM00_PHASE_HIT_COUNTER, 0);
                return 1;
            }
            go = 1;
        }
        break;
    }
    if (!go) {
        return 0;
    }
    Em_restoreCounterVital(self);
    self->hitFlash = COUNTER_FLASH;
    self->hitSeSlot = -1;
    self->hitSeKey = 0;
    cEm00_setState(self, 0, PHASE_STRIKE_BACK, stepArg);
    return 1;
}
