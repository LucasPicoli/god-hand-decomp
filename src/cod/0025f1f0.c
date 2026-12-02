/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/ColiseumBattle.h"

extern void cOmWeapon_setFall(cOmWeapon *self);

extern void KillEffect(int a0, int a1, int a2);

/* Death phase machine: switches the body's collision off; step 0 kills the
 * effects, clears the hit points, drops weapons fx1 and fx5 and counts the
 * kill; step 1 fades the tint and then the alpha (with emFlags2 bit 0x100000
 * it starts the enemy's death effect first); steps 2 and 3 wait, then release
 * the enemy from cEmManage. With emFlags2 bit 0x1000 set it goes from step 0
 * to step 5, which counts the kill and ends without the fade. */
__attribute__((section(".text.func_0025F1F0")))
void func_0025F1F0(cEm00 *self)
{
    self->hitFlash = 3.0f;
    self->emFlags |= 0x10000;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
    self->emFlags |= 0x20000;
    self->objFlags |= 0x10000;
    self->unk617 = 1;
    if (self->step == 0 && (self->emFlags2 & 0x1000)) {
        self->step = 5;
    }
    switch (self->step) {
    case 0:
        KillEffect((int)self, 1, 2);
        KillEffect((int)self, 9, 2);
        func_002A8718((cGameObj *)self);
        self->hp = 0;
        if (self->emFlags2 & 0x1000) {
            self->tint.w = 1.0f;
            self->objFlags &= ~0x10u;
        }
        if (self->unk770 > 0.0f) {
            self->unk770 = 0.0f;
            self->emFlags2 |= 0x100000;
        }
        self->unk531 = -1;
        self->timer = 0.0f;
        self->timer2 = 0.0f;
        if (self->stepArg == 2) {
            self->timer = 1.0f;
            self->timer2 = 11.0f;
        }
        if (self->emFlags2 & 0x100000) {
            if (self->stepArg != 0) {
                self->timer = 1.0f;
                self->timer2 = 11.0f;
            } else {
                self->timer = 15.0f;
                self->timer2 = 18.0f;
            }
            /* the bit test repeats the enclosing one; without it the body is 4 words short */
            if ((self->emFlags2 & 0x100000) && (self->emNo == 0x249 || self->emNo == 0x24E)) {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 2, (cObj *)self, 0, 0, 0, 0);
                KillEffect((int)self, 0xB, 2);
                SetEffect(0x58, 0xB2, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
                self->seqFlags |= 1;
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0x1B, 0x52, 0, 0x123);
                func_00260B30(self);
                self->tint.y = self->tint.z = self->tint.x = 0.0f;
                self->timer = 1.0f;
                self->timer2 = 11.0f;
            }
        }
        self->unk62C |= 4;
        if (self->stepArg == 0) {
            if (!(self->emFlags2 & 0x100000)) {
                func_00273D30(self);
                if ((self->emNo != 0x21F || !(self->emFlags2 & 0x100000))
                    && !cEmBase_checkDeadFlag(self) && self->entryNo != 0xFF) {
                    cCoreSave_addKillEmNum(&D_00569B70);
                    func_0028FB08(self);
                }
            }
            if (self->weapon36D) {
                cOmWeapon_setFall(self->weapon36D);
                self->weapon36D = 0;
            }
            /* the XOR compare is retail's: emNo != 0x21F is 1 word off */
            if ((self->emNo ^ 0x21F) != 0 && self->weapon375) {
                cOmWeapon_setFall(self->weapon375);
                self->weapon375 = 0;
            }
        }
        if (self->entryNo == 0xFF && (self->emNo != 0x21F || !(self->emFlags2 & 0x100000))) {
            cCoreSave_addKillEmNum(&D_00569B70);
        }
        self->timer3 = 0.0f;
        self->step++;
        /* fallthrough */
    case 1:
        if ((self->emFlags2 & 0x100000) || self->stepArg == 2) {
            self->tint.x -= 0.1f;
            if (self->tint.x <= 0.0f) {
                self->tint.x = 0.0f;
            }
            self->tint.y = self->tint.z = self->tint.x;
        }
        if (self->timer > 0.0f) {
            self->timer -= self->speedRate;
            if (self->timer <= 0.0f) {
                if (self->emFlags2 & 0x100000) {
                    switch (self->emNo) {
                    case 0x249:
                    case 0x24E:
                        break;
                    default:
                        SetEffect(0x58, 0x3D, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
                        if (func_00292F18(&D_005864F0)) {
                            SetEffect(0x58, 0x3E, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
                        }
                        break;
                    case 0x223:
                        SetEffect(0x7B, 0x95, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
                        if (func_00292F18(&D_005864F0)) {
                            SetEffect(0x58, 0x3E, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
                        }
                        break;
                    case 0x21F:
                        SetEffect(0x77, 1, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
                        break;
                    }
                    self->timer3 = 5.0f;
                } else if (self->stepArg == 2) {
                    SetEffect(0x58, 0xA, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
                    if (func_00292F18(&D_005864F0)) {
                        SetEffect(0x58, 0x3E, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
                    }
                    self->timer3 = 5.0f;
                }
            }
        } else if (self->timer2 > 0.0f) {
            self->timer2 -= self->speedRate;
            if (self->timer2 <= 0.0f) {
                if (self->emFlags2 & 0x100000) {
                    self->tint.w = 0.0f;
                    self->step = 2;
                } else if (self->stepArg == 2) {
                    self->tint.w = 0.0f;
                    self->step = 2;
                }
            }
        } else {
            self->tint.w -= 0.1f;
            if (self->tint.w <= 0.0f) {
                self->tint.w = 0.0f;
                self->step = 2;
            }
        }
        break;
    case 2:
        if (self->emFlags2 & 0x100000) {
            self->timer = 43.0f;
        } else {
            self->timer = 30.0f;
            if (self->stepArg == 2) {
                self->timer = 45.0f;
            }
        }
        self->step++;
        /* fallthrough */
    case 3:
        if (self->timer > 0.0f) {
            self->timer -= self->speedRate;
        } else {
            if (self->stepArg == 0 && (self->emFlags2 & 0x100000)) {
                func_00273D30(self);
            }
            if (self->emNo != 0x21F || !(self->emFlags2 & 0x100000)) {
                func_00273630(self);
                if (!cEmBase_checkDeadFlag(self) && self->entryNo != 0xFF) {
                    cCoreSave_addKillEmNum(&D_00569B70);
                    func_0028FB08(self);
                }
            }
            func_002949C8(&D_005864F0);
            cEmManage_ReleaseEm(&D_005864F0, (cEmActor *)self);
            self->step++;
        }
        break;
    case 5:
        self->hp = 0;
        self->timer3 = 0.0f;
        func_00273D30(self);
        if (self->emNo != 0x21F || !(self->emFlags2 & 0x100000)) {
            func_00273630(self);
            if (!cEmBase_checkDeadFlag(self) && self->entryNo != 0xFF) {
                cCoreSave_addKillEmNum(&D_00569B70);
                func_0028FB08(self);
            }
        }
        self->unk531 = -1;
        self->step++;
        break;
    case 4:
    case 6:
        break;
    }
    if (self->timer3 > 0.0f) {
        self->timer3 -= self->speedRate;
        if (self->timer3 == 0.0f) {
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 6, (cObj *)self, 0, 0, 0, 0);
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 3, (cObj *)self, 0, 0, 0, 0);
        }
    }
}
