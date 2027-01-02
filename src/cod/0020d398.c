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
#define STATE_MASK              0xFFFF00000000L     /* mode (0x2F4) and phase (0x2F5) */
#define STATE_STRIKE_BACK       0x700000000000L     /* mode 0, PHASE_STRIKE_BACK */

/* Whether the enemy strikes back at the hit it just took. No while unk1740 is above 0, the player's
 * field 0x5FC is set, func_0026F1D8 is nonzero, there is no counter vital, seqFlags has 0x4, 0x8 or
 * 0x20, or EMFLAG_RUSH is set. Unless CEM00_FLAG2_COUNTER_ALL is set, also no while enemy 0x256 or
 * 0x27E strikes back already, when the turn is above COUNTER_TURN_MAX, and with
 * CEM00_SEQ_NO_COUNTER. The kind of the hit has to fit unk17BA, and the heat gauge's mode has to be
 * 0 unless CEM00_FLAG2_ALWAYS_COUNTER is set. Then, by unk17BA:
 * - 1 and 2, from game level 2 on: one time in 4 the strike back. For kind 0x2D first one time in 5
 *   the counter phase, when counterReady is 1 to 3; else another one in 4 (1), or always (2), the
 *   strike back.
 * - 3: one time in 4 the strike back, and always for kind 0x2D or with one of the two flags, but
 *   for each of these first a small chance of CEM00_PHASE_HIT_COUNTER with hp left alone.
 * - others, from game level 2 on: with counterReady 2 and up, one time in 5 the counter phase.
 * The counter phase is CEM00_PHASE_TWIN_COUNTER for enemies 0x220 to 0x222. It and the strike back
 * restore hp from the counter vital. Returns 1 on a counter, else 0. */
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
            /* (long *): mode and phase are tested as one doubleword (ld 0x20D418) */
            if ((*(long *)&self->unk2F0 & STATE_MASK) == STATE_STRIKE_BACK) {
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
