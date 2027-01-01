/* sn-2.95.3-136 matched TU. */

#include "godhand/pl00.h"
#include "godhand/player.h"
#include "godhand/gameWork.h"
#include "godhand/cCamManager.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/capVu0.h"
#include "godhand/cEm00.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cActionButton.h"
#include "godhand/cVec.h"

/* Mode 0, the given phase and step argument, step 0; returns 1, for the caller to return. */
static __inline__ int setAction(pl00 *self, int phase, int arg)
{
    cGameObj_setPhase(&self->base, 0, phase, arg);
    return 1;
}

/* Choose the player's (a0) next action from the pad and switch to it; 1 when it switched or
 * cEm00_startRoomHitAim took over, else 0. With mode 0 every input is read; with mode set, each
 * group of inputs needs its bit of seqFlags.
 * - unk15F4 bit 0x10, once the heat gauge has drained to its floor: end heat mode (phase 9),
 *   unless unk15F4 has 0x200 or 0x80000, the phase is already 9, mode is set without any of
 *   seqFlags 0x70, or seqFlags has 0x8 or 0x4.
 * - mode 0, without bit 0x10 and with the gauge's mode 0: start effect 0x2E once (bit 0x20).
 * - cEm00_startRoomHitAim (mode 0 or seqFlags 0x40): 1 when it takes over.
 * - When mode is 0 or seqFlags has 0x40, and key input is stopped (GAMEFLAG_KEY_STOP),
 *   only stand. Otherwise:
 *   - (seqFlags 0x10) heat mode (phase 8), god item (0x2B), moves with the object in sub698
 *     (0x14, 0x15) or sub6A0 (0x16);
 *   - at combo slot 0, a knocked-down enemy ahead: hold it (0xE) or offer the stamp;
 *   - unk622: catch a target; with the stick pushed and the held object high and near, 0x10;
 *   - unk621..unk623: a combo (phase 0xB, sets 0 to 5) or phase 0xC, 0xD or 0xF; 0 when the
 *     set is used up, mode is set and seqFlags lacks 0x20;
 *   - pad bit 1 without sub6A0: phase 0xA;
 *   - (seqFlags 0x40) without sub6A0: unk627: phase 6; a second-stick flick (unk61E): phase 6 or
 *     7, but 0 while the player camera is current and its unk520 is set;
 *   - (seqFlags 0x10) pad bit 4: phase 4;
 *   - (seqFlags 0x40) set unk15F4 bit 0x100 when neither object is held;
 *   - 0 when mode is set without seqFlags 0x20;
 *   - unk15F4 bit 0x20, neither object held: offer what can be picked up; then
 *     IsSpecialConditionMet_12C758;
 *   - stick not pushed (unk61F clear): 0 while mode is set or unk1601 or unk1602 is above 0,
 *     else stand;
 *   - stick pushed: phase 1 or 2 when unk608 is under 70 degrees, phase 3 when over 120; in
 *     between, stand.
 * Phases 4 and 0xA, and stand (phase 0) to 3, give 0 when the player is already in that phase;
 * phases 0 to 3 start the jump setup first (cEm00_startJumpSetup). */
__attribute__((section(".text.func_00123938")))
int func_00123938(void *a0, int mode)
{
    pl00 *self = a0;

    if (self->unk15F4 & 0x10) {
        /* Set by two tests, as retail builds it (sltiu and movn, 0x12397C, 0x123984):
         * initialised with the 0x200 test itself, 770 for 769 instructions. */
        int ok = 1;

        if (self->unk15F4 & 0x200) {
            ok = 0;
        }
        if (self->unk15F4 & 0x80000) {
            ok = 0;
        }
        if (cHeatSys_SubHeatGage(&D_005CB000, 1, 0.0f) && ok
            && !(self->base.mode == 0 && self->base.phase == 9)
            && (mode == 0 || (self->base.seqFlags & 0x70))
            && !(self->base.seqFlags & 0xC)) {
            cHeatSys_SetHeatMode(&D_005CB000, 0);
            self->base.hitFlash = 3.0f;
            return setAction(self, 9, 0);
        }
    }
    if (mode == 0) {
        if (!(self->unk15F4 & 0x10) && D_005CB000.mode == 0 && !(self->unk15F4 & 0x20)) {
            self->unk15F4 |= 0x20;
            /* (cObj *): SetEffect takes the owner as its base class */
            SetEffect(0, 0x2E, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
        }
    }
    if (mode == 0 || (self->base.seqFlags & 0x40)) {
        /* (cEm00 *): the callee takes the player through this type */
        if (cEm00_startRoomHitAim((cEm00 *)self)) {
            return 1;
        }
    }
    if (!((mode == 0 || (self->base.seqFlags & 0x40)) && (D_00747A78 & GAMEFLAG_KEY_STOP))) {
        if (mode == 0 || (self->base.seqFlags & 0x10)) {
            self->unk15F4 |= 0x400;
            if ((D_007474A0.padBtn & 0x2) && D_005CB000.mode == 0
                && cHeatSys_GetHeatLv(&D_005CB000)) {
                return setAction(self, 8, 0);
            }
            if (self->unk624 && self->sub6A0 == 0 && cCoreSave_getGodItem(&D_00569B70)) {
                return setAction(self, 0x2B, 0);
            }
            if (self->sub698) {
                if (self->unk622) {
                    return setAction(self, 0x14, 1);
                }
                if (self->unk621) {
                    return setAction(self, 0x14, 0);
                }
                if (self->unk623) {
                    return setAction(self, 0x15, 0);
                }
            }
            if (self->sub6A0 && (self->unk621 != 0 || self->unk622 != 0 || self->unk623 != 0)) {
                return setAction(self, 0x16, 0);
            }
            if (self->comboSlot == 0) {
                cVec at;
                cGameObj *obj;

                CVEC_COPY(at, self->base.pos);
                obj = func_00291010(&D_005864F0, &at, self->base.rot.y, 2.5f,
                                                1.5707964f, 0, 0, 0);
                if (obj != 0) {
                    float dy = self->base.pos->y - cGameObj_vGetPos(obj)->y;

                    if (dy < 0.0f) {
                        dy = -dy;
                    }
                    if (cGameObj_isDownedEnemy(&self->base, obj) && dy < 0.5f) {
                        if (self->unk622) {
                            if (self->unk61F && self->unk608 < 0.7853982f) {
                                self->held = obj;
                                self->unk648 = 0x3C;
                                return setAction(self, 0xE, 0);
                            }
                        }
                        if (self->sub6A0 == 0 && self->sub698 == 0) {
                            SetActionStamp(obj);
                        }
                    }
                }
            }
            if (self->unk622) {
                pl00_catchTarget(self, 0);
                if (self->held != 0) {
                    float y = cGameObj_vGetPos(self->held)->y;
                    /* retail loads pos once, before the second call (0x123D10); with
                     * self->base.pos written at each use, 222 words differ (of 769) */
                    cVec *pos = self->base.pos;
                    float dy = y - pos->y;
                    float dist = distSqXZ(pos, cGameObj_vGetPos(self->held));

                    if (1.2f < dy && dist < 4.0f && self->unk61F) {
                        if (2.3561945f < self->unk608) {
                            return setAction(self, 0x10, 1);
                        }
                        return setAction(self, 0x10, 0);
                    }
                }
            }
            func_00129CC8(self);
            func_0012A108(self);
            if (self->unk623) {
                if (self->unk61F && 2.3561945f < self->unk608) {
                    if (func_0012C000(self, 5) && mode != 0 && !(self->base.seqFlags & 0x20)) {
                        return 0;
                    }
                    self->comboSet = 5;
                    self->comboSlot = 0;
                    return setAction(self, 0xB, 0);
                }
                if (self->unk15F4 & 0x8000) {
                    return setAction(self, 0xC, 2);
                }
                if (func_0012C000(self, 2) && mode != 0 && !(self->base.seqFlags & 0x20)) {
                        return 0;
                    }
                    self->comboSet = 2;
                    self->comboSlot = 0;
                    return setAction(self, 0xB, 0);
            }
            if (self->unk622) {
                if (self->unk61F && 2.3561945f < self->unk608) {
                    if (func_0012C000(self, 4) && mode != 0 && !(self->base.seqFlags & 0x20)) {
                        return 0;
                    }
                    self->comboSet = 4;
                    self->comboSlot = 0;
                    return setAction(self, 0xB, 0);
                }
                if (self->unk15F4 & 0x8000) {
                    return setAction(self, 0xC, 1);
                }
                if (self->unk15F4 & 0x10000) {
                    return setAction(self, 0xD, 0);
                }
                if (self->unk15F4 & 0x20000) {
                    return setAction(self, 0xF, 0);
                }
                if (func_0012C000(self, 1) && mode != 0 && !(self->base.seqFlags & 0x20)) {
                        return 0;
                    }
                    self->comboSet = 1;
                    self->comboSlot = 0;
                    return setAction(self, 0xB, 0);
            }
            if (self->unk621) {
                if (self->unk61F && 2.3561945f < self->unk608) {
                    if (func_0012C000(self, 3) && mode != 0 && !(self->base.seqFlags & 0x20)) {
                        return 0;
                    }
                    self->comboSet = 3;
                    self->comboSlot = 0;
                    return setAction(self, 0xB, 0);
                }
                if (self->unk15F4 & 0x8000) {
                    return setAction(self, 0xC, 0);
                }
                if (func_0012C000(self, 0) && mode != 0 && !(self->base.seqFlags & 0x20)) {
                    return 0;
                }
                if (self->comboSet != 0) {
                    self->comboSet = 0;
                    self->comboSlot = 0;
                }
                return setAction(self, 0xB, 0);
            }
            if ((D_007474A0.padBtn & 0x1) && self->sub6A0 == 0) {
                if (self->base.mode == 0 && self->base.phase == 0xA) {
                    return 0;
                }
                return setAction(self, 0xA, 0);
            }
        }
        if (mode == 0 || (self->base.seqFlags & 0x40)) {
            if (self->sub6A0 == 0) {
                self->unk15F4 |= 0x400;
                if (self->unk627) {
                    return setAction(self, 6, 0);
                }
                if (self->unk61E) {
                    /* cam cannot be 0, but retail tests it (beql $s0 at 0x12413C): without
                     * the test, 767 for 769 instructions */
                    struct cPlCamera *cam = &D_00463050.player;

                    if (cCamManager_isCk_CamClass(&D_00463050, CAMMGR_MODE_PLAYER) && cam != 0
                        && cam->unk520 != 0) {
                        return 0;
                    }
                    if (self->unk614 < 0.7853982f) {
                        self->unk1603 = 2;
                        return setAction(self, 7, 0);
                    }
                    if (2.3561945f < self->unk614) {
                        self->base.hitFlash = 5.0f;
                        return setAction(self, 6, 1);
                    }
                    if (0.0f < self->unk610) {
                        self->base.hitFlash = 5.0f;
                        return setAction(self, 6, 2);
                    }
                    self->base.hitFlash = 5.0f;
                    return setAction(self, 6, 3);
                }
            }
        }
        if (mode == 0 || (self->base.seqFlags & 0x10)) {
            self->unk15F4 |= 0x400;
            if (D_007474A0.padBtn & 0x4) {
                if (self->base.mode == 0 && self->base.phase == 4) {
                    return 0;
                }
                return setAction(self, 4, 0);
            }
        }
        if (mode == 0 || (self->base.seqFlags & 0x40)) {
            if (self->sub6A0 == 0 && self->sub698 == 0) {
                self->unk15F4 |= 0x100;
            }
        }
        if (mode != 0 && !(self->base.seqFlags & 0x20)) {
            return 0;
        }
        self->unk15F4 |= 0x400;
        if (self->unk15F4 & 0x20) {
            if (self->sub6A0 == 0 && self->sub698 == 0) {
                /* (cGameObj *), (cOmWeapon *): unk69C holds the weapon as its base class */
                self->unk69C = (cGameObj *)func_0012A610(&self->base);
                if (self->unk69C != 0) {
                    if (Obj1D00_GetField_665((cOmWeapon *)self->unk69C)) {
                        func_002DBFB0(self->unk69C->pos);
                    } else {
                        func_002DBD40(self->unk69C->pos);
                    }
                }
            }
            if (self->sub6A0 == 0 && self->sub698 == 0) {
                self->carryTarget = func_0012B328(&self->base);
                if (self->carryTarget != 0) {
                    func_002DC108(self->carryTarget->pos);
                }
            }
            /* (char *): the callee is declared over bytes */
            IsSpecialConditionMet_12C758((char *)self);
        }
        if (!self->unk61F) {
            if (mode != 0) {
                return 0;
            }
            if (self->unk1601 > 0) {
                return 0;
            }
            if (self->unk1602 > 0) {
                return 0;
            }
            /* Stand, the same code as at the end of the function: retail jumps there from
             * here (b at 0x1243A4). Without this copy, 770 for 769 instructions. */
            if (self->base.mode == 0 && self->base.phase == 0) {
                return 0;
            }
            /* (cEm00 *): the callee takes the player through this type (and below) */
            cEm00_startJumpSetup((cEm00 *)self);
            return setAction(self, 0, 0);
        } else {
            if (self->unk608 < 1.2217305f) {
                if (self->unk60C < 10000.0f) {
                    if (self->base.mode == 0 && self->base.phase == 1) {
                        return 0;
                    }
                    cEm00_startJumpSetup((cEm00 *)self);
                    return setAction(self, 1, 0);
                }
                if (self->base.mode == 0 && self->base.phase == 2) {
                    return 0;
                }
                cEm00_startJumpSetup((cEm00 *)self);
                /* One return after both arms, as retail has (0x124474): returning from each
                 * arm, 764 for 769 instructions. */
                if (self->unk15F4 & 0x4000) {
                    cGameObj_setPhase(&self->base, 0, 2, 1);
                } else {
                    cGameObj_setPhase(&self->base, 0, 2, 0);
                }
                return 1;
            }
            if (2.0943952f < self->unk608) {
                if (self->base.mode == 0 && self->base.phase == 3) {
                    return 0;
                }
                cEm00_startJumpSetup((cEm00 *)self);
                return setAction(self, 3, 0);
            }
        }
    }
    if (self->base.mode == 0 && self->base.phase == 0) {
        return 0;
    }
    cEm00_startJumpSetup((cEm00 *)self);
    return setAction(self, 0, 0);
}
