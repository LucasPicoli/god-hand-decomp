/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cOmBase.h"
#include "godhand/cCamera.h"
#include "godhand/player.h"
#include "godhand/cCoreSave.h"
#include "godhand/cHeatSys.h"
#include "godhand/cSnd.h"
#include "godhand/angle.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/effectPos.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"

/* cEm00 starts with the fields of a cObj, a cOmBase and a cGameObj, so the casts to those types
 * below only name the leading part of the record. func_0026A338, func_00272688 and
 * Obj0000_Get_Field_5FC_NE_Zero_12C748 take char *, as they are defined. */

/* Child part idx of the enemy, or 0. The helper is our guess: the frame cOmBase_childAt fills is
 * gone when the spark after it is made, whose mtx takes the same stack place (0x20B290, 0x20B2C4).
 */
static __inline__ cParts *cEm00_part(cEm00 *self, int idx)
{
    int frame[3];

    return cOmBase_childAt((cOmBase *)self, frame, idx);
}

/* The enemy's Y angle, for the guard spark. The getter and its name are our guess: with self->rot.y
 * read directly the function is 2643 for 2644 instructions. */
static __inline__ float cEm00_rotY(cEm00 *self)
{
    return self->rot.y;
}

/* The guard break: a sound, effect 0x4C 0.2 in front of child part 4, and 100 game level points.
 * The helper and its name are our guess: written out at its call, the function is 2645 for 2644
 * instructions. func_0020A178 does the same for attack kinds 3, 4, 0x2D, 0x32 and 0x34, written
 * out: with this helper there too it is 2645 as well. */
static __inline__ void cEm00_guardBreak(cEm00 *self)
{
    int frame[3];
    cParts *part;

    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 1, (struct cObj *)self, 0, 0, 0, 0);
    self->unk1740 = 60.0f;
    part = cOmBase_childAt((cOmBase *)self, frame, 4);
    if (part) {
        float mtx[16] __attribute__((aligned(16)));
        cVec spot;

        cVec_zero(&spot);
        MtxInitRotY(mtx, cEm00_rotY(self));
        spot.x = 0.0f;
        spot.y = 0.0f;
        spot.z = 0.2f;
        cVec_applyMatrix(&spot, mtx);
        VU0_VADD_XYZ_IP(&spot, 0, part->pos);
        SetEffectPos(0, 0x4C, 0, &spot, 1.0f, -1);
    }
    cCoreSave_addGameLevelPoint(&D_00569B70, 100);
}

/* Takes the hit the enemy was just given (the hit record at 0x698): heat for the player, damage,
 * the counter attack or guard, and the next mode and phase. 0 when the hit is ignored, blocked or
 * answered with a counter attack, else 1; the enemies with their own function return its result. */
__attribute__((section(".text.func_0020A178")))
int func_0020A178(cEm00 *self)
{
    cGameObj *pl;
    cGameObj *atk;
    int power;
    int big;
    long flags;
    float heat;
    int flag;       /* the counter bonus and both launch tests: s2 for all (0x20A798, 0x20BEF0) */
    int counter;

    pl = Getplayer();
    if (self->unk770 > 0.0f && self->hp > 0) {
        self->unk1718 -= self->speedRate;
        if (self->unk1718 <= 0.0f) {
            self->unk1718 = 15.0f;
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x2A, (struct cObj *)self, 0, 0, 0, 0);
        }
        self->unk770 -= self->speedRate;
        if (self->unk770 <= 0.0f) {
            self->emFlags2 |= CEM00_FLAG2_DEATH_EFFECT;
            self->hitFlash = 30.0f;
            self->hp = 0;
            cEm00_setState(self, 2, 2, 0);
            return 1;
        }
    }
    /* Cast: globals.h declares D_00586A80 as char *; it is an object with hit points. */
    if (self->emNo == 0x21F && (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) && self->hp > 0 &&
        D_00586A80 != 0 && ((cGameObj *)D_00586A80)->hp <= 0) {
        self->hitFlash = 30.0f;
        self->hp = 0;
        cEm00_setState(self, 2, 2, 0);
        return 1;
    }
    if (self->take == 0) {
        return 0;
    }
    /* long: retail loads hitFlags lwu (0x20A2E8). */
    flags = self->take->hitFlags;
    if ((flags & 1) == 0) {
        return 0;
    }
    if (self->hitFlash > 0.0f) {
        return 0;
    }
    if (!(self->seqFlags & CEM00_SEQ_COUNTER_FRAME) && cDamageTake_getKind(self->take) == 0x2B) {
        return 0;
    }
    if (self->unk17CA) {
        self->seqFlags &= ~0x100;
    }
    if ((self->emFlags & 0x40000) || self->unk1740 > 0.0f || self->unk1734 > 0.0f) {
        self->seqFlags |= 0x100;
        self->emFlags2 |= 0x8000;
    }
    self->unk17CA = 10;
    atk = self->take->attacker;
    switch (cDamageTake_getKind(self->take)) {
    case 0x2E:
        if (self->hp <= 0) {
            return 0;
        }
        /* fall through */
    case 0x2F:
        if (self->emFlags & EMFLAG_ARMOR) {
            return 0;
        }
        break;
    }

    switch (cDamageTake_getKind(self->take)) {
    case 7: case 0xE:
        heat = 0.8f;
        break;
    case 0x2C:
        heat = 0.6f;
        break;
    case 0x2B:
        heat = 0.4f;
        break;
    case 2: case 5: case 6:
        heat = 1.5f;
        break;
    case 8: case 0xA: case 0xB: case 0x10: case 0x11: case 0x12: case 0x13:
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B:
        heat = 2.0f;
        break;
    case 1: case 3: case 4: case 9: case 0xC: case 0xD: case 0xF: case 0x14:
    case 0x1C: case 0x1D: case 0x27:
        heat = 3.0f;
        break;
    case 0x55:
    default:
        heat = 0.0f;
        break;
    }
    if (self->hp <= 0) {
        heat = 0.0f;
    }
    if (heat > 0.0f) {
        cHeatSys_AddHeatGage(&D_005CB000, 0, heat);
        if (self->seqFlags & 0x100) {
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                cHeatSys_AddHeatGage(&D_005CB000, 0, 1.0f);
            } else {
                cHeatSys_AddHeatGage(&D_005CB000, 0, 4.0f);
            }
        }
    }
    self->counterVital = self->hp;
    power = self->take->power;
    if (cDamageTake_getKind(self->take) == 0x54) {
        self->hp = 0;
    }
    if (self->seqFlags & 0x100) {
        switch (cDamageTake_getKind(self->take)) {
        case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20: case 0x21: case 0x22:
        case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x29: case 0x2A:
        case 0x2E: case 0x2F: case 0x30: case 0x31: case 0x52: case 0x55:
            break;
        default:
            power *= 2;
            break;
        }
        self->emFlags &= ~EMFLAG_RUSH;
    }
    big = 0;
    switch (cDamageTake_getKind(self->take)) {
    case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20: case 0x21: case 0x22:
    case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x29: case 0x2A:
    case 0x2E: case 0x2F: case 0x30: case 0x31: case 0x52: case 0x55:
        big = 1;
        break;
    }
    CEM00_VCALL(self, hit, power, atk, 0, big);
    self->unk17A4 += power;
    self->unk17A8 += power;
    self->unk17B4 = power;
    if (self->emNo == 0x218 && D_00747A50 == 1 && self->hp <= 0) {
        self->hp = 1;
    }
    if (cDamageTake_getKind(self->take) == 0x2C || cDamageTake_getKind(self->take) == 0x24) {
        if (self->hp <= 0) {
            self->hp = 1;
        }
        self->unk5B4 = 0;
        self->unk17CC = 0;
        self->unk17A8 = 0;
    }
    self->unk1940 = -0.05f;
    switch (self->emNo) {
    case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
    case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
    case 0x260: case 0x278: case 0x279:
        self->hitSeSlot = 1;
        self->hitSeKey = 0x2A;
        break;
    }
    self->hitFlash = 3.0f;
    switch (cDamageTake_getKind(self->take)) {
    case 0xD: case 0xF: case 0x1A: case 0x1B:
        self->hitFlash = 10.0f;
        break;
    case 0x1C: case 0x1D: case 0x27: case 0x2E: case 0x2F: case 0x30: case 0x52: case 0x55:
        self->hitFlash = 15.0f;
        break;
    }
    func_0026EE40(self, 0, 0);

    if (self->counterVital > 0) {
        switch (self->emNo) {
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            break;
        default:
            flag = 0;
            switch (self->unk17BD) {
            case 0: /* retail's compare tree has this case (slti 2, 0x20A79C) */
                break;
            case 1:
                if (cCoreSave_getGameLevel(&D_00569B70) >= 3) {
                    flag = 1;
                }
                break;
            case 2:
                if (cCoreSave_getGameLevel(&D_00569B70) >= 2) {
                    flag = 1;
                }
                break;
            }
            if (flag) {
                if (self->unk16EC <= 0) {
                    self->unk16E8 += 5;
                    if (power >= 10) {
                        self->unk16E8 += 15;
                    }
                }
                func_0026ECD0(self, 0);
            }
            break;
        }
    }

    switch (self->emNo) {
    case 0x275: case 0x276:
        return func_0020DCF0(self);
    case 0x223:
        return func_0020E480(self);
    case 0x26A:
        return func_0020EF08(self);
    }

    if (cDamageTake_getKind(self->take) == 0x1E) {
        if ((self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) && self->hp <= 0) {
            cEm00_setState(self, 2, 2, 0);
            return 1;
        }
        cEm00_setState(self, 1, 5, 0);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x1F) {
        cEm00_setState(self, 1, 0xB, 0);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x21 || cDamageTake_getKind(self->take) == 0x54) {
        if (self->mode == 1 && self->phase == 0x16 && self->step < 4) {
            if (self->hp > 0) {
                cEm00_setState(self, 1, 0x16, 0);
            } else {
                cEm00_setState(self, 2, 4, 0);
            }
            return 1;
        }
        if (cDamageTake_getKind(self->take) == 0x54) {
            self->hp = 0;
            cEm00_setState(self, 1, 0x13, 1);
            return 1;
        }
        cEm00_setState(self, 1, 0x13, 0);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x20) {
        if (self->mode == 1 && self->phase == 0x16 && self->step < 4) {
            if (self->hp > 0) {
                cEm00_setState(self, 1, 0x16, 0);
            } else {
                cEm00_setState(self, 2, 4, 0);
            }
            return 1;
        }
        cEm00_setState(self, 1, 0xB, 1);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x22) {
        switch (self->emNo) {
        case 0x215: case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E:
        case 0x225: case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248:
        case 0x249: case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
            cGameObj_setHpClamped((struct cGameObj *)self, self->counterVital);
            self->hitSeKey = 0x7C;
            self->hitFlash = 5.0f;
            self->seqFlags &= ~0x100;
            self->hitSeSlot = 0;
            break;
        }
        if (self->mode == 1 && self->phase == 0x16 && self->step < 4) {
            cGameObj_setHpClamped((struct cGameObj *)self, self->counterVital);
            self->hitSeSlot = -1;
            self->hitFlash = 5.0f;
            self->hitSeKey = 0;
            return 0;
        }
        cEm00_setState(self, 1, 0x15, 0);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x23) {
        switch (self->emNo) {
        default:
            if (self->mode == 1 && self->phase == 8) {
                cEm00_setState(self, 1, 8, 5);
            } else {
                cEm00_setState(self, 1, 8, 6);
            }
            return 1;
        case 0x260: case 0x264: case 0x265:
            if (irand() & 1) {
                cEm00_setState(self, 1, 0, 1);
            } else {
                cEm00_setState(self, 1, 1, 1);
            }
            return 1;
        }
    } else if (cDamageTake_getKind(self->take) == 0x25) {
        if (self->mode == 1 && self->phase == 0x16) {
            cGameObj_setHpClamped((struct cGameObj *)self, self->counterVital);
            self->hitSeSlot = -1;
            self->hitFlash = 5.0f;
            self->hitSeKey = 0;
            return 0;
        }
        self->seqFlags &= ~0x100;
        if (self->slowFlinch == 0) {
            cGameObj_setHpClamped((struct cGameObj *)self, 0);
        }
        if (self->hp > 0) {
            cEm00_setState(self, 1, 0xB, 1);
            return 1;
        }
        if (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) {
            cEm00_setState(self, 2, 2, 0);
            return 1;
        }
        if (self->slowFlinch == 0) {
            cGameObj_setHpClamped((struct cGameObj *)self, 0);
        }
        if (func_00272688((char *)self) && self->hp <= 0) {
            cGameObj_setHpClamped((struct cGameObj *)self, 0);
            cEm00_setState(self, 1, 0xC, 0);
            return 1;
        }
        cEm00_setState(self, 1, 3, 0);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x26) {
        cEm00_setState(self, 1, 0xB, 1);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x28) {
        func_0028ED28(self, 999);
        if (self->hp <= 0) {
            if (self->counterVital < 2) {
                cEm00_setState(self, 1, 3, 0);
                return 1;
            }
            self->hp = 1;
        }
        switch (self->emNo) {
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            func_0026F120(self);
            if (func_0026F1D8(self)) {
                func_00270C78(self);
                return 1;
            }
            cEm00_setState(self, 1, 8, 5);
            return 1;
        }
        cEm00_setState(self, 1, 1, 1);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x1C) {
        self->hitFlash = 15.0f;
        if ((self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) && self->hp <= 0) {
            cEm00_setState(self, 2, 2, 0);
            return 1;
        }
        if (self->emNo == 0x265) {
            self->hitFlash = 45.0f;
            cEm00_setState(self, 1, 4, 0);
            return 1;
        }
        cEm00_setState(self, 1, 8, 2);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x1D) {
        cEm00_setState(self, 1, 4, 0);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x27) {
        cEm00_setState(self, 1, 3, 0);
        return 1;
    } else if (cDamageTake_getKind(self->take) == 0x2C || cDamageTake_getKind(self->take) == 0x24) {
        self->hitFlash = 3.0f;
        self->unk17A4 = 0;
        switch (self->emNo) {
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            cEm00_setState(self, 1, 8, 5);
            return 1;
        }
        if (irand() & 1) {
            cEm00_setState(self, 1, 0, 1);
        } else {
            cEm00_setState(self, 1, 1, 1);
        }
        return 1;
    } else if (self->emFlags2 & 0x80000) {
        cEm00_setState(self, 1, 0x23, 0);
        return 1;
    }

    if (self->emFlags & 0x2000) {
        if (D_005CB010 || Obj0000_Get_Field_5FC_NE_Zero_12C748((char *)pl)) {
            cEm00_guardBreak(self);
            cEm00_setState(self, 1, 0x12, 0);
            return 1;
        }
        switch (cDamageTake_getKind(self->take)) {
        default:
            if (atk) {
                float turn = Turn_dest(&self->pos->x, self->rot.y, &atk->pos->x, 3.14159274f);

                turn = absf(turn);
                if (turn > 1.57079637f) {
                    break;
                }
            }
            if (!(self->unk760 < 1.57079637f)) {
                break;
            }
            if (self->emFlags2 & 0x2000) {
                cGameObj_setHpClamped((struct cGameObj *)self, self->counterVital);
                self->emFlags2 |= 0x4000;
                return 1;
            }
            if (self->unk173C > 0.0f) {
                if (func_0020CAC8(self, 1)) {
                    return 0;
                }
                if (cCoreSave_getGameLevel(&D_00569B70) >= 3 && fRand0_1() <= 0.5f) {
                    self->unk173C = 0.0f;
                }
                cGameObj_setHpClamped((struct cGameObj *)self, self->counterVital);
                func_00274238(self, 1);
                self->hitSeKey = 0;
                self->hitSeSlot = -1;
                self->unk17BF = irand() % 3;
                return 0;
            }
            cGameObj_setHpClamped((struct cGameObj *)self, self->counterVital);
            cEm00_setState(self, 0, 0x6F, 0);
            return 1;
        case 9: case 0x1C: case 0x30: case 0x52:
            cEm00_setState(self, 1, 8, 2);
            return 1;
        case 0x55:
            cEm00_setState(self, 1, 3, 2);
            return 1;
        case 3: case 4: case 0x2D: case 0x32: case 0x34: {
            cParts *part;

            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 1, (struct cObj *)self, 0, 0, 0, 0);
            self->unk1740 = 60.0f;
            part = cEm00_part(self, 4);
            if (part) {
                float mtx[16] __attribute__((aligned(16)));
                cVec spot;

                cVec_zero(&spot);
                MtxInitRotY(mtx, cEm00_rotY(self));
                spot.x = 0.0f;
                spot.y = 0.0f;
                spot.z = 0.2f;
                cVec_applyMatrix(&spot, mtx);
                VU0_VADD_XYZ_IP(&spot, 0, part->pos);
                SetEffectPos(0, 0x4C, 0, &spot, 1.0f, -1);
            }
            cCoreSave_addGameLevelPoint(&D_00569B70, 100);
            cEm00_setState(self, 1, 0x12, 0);
            return 1;
        }
        case 0x33: case 0x35:
            switch (self->emNo) {
            default:
                cEm00_setState(self, 1, 3, 0);
                return 1;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                cEm00_setState(self, 1, 4, 0);
                return 1;
            }
        case 0xD:
            cEm00_setState(self, 1, 4, 0);
            return 1;
        }
    }

    if ((self->emFlags & EMFLAG_RUSH) && self->hp > 0 && !D_005CB010) {
        func_0026A338((char *)self);
        return 1;
    }
    if (self->mode == 1 && self->phase == 0x16 && self->step < 4) {
        unsigned int lim;

        switch (cDamageTake_getKind(self->take)) {
        case 8: case 9: case 0xA: case 0xB: case 0x1C: case 0x30: case 0x52:
            cEm00_setState(self, 1, 8, 0);
            return 1;
        }
        if (self->hp <= 0) {
            cEm00_setState(self, 2, 4, 0);
        } else {
            switch (cCoreSave_getGameLevel(&D_00569B70)) {
            default:
            case 1:
                lim = 15;
                break;
            case 2:
                lim = 10;
                break;
            case 3:
                lim = 5;
                break;
            case 4:
                lim = 5;
                break;
            case 5:
                lim = 5;
                break;
            }
            switch (self->emNo) {
            case 0x211: case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                if (lim < self->unk1866 && (irand() & 1)) {
                    self->unk1866 = 0;
                    self->mode = 1;
                    self->phase = 0x16;
                    self->step = 4;
                    self->stepArg = 0;
                    return 0;
                }
                break;
            }
            cEm00_setState(self, 1, 0x16, 0);
        }
        return 1;
    }
    if ((self->seqFlags & CEM00_SEQ_COUNTER_FRAME) ||
        (cDamageTake_getKind(self->take) == 0x2B && self->unk1754 > 0.0f)) {
        unsigned int lim;

        counter = 0;
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        default:
        case 1:
            lim = 15;
            break;
        case 2:
            lim = 10;
            break;
        case 3:
            lim = 5;
            break;
        case 4:
            lim = 5;
            break;
        case 5:
            lim = 3;
            break;
        }
        switch (self->emNo) {
        case 0x220: case 0x221: case 0x222: case 0x223:
            lim /= 2;
            break;
        }
        if (cDamageTake_getKind(self->take) == 0x2B) {
            self->unk5B4 = 0;
            if (self->unk1866 >= lim) {
                counter = irand() & 1;
            }
        } else {
            switch (self->emNo) {
            default:
                counter = irand() % 8 == 0;
                break;
            case 0x204: case 0x205: case 0x206: case 0x207: case 0x208: case 0x209:
            case 0x20B: case 0x20C: case 0x20D: case 0x210: case 0x211: case 0x213:
            case 0x217: case 0x21C: case 0x21F: case 0x224: case 0x226: case 0x227:
            case 0x228: case 0x229: case 0x22A: case 0x22B: case 0x22C: case 0x22D:
            case 0x22E: case 0x22F: case 0x23A: case 0x241: case 0x24A: case 0x24B:
            case 0x24F: case 0x250: case 0x251: case 0x252: case 0x256: case 0x25A:
            case 0x25B: case 0x260: case 0x264: case 0x265: case 0x275: case 0x276:
            case 0x278: case 0x279: case 0x27E:
                counter = (irand() & 1) ^ 1; /* andi, xori (0x20B64C) */
                break;
            }
        }
        if (cCoreSave_getGameLevel(&D_00569B70) >= 3 && irand() % 3 == 0) {
            counter = 1;
        }
        if (D_005CB010) {
            counter = 0;
        }
        if (counter && self->counterVital > 0 && !func_0026F1D8(self)) {
            self->unk1866 = 0;
            cGameObj_setHpClamped((struct cGameObj *)self, self->counterVital);
            self->hitFlash = 5.0f;
            self->hitSeSlot = -1;
            self->hitSeKey = 0;
            cEm00_setState(self, 1, CEM00_PHASE_COUNTER, 0);
            return 0;
        }
        if ((self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) && self->hp <= 0) {
            cEm00_setState(self, 2, 2, 0);
            return 1;
        }
        switch (cDamageTake_getKind(self->take)) {
        case 2: case 3: case 4: case 5: case 7: case 0x19: case 0x2A: case 0x2C:
        case 0x2D: case 0x2E:
            if (self->hp > 0) {
                func_0026A338((char *)self);
                return 1;
            }
            cEm00_setState(self, 1, 0x13, 0);
            return 1;
        case 0x32: case 0x34: case 0x36:
            cEm00_setState(self, 1, 0x13, 0);
            return 1;
        case 0x12: case 0x15: case 0x17: case 0x1B:
            if (self->mode == 1 && self->phase == 7 && (self->seqFlags & 4)) {
                return 1;
            }
            cEm00_setState(self, 1, 7, 0);
            return 1;
        case 0x11: case 0x16: case 0x18:
            if (self->mode == 1 && self->phase == 7 && (self->seqFlags & 4)) {
                return 1;
            }
            cEm00_setState(self, 1, 7, 1);
            return 1;
        case 0x13: case 0x53:
            cEm00_setState(self, 1, 0xA, 0);
            return 1;
        case 0x54:
            self->hp = 0;
            cEm00_setState(self, 1, 0x13, 1);
            return 1;
        case 0x14:
            cEm00_setState(self, 1, 0xA, 1);
            return 1;
        case 0x2B:
            cEm00_setState(self, 1, 0x13, 0);
            return 1;
        case 1: case 0x55:
            break;
        case 8: case 0xA:
            switch (self->emNo) {
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x260: case 0x264: case 0x265: case 0x278: case 0x279:
                if (self->hp > 0) {
                    func_0026A338((char *)self);
                    return 1;
                }
                cEm00_setState(self, 1, 0x13, 0);
                return 1;
            }
            break;
        }
    }

    if (self->emFlags & 0x4000) {
        cGameObj_setHpClamped((struct cGameObj *)self, self->counterVital);
        if (cDamageTake_getKind(self->take) == 0x30 || cDamageTake_getKind(self->take) == 0x52) {
            cEm00_setState(self, 1, 0x10, 0);
            return 1;
        }
    }
    if (self->hp <= 0 && (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT)) {
        cEm00_setState(self, 2, 2, 0);
        return 1;
    }
    if (self->emFlags2 & 0x40) {
        cEm00_setState(self, 1, 0x18, 0);
        return 1;
    }
    if ((self->seqFlags & 0x24) || (self->emFlags & 0x20)) {
        switch (cDamageTake_getKind(self->take)) {
        case 0x1C: case 0x30: case 0x36: case 0x52:
            break;
        default:
            if (cEm00_rollCounterOnHit(self)) {
                return 0;
            }
            break;
        }
        switch (cDamageTake_getKind(self->take)) {
        default:
            cEm00_setState(self, 1, 8, 1);
            return 1;
        case 0x12: case 0x15: case 0x17: case 0x1B:
            if (self->mode == 1 && self->phase == 7 && (self->seqFlags & 4)) {
                return 1;
            }
            cEm00_setState(self, 1, 7, 0);
            return 1;
        case 0x11: case 0x16: case 0x18:
            if (self->mode == 1 && self->phase == 7 && (self->seqFlags & 4)) {
                return 1;
            }
            cEm00_setState(self, 1, 7, 1);
            return 1;
        case 8:
            cEm00_setState(self, 1, 8, 0);
            return 1;
        case 0xA: case 0xB:
            cEm00_setState(self, 1, 8, 3);
            return 1;
        case 9: case 0x1C: case 0x30: case 0x52:
            cEm00_setState(self, 1, 8, 2);
            return 1;
        case 1: case 6: case 0xC: case 0xE: case 0xF: case 0x10: case 0x19: case 0x1A:
        case 0x2A: case 0x2F: case 0x33: case 0x35:
            cEm00_setState(self, 1, 3, 0);
            return 1;
        case 0x13: case 0x53:
            cEm00_setState(self, 1, 0xA, 0);
            return 1;
        case 0x54:
            self->hp = 0;
            cEm00_setState(self, 1, 0x13, 0);
            return 1;
        case 0x14:
            cEm00_setState(self, 1, 0xA, 1);
            return 1;
        case 0x55:
            cEm00_setState(self, 1, 3, 2);
            return 1;
        case 0xD:
            cEm00_setState(self, 1, 4, 0);
            return 1;
        }
    }
    if (self->hp <= 0 || self->counterVital <= 0) {
        switch (cDamageTake_getKind(self->take)) {
        case 2: case 3: case 4: case 5: case 7: case 0x2C: case 0x2D: case 0x2E:
            if (self->seqFlags & CEM00_SEQ_COUNTER_FRAME) {
                cEm00_setState(self, 2, 1, 0);
                return 1;
            }
            cEm00_setState(self, 2, 0, 0);
            return 1;
        case 0x12: case 0x15: case 0x17: case 0x1B:
            if (self->mode == 1 && self->phase == 7 && (self->seqFlags & 4)) {
                return 1;
            }
            cEm00_setState(self, 1, 7, 0);
            return 1;
        case 0x11: case 0x16: case 0x18:
            if (self->mode == 1 && self->phase == 7 && (self->seqFlags & 4)) {
                return 1;
            }
            cEm00_setState(self, 1, 7, 1);
            return 1;
        case 1:
        default:
            cEm00_setState(self, 1, 3, 0);
            return 1;
        case 8:
            cEm00_setState(self, 1, 8, 0);
            return 1;
        case 9: case 0x1C: case 0x30: case 0x52:
            cEm00_setState(self, 1, 8, 2);
            return 1;
        case 0xA: case 0xB:
            cEm00_setState(self, 1, 8, 3);
            return 1;
        case 0x33: case 0x35:
            cEm00_setState(self, 1, 3, 0);
            return 1;
        case 0x13: case 0x53:
            cEm00_setState(self, 1, 0xA, 0);
            return 1;
        case 0x54:
            self->hp = 0;
            cEm00_setState(self, 1, 0x13, 0);
            return 1;
        case 0x14:
            cEm00_setState(self, 1, 0xA, 1);
            return 1;
        case 0x55:
            cEm00_setState(self, 1, 3, 2);
            return 1;
        case 0xD:
            cEm00_setState(self, 1, 4, 0);
            return 1;
        }
    }

    if (ReturnZero_20D138(self)) {
        return 1;
    }
    if (func_0020CAC8(self, 0)) {
        return 0;
    }
    if (func_0020D398(self)) {
        return 0;
    }
    if (func_0020CD00(self)) {
        return 0;
    }
    if (func_0020D140(self)) {
        return 0;
    }
    switch (cDamageTake_getKind(self->take)) {
    default:
        if (func_0024BF20(self)) {
            return 1;
        }
        if (func_0026F1D8(self) || (self->seqFlags & 0x100)) {
            switch (self->emNo) {
            default:
                cEm00_setState(self, 1, 1, 0);
                return 1;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                cEm00_setState(self, 1, 8, 4);
                return 1;
            }
        }
        switch (self->emNo) {
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            cEm00_setState(self, 1, 8, 4);
            return 1;
        }
        switch (cDamageTake_getKind(self->take)) {
        case 2: case 3: case 4: case 5:
            cEm00_setState(self, 1, 1, 0);
            return 1;
        }
        cEm00_setState(self, 1, 0, 0);
        return 1;
    case 0x2C:
        if (irand() & 1) {
            cEm00_setState(self, 1, 0, 1);
        } else {
            cEm00_setState(self, 1, 1, 1);
        }
        return 1;
    case 0x11: case 0x12: case 0x15: case 0x16:
        if (func_0024BF20(self)) {
            return 1;
        }
        flag = 0;
        if (func_0026F1D8(self) || (self->seqFlags & 0x100)) {
            flag = 1;
        }
        switch (self->emNo) {
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            flag = 1;
            break;
        case 0x260: case 0x264: case 0x265:
            cEm00_setState(self, 1, 0, 0);
            return 1;
        }
        if (flag) {
            switch (cDamageTake_getKind(self->take)) {
            case 0x12: case 0x15:
            default:
                if (self->mode == 1 && self->phase == 7 && (self->seqFlags & 4)) {
                    return 1;
                }
                cEm00_setState(self, 1, 7, 0);
                return 1;
            case 0x11: case 0x16:
                if (self->mode == 1 && self->phase == 7 && (self->seqFlags & 4)) {
                    return 1;
                }
                cEm00_setState(self, 1, 7, 1);
                return 1;
            }
        }
        switch (cDamageTake_getKind(self->take)) {
        case 0x15:
        default:
            cEm00_setState(self, 1, 2, 0);
            return 1;
        case 0x16:
            cEm00_setState(self, 1, 2, 1);
            return 1;
        case 0x11: case 0x12:
            cEm00_setState(self, 1, 1, 0);
            return 1;
        }
    case 0x17: case 0x18: case 0x1B:
        if (func_0024BF20(self)) {
            return 1;
        }
        flag = 0;
        if (func_0026F1D8(self) || (self->seqFlags & 0x100)) {
            flag = 1;
        }
        switch (self->emNo) {
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            flag = 1;
            break;
        case 0x260: case 0x264: case 0x265:
            cEm00_setState(self, 1, 0, 0);
            return 1;
        }
        if (self->slowFlinch == 0 && cCoreSave_getGameLevel(&D_00569B70) <= 4) {
            flag = 1;
        }
        if (flag) {
            switch (cDamageTake_getKind(self->take)) {
            default:
                if (self->mode == 1 && self->phase == 7 && (self->seqFlags & 4)) {
                    return 1;
                }
                cEm00_setState(self, 1, 7, 0);
                return 1;
            case 0x18:
                if (self->mode == 1 && self->phase == 7 && (self->seqFlags & 4)) {
                    return 1;
                }
                cEm00_setState(self, 1, 7, 1);
                return 1;
            }
        }
        switch (cDamageTake_getKind(self->take)) {
        case 0x18:
        default:
            cEm00_setState(self, 1, 2, 1);
            return 1;
        case 0x17: case 0x1B:
            cEm00_setState(self, 1, 2, 0);
            return 1;
        }
    case 1: case 6: case 0xE: case 0x10: case 0x19: case 0x1A:
        if (func_0026F1D8(self) || (self->seqFlags & 0x100)) {
            switch (self->emNo) {
            default:
                cEm00_setState(self, 1, 3, 0);
                return 1;
            case 0x260: case 0x264: case 0x265:
                cEm00_setState(self, 1, 1, 0);
                return 1;
            }
        }
        switch (self->emNo) {
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            cEm00_setState(self, 1, 3, 0);
            return 1;
        case 0x260: case 0x264: case 0x265:
            switch (cDamageTake_getKind(self->take)) {
            case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 0xA:
            case 0xB: case 0xC: case 0xD: case 0xF: case 0x11: case 0x12: case 0x13:
            case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A:
            default:
                cEm00_setState(self, 1, 0, 0);
                return 1;
            case 1: case 0xE: case 0x10:
                cEm00_setState(self, 1, 1, 0);
                return 1;
            }
        }
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        default:
        case 1: case 2: case 3: case 4:
            switch (self->emNo) {
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x220: case 0x221: case 0x222: case 0x223: case 0x245: case 0x246:
            case 0x247: case 0x24F: case 0x250: case 0x251: case 0x260: case 0x264:
            case 0x265: case 0x278: case 0x279:
                break;
            default:
                /* 0x1A does what default does: retail has both copies (0x20C438, 0x20C460). */
                switch (cDamageTake_getKind(self->take)) {
                case 0x19:
                    break;
                default:
                    if (self->slowFlinch == 0 && cCoreSave_getGameLevel(&D_00569B70) < 5) {
                        cEm00_setState(self, 1, 3, 0);
                        return 1;
                    }
                    break;
                case 0x1A:
                    if (self->slowFlinch == 0 && cCoreSave_getGameLevel(&D_00569B70) < 5) {
                        cEm00_setState(self, 1, 3, 0);
                        return 1;
                    }
                    break;
                }
                break;
            }
            break;
        case 5:
            break;
        }
        cEm00_setState(self, 1, 1, 0);
        return 1;
    case 0xC: case 0xF:
        if (func_0026F1D8(self) || (self->seqFlags & 0x100)) {
            switch (self->emNo) {
            case 0x260: case 0x264: case 0x265:
                cEm00_setState(self, 1, 1, 0);
                return 1;
            }
            cEm00_setState(self, 1, 4, 0);
            return 1;
        }
        switch (self->emNo) {
        case 0x260: case 0x264: case 0x265:
            cEm00_setState(self, 1, 1, 0);
            return 1;
        }
        cEm00_setState(self, 1, 3, 0);
        return 1;
    case 0xD:
        if (func_0026F1D8(self) || (self->seqFlags & 0x100)) {
            switch (self->emNo) {
            case 0x260: case 0x264: case 0x265:
                cEm00_setState(self, 1, 1, 0);
                return 1;
            }
            cEm00_setState(self, 1, 4, 0);
            return 1;
        }
        switch (self->emNo) {
        case 0x260: case 0x264: case 0x265:
            cEm00_setState(self, 1, 1, 0);
            return 1;
        }
        cEm00_setState(self, 1, 4, 0);
        return 1;
    case 8:
        switch (self->emNo) {
        case 0x264: case 0x265:
            cEm00_setState(self, 1, 0, 0);
            return 1;
        }
        if (func_0026F1D8(self) || (self->seqFlags & 0x100)) {
            cEm00_setState(self, 1, 8, 2);
            return 1;
        }
        if (D_005CB010) {
            cEm00_setState(self, 1, 8, 0);
            return 1;
        }
        if (cEm00_rollCounterOnHit(self)) {
            return 0;
        }
        switch (self->emNo) {
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
        case 0x220: case 0x221: case 0x222: case 0x223: case 0x245: case 0x246:
        case 0x247: case 0x24F: case 0x250: case 0x251: case 0x264: case 0x265:
        case 0x278: case 0x279:
            cEm00_setState(self, 1, 1, 0);
            return 1;
        }
        cEm00_setState(self, 1, 8, 0);
        return 1;
    case 0xA: case 0xB:
        switch (self->emNo) {
        case 0x264: case 0x265:
            cEm00_setState(self, 1, 0, 0);
            return 1;
        }
        if (func_0026F1D8(self) || (self->seqFlags & 0x100)) {
            cEm00_setState(self, 1, 8, 3);
            return 1;
        }
        if (cEm00_rollCounterOnHit(self)) {
            return 0;
        }
        cEm00_setState(self, 1, 8, 3);
        return 1;
    case 9: case 0x1C: case 0x30: case 0x52:
        cEm00_setState(self, 1, 8, 2);
        return 1;
    case 0x55:
        cEm00_setState(self, 1, 3, 2);
        return 1;
    case 0x2E:
        cEm00_setState(self, 1, 0x11, 0);
        return 1;
    case 0x2F:
        switch (self->emNo) {
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
        case 0x220: case 0x221: case 0x222: case 0x223: case 0x245: case 0x246:
        case 0x247: case 0x24F: case 0x250: case 0x251: case 0x260: case 0x264:
        case 0x265: case 0x278: case 0x279:
            cEm00_setState(self, 1, 0x11, 0);
            return 1;
        }
        cEm00_setState(self, 1, 3, 0);
        return 1;
    case 0x13: case 0x14:
        switch (self->emNo) {
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            cEm00_setState(self, 1, 0xA, 0);
            return 1;
        case 0x260: case 0x264: case 0x265:
            cEm00_setState(self, 1, 0, 0);
            return 1;
        }
        if (func_0026F1D8(self) || (self->seqFlags & 0x100)) {
            if (cDamageTake_getKind(self->take) == 0x14) {
                cEm00_setState(self, 1, 0xA, 1);
                return 1;
            }
            cEm00_setState(self, 1, 0xA, 0);
            return 1;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
            cEm00_setState(self, 1, 1, 0);
            return 1;
        }
        cEm00_setState(self, 1, 0xA, 0);
        return 1;
    case 0x2A:
        switch (self->emNo) {
        default:
            cEm00_setState(self, 1, 1, 0);
            return 1;
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            cEm00_setState(self, 1, 3, 0);
            return 1;
        }
    case 0x31:
        switch (self->emNo) {
        default:
            cEm00_setState(self, 1, 1, 0);
            return 1;
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            cEm00_setState(self, 1, 3, 0);
            return 1;
        }
    case 0x53:
        cEm00_setState(self, 1, 0xA, 0);
        return 1;
    case 0x54:
        self->hp = 0;
        cEm00_setState(self, 1, 0x13, 0);
        return 1;
    case 0x32: case 0x34: case 0x36:
        switch (self->emNo) {
        default:
            cEm00_setState(self, 1, 1, 0);
            return 1;
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            cEm00_setState(self, 1, 3, 0);
            return 1;
        }
    case 0x33: case 0x35:
        switch (self->emNo) {
        default:
            cEm00_setState(self, 1, 3, 0);
            return 1;
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            cEm00_setState(self, 1, 4, 0);
            return 1;
        }
    }
}
