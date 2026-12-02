/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cCoreSave.h"
#include "godhand/player.h"

extern int Obj0000_Get_Field_5FC_NE_Zero_12C748(char *a0);
extern int func_0026F1D8(void *a0);
extern int irand(void);

#define EMFLAG2_ALWAYS_COUNTER  0x4000000
#define EMMOVE_NO_COUNTER       0x100
#define COUNTER_TURN_MAX        2.3561945f
#define EM_NO_TWIN_A            0x220
#define EM_NO_TWIN_B            0x221
#define EM_NO_TWIN_C            0x222
#define PHASE_COUNTER           0x0A
#define PHASE_TWIN_COUNTER      0x12

static __inline__ int cDamageTake_getKind(cDamageTake *t)
{
    return t->kind;
}

static __inline__ int Em_rollCounter(cEm00 *self, int kind)
{
    int ok;

    switch (kind) {
    default:
        switch ((int)self->counterReady) {
        case 0:
        default:
            ok = 0;
            break;
        case 1:
            if (cCoreSave_getGameLevel(&D_00569B70) >= 2) {
                if ((irand() & 0x1F) == 3) {
                    ok = 1;
                } else {
                    ok = 0;
                }
            } else {
                ok = 0;
            }
            break;
        case 2:
        case 3:
            if (cCoreSave_getGameLevel(&D_00569B70) >= 2) {
                if ((irand() & 0xF) == 3) {
                    ok = 1;
                } else {
                    ok = 0;
                }
            } else {
                if ((irand() & 0x1F) == 3) {
                    ok = 1;
                } else {
                    ok = 0;
                }
            }
            break;
        }
        break;
    case 0x0C:
    case 0x0D:
    case 0x0F:
        switch ((int)self->counterReady) {
        case 0:
        default:
            ok = 0;
            break;
        case 1:
            if (cCoreSave_getGameLevel(&D_00569B70) >= 2) {
                if ((irand() & 0x1F) == 3) {
                    ok = 1;
                } else {
                    ok = 0;
                }
            } else {
                ok = 0;
            }
            break;
        case 2:
            if (cCoreSave_getGameLevel(&D_00569B70) >= 2) {
                if ((irand() & 0xF) == 3) {
                    ok = 1;
                } else {
                    ok = 0;
                }
            } else {
                if ((irand() & 0x1F) == 3) {
                    ok = 1;
                } else {
                    ok = 0;
                }
            }
            break;
        case 3:
            if (cCoreSave_getGameLevel(&D_00569B70) >= 2) {
                if ((unsigned int)irand() % 3 == 2) {
                    ok = 1;
                } else {
                    ok = 0;
                }
            } else {
                if ((irand() & 7) == 3) {
                    ok = 1;
                } else {
                    ok = 0;
                }
            }
            break;
        }
        if (self->emFlags2 & EMFLAG2_ALWAYS_COUNTER) {
            ok = 1;
        }
        break;
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x1B:
        switch ((int)self->counterReady) {
        case 0:
        default:
            ok = 0;
            break;
        case 1:
            if (cCoreSave_getGameLevel(&D_00569B70) >= 2) {
                if ((irand() & 7) == 0) {
                    ok = 1;
                } else {
                    ok = 0;
                }
            } else {
                ok = 0;
            }
            break;
        case 2:
        case 3:
            if ((irand() & 3) == 0) {
                ok = 1;
            } else {
                ok = 0;
            }
            break;
        }
        if (self->emFlags2 & EMFLAG2_ALWAYS_COUNTER) {
            ok = 1;
        }
        break;
    case 0x1C:
    case 0x2C:
    case 0x30:
    case 0x36:
    case 0x52:
    case 0x55:
        /* unreachable from the only caller's kind list; retail's table D_00432010 lists them */
        ok = 0;
        break;
    }
    return ok;
}

static __inline__ void Em_restoreCounterVital(cEm00 *self)
{
    int cv = self->counterVital;
    if (cv >= self->hpMax) {
        self->hp = self->hpMax;
    } else {
        self->hp = cv;
    }
}

/* Check whether the enemy counters the current hit: returns 0 if blocked by
 * state, flags, the turn angle (unk760 above COUNTER_TURN_MAX) or a random
 * roll, otherwise restores counter HP, switches to the counter phase and
 * returns 1. Enemies 0x220 to 0x222 instead roll 1 in 8 and take phase 0x12
 * with stepArg 1. */
__attribute__((section(".text.func_0020CD00")))
int func_0020CD00(cEm00 *self)
{
    cGameObj *player = Getplayer();
    unsigned short move;

    if (!(self->emFlags2 & EMFLAG2_ALWAYS_COUNTER)) {
        if (D_005CB000.mode != 0) {
            return 0;
        }
        if (Obj0000_Get_Field_5FC_NE_Zero_12C748((char *)player) != 0) {
            return 0;
        }
    }
    if (func_0026F1D8(self) != 0) {
        return 0;
    }
    move = self->seqFlags;
    if (move & EMMOVE_NO_COUNTER) {
        return 0;
    }
    if (self->counterVital <= 0) {
        return 0;
    }
    if (self->unk760 > COUNTER_TURN_MAX) {
        return 0;
    }
    if (self->speedRate < 1.0f) {
        return 0;
    }
    if (self->unk1740 > 0.0f) {
        return 0;
    }
    if (move & 0x8) {
        return 0;
    }
    if (move & 0x20) {
        return 0;
    }
    if (move & 0x4) {
        return 0;
    }
    switch (cDamageTake_getKind((cDamageTake *)self->unk698)) {
    case 0x01: case 0x02: case 0x03: case 0x04:
    case 0x07: case 0x08: case 0x09:
    case 0x0C: case 0x0D: case 0x0E: case 0x0F:
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16:
    case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B:
    case 0x2B: case 0x2D:
        switch (self->emNo) {
        default:
            if (!Em_rollCounter(self, cDamageTake_getKind((cDamageTake *)self->unk698))) {
                return 0;
            }
            Em_restoreCounterVital(self);
            self->hitSeSlot = -1;
            self->hitSeKey = 0;
            self->mode = 0;
            self->phase = PHASE_COUNTER;
            self->step = 0;
            self->stepArg = 0;
            return 1;
        case EM_NO_TWIN_A:
        case EM_NO_TWIN_B:
        case EM_NO_TWIN_C:
            if ((irand() & 7) != 3) {
                return 0;
            }
            Em_restoreCounterVital(self);
            self->hitSeSlot = -1;
            self->hitSeKey = 0;
            self->mode = 0;
            self->phase = PHASE_TWIN_COUNTER;
            self->step = 0;
            self->stepArg = 1;
            return 1;
        }
    case 0x55:
    default:
        return 0;
    }
}
