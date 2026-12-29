/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cGameObj.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageUnit.h"
#include "godhand/motion.h"
#include "godhand/rand.h"
#include "godhand/cEm00Fn.h"

/* The enemy's strike back after a hit it shrugs off: phase 0x70 of the table D_003BF1C8 (entry
 * 0x3BF54C), entered from func_0020D398 (0x20D9D4), which also restores hp (0x20D9A8). Step 0 picks
 * the attack settings and the motion from the enemy number (some enemies also from stepArg, unk6EC,
 * the game level or irand), starts effect 0x77 for enemy 0x21F, puts weapon366 and fx6 in phases 6
 * and 7, and, when the last hit has an attacker, aims at its position for 10 frames. It falls into
 * step 1, which turns toward that point and, once the motion ends or seqFlags has 0x10, sets
 * unk17CA to 30, calls func_0026EE40 and picks the next phase from the enemy number, the game level
 * and irand: 0x16, 0xA or 0x15 (0x275 and 0x276 also test emFlags2), else 0x47 while unk6EC is
 * held, else 0x15. All but that last 0x15 return at once; every other frame ends in func_00260B30,
 * which runs the attack's hit volume. */
__attribute__((section(".text.func_0023E6B0")))
void func_0023E6B0(cEm00 *self)
{
    int recA;
    int recB;
    float start;
    unsigned short sel = 0;
    int effect = FX_KIND_NONE;
    int effectNo = 1;
    int effectMode = 0;
    cOmWeapon *follow = 0;

    self->emFlags |= 0x400;
    self->emFlags2 |= 0x40000;
    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        self->hitFlash = 5.0f;
        StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x37, -1, 0);
        start = 0.0f;
        switch (self->emNo) {
        default:
            if (self->unk6EC != 0 || (irand() & 1) || cCoreSave_getGameLevel(&D_00569B70) < 3) {
                EM_MOTION_PAIR(self, recA, recB, 0x3AC, 0x3B0)
            } else {
                EM_MOTION_PAIR(self, recA, recB, 0x3B4, 0x3B8)
                self->hitFlash = 10.0f;
            }
            start = 2.0f;
            break;
        case 0x202: case 0x203: case 0x216:
            start = 2.0f;
            EM_MOTION_PAIR(self, recA, recB, 0x3AC, 0x3B0)
            break;
        case 0x204:
            if (self->stepArg != 0 || cCoreSave_getGameLevel(&D_00569B70) < 2) {
                switch (irand() % 3) {
                case 0:
                default:
                    EM_MOTION_PAIR(self, recA, recB, 0x29C, 0x2A0)
                    break;
                case 1:
                    EM_MOTION_PAIR(self, recA, recB, 0x2A4, 0x2A8)
                    break;
                case 2:
                    EM_MOTION_PAIR(self, recA, recB, 0x2AC, 0x2B0)
                    break;
                }
            } else {
                EM_MOTION_PAIR(self, recA, recB, 0x15C, 0x160)
                self->hitFlash = 10.0f;
                start = 3.0f;
            }
            StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
            break;
        case 0x25B:
            if (self->stepArg != 0 || cCoreSave_getGameLevel(&D_00569B70) < 2) {
                switch (irand() % 3) {
                case 0:
                default:
                    EM_MOTION_PAIR(self, recA, recB, 0x29C, 0x2A0)
                    break;
                case 1:
                    EM_MOTION_PAIR(self, recA, recB, 0x2A4, 0x2A8)
                    break;
                case 2:
                    EM_MOTION_PAIR(self, recA, recB, 0x2AC, 0x2B0)
                    break;
                }
            } else {
                if (irand() & 1) {
                    StoreMotionParams_2609E0(self, 0xF, 3, 0x37, -1, 0);
                    Set_Fields_1884_1894_2609F8(self, 0xF, 0, 0x37, -1, 0);
                    EM_MOTION_PAIR(self, recA, recB, 0x2D0C, 0x2D10)
                    self->hitFlash = 10.0f;
                } else {
                    StoreMotionParamsBoth_2609A8(self, 0x1E, 3, 0x3E, -1, 0);
                    EM_MOTION_PAIR(self, recA, recB, 0x2D18, 0x2D1C)
                    self->hitFlash = 10.0f;
                }
                /* Bit 1 set when unk17C3 is clear; the getter ORed in below sets it when unk17C3 is
                 * set, so this branch always passes 2. sel is still 0 here: plain sel = 0 and
                 * sel = 2 do the same but give 605 for 606 instructions (retail branches at
                 * 0x23E9F0). func_0021A538 has the same statement for enemy 0x25B (0x21F590). */
                if (self->unk17C3 != 0) {
                    sel &= ~2;
                } else {
                    sel |= 2;
                }
            }
            break;
        case 0x242: case 0x243: case 0x244:
            EM_MOTION_PAIR(self, recA, recB, 0x3690, 0x3694)
            self->hitFlash = 10.0f;
            start = 3.0f;
            break;
        case 0x250: case 0x251:
            EM_MOTION_PAIR(self, recA, recB, 0x1A10, 0x1A14)
            break;
        /* retail has a second copy of this arm: one shared label list is 602 for 606
         * instructions */
        case 0x260:
            EM_MOTION_PAIR(self, recA, recB, 0x1A10, 0x1A14)
            break;
        case 0x256:
            if (self->stepArg != 0 || cCoreSave_getGameLevel(&D_00569B70) < 2) {
                start = 2.0f;
                switch (irand() % 3) {
                case 0:
                default:
                    EM_MOTION_PAIR(self, recA, recB, 0x27D8, 0x27DC)
                    break;
                case 1:
                    EM_MOTION_PAIR(self, recA, recB, 0x27E0, 0x27E4)
                    break;
                case 2:
                    EM_MOTION_PAIR(self, recA, recB, 0x27E8, 0x27EC)
                    break;
                }
            } else {
                EM_MOTION_PAIR(self, recA, recB, 0x2AC8, 0x2ACC)
                self->hitFlash = 10.0f;
            }
            StoreMotionParamsBoth_2609A8(self, 0x14, 3, 0x44, -1, 0);
            break;
        case 0x27E:
            if (self->stepArg != 0 || cCoreSave_getGameLevel(&D_00569B70) < 2) {
                start = 2.0f;
                switch (irand() % 3) {
                case 0:
                default:
                    EM_MOTION_PAIR(self, recA, recB, 0x27D8, 0x27DC)
                    break;
                case 1:
                    EM_MOTION_PAIR(self, recA, recB, 0x27E0, 0x27E4)
                    break;
                case 2:
                    EM_MOTION_PAIR(self, recA, recB, 0x27E8, 0x27EC)
                    break;
                }
            } else if (irand() & 1) {
                EM_MOTION_PAIR(self, recA, recB, 0x2AC8, 0x2ACC)
                self->hitFlash = 10.0f;
                StoreMotionParamsBoth_2609A8(self, 0x14, 3, 0x44, -1, 0);
            } else {
                EM_MOTION_PAIR(self, recA, recB, 0x2B50, 0x2B54)
                self->hitFlash = 10.0f;
                StoreMotionParams_2609E0(self, 0x14, 3, 0x37, -1, 0);
                start = 4.0f;
                Set_Fields_1884_1894_2609F8(self, 0x1E, 0, 0x44, -1, 0);
            }
            break;
        case 0x21F:
            follow = self->weapon375;
            StoreMotionParamsBoth_2609A8(self, 0x14, 0x16, 0x37, -1, 0);
            effect = 0x77;
            effectNo = 0x1B;
            effectMode = 2;
            EM_MOTION_PAIR(self, recA, recB, 0x35B8, 0x35BC)
            self->hitFlash = 10.0f;
            break;
        case 0x278: case 0x279:
            ReleaseField6ECByTag564_26B1E8(self);
            EM_MOTION_PAIR(self, recA, recB, 0x20C4, 0x20C8)
            break;
        }
        sel |= Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, recA, recB, 2, start, sel, 0);
        /* fxKind_isSet: a plain != FX_KIND_NONE is 2 words off (0x23ECD8) */
        if (fxKind_isSet(effect)) {
            /* (cGameObj *): cEm00 starts with cGameObj's fields, here and below */
            InitRenderStruct_2A8608((cGameObj *)self, effect, effectNo, 0, effectMode, follow);
        }
        if (self->weapon366 != 0) {
            Obj1D00_ClearState_6(&self->weapon366->base);
        }
        if (self->fx6 != 0) {
            Obj1D00_ClearState_7((cOmBase *)self->fx6); /* cEm00.h holds the address as an int */
        }
        self->timerA = 0;
        if (self->take != 0) {
            cGameObj *foe = self->take->attacker;

            if (foe != 0) {
                self->timerA = 10;
                cVec_copy3(&self->posB, foe->pos);
            }
        }
        self->step++;
        /* fallthrough */
    case 1:
        if (self->timerA != 0) {
            self->timerA--;
            cGameObj_SetTgtTurn((cGameObj *)self, &self->posB, self->speedRate * 0.3926991f);
        }
        if (moveMotion(self) != 0 || (self->seqFlags & 0x10) != 0) {
            self->unk17CA = 30;
            func_0026EE40(self, 0, 0);
            switch (self->emNo) {
            case 0x200: case 0x201: case 0x202: case 0x203: case 0x204: case 0x20C:
            case 0x213: case 0x214: case 0x215: case 0x216: case 0x217: case 0x21A:
            case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225: case 0x227:
            case 0x228: case 0x229: case 0x22A: case 0x22B: case 0x22C: case 0x22D:
            case 0x22E: case 0x22F: case 0x23A: case 0x23B: case 0x240: case 0x242:
            case 0x243: case 0x244: case 0x248: case 0x249: case 0x24A: case 0x24B:
            case 0x24C: case 0x24D: case 0x24E: case 0x24F: case 0x252: case 0x25A:
            case 0x25B:
                switch (cCoreSave_getGameLevel(&D_00569B70)) {
                case 2: case 3: case 4:
                    if ((irand() & 3) == 0) {
                        cEm00_setState(self, 0, 0x16, 0);
                        return;
                    }
                    break;
                case 5:
                    cEm00_setState(self, 0, 0x16, 0);
                    return;
                case 1:
                default:
                    break;
                }
                break;
            case 0x256: case 0x27E:
                if (irand() & 1) {
                    cEm00_setState(self, 0, 0x16, 0);
                    return;
                }
                cEm00_setState(self, 0, 0xA, 1);
                return;
            case 0x250: case 0x251:
                switch (cCoreSave_getGameLevel(&D_00569B70)) {
                case 1: case 2:
                default:
                    if ((irand() & 7) == 0) {
                        cEm00_setState(self, 0, 0x16, 0);
                        return;
                    }
                    break;
                case 3: case 4: case 5:
                    if (irand() % 3 == 0) {
                        cEm00_setState(self, 0, 0x16, 0);
                        return;
                    }
                    break;
                }
                break;
            case 0x260:
                switch (cCoreSave_getGameLevel(&D_00569B70)) {
                case 1: case 2:
                default:
                    if ((irand() & 7) == 0) {
                        cEm00_setState(self, 0, 0x16, 0);
                        return;
                    }
                    break;
                case 3: case 4: case 5:
                    if (irand() % 3 == 0) {
                        cEm00_setState(self, 0, 0x16, 0);
                        return;
                    }
                    break;
                }
                break;
            case 0x275: case 0x276:
                if ((self->emFlags2 & 0x10380) != 0) {
                    cEm00_setState(self, 0, 0x15, 0);
                    return;
                }
                if (irand() & 1) {
                    cEm00_setState(self, 0, 0x16, 0);
                    return;
                }
                cEm00_setState(self, 0, 0x15, 0);
                return;
            }
            if (self->unk6EC != 0) {
                cEm00_setState(self, 0, 0x47, 0);
                return;
            }
            cEm00_setState(self, 0, 0x15, 0);
        }
        /* (cObjBase *): an enemy starts with cObjBase's fields */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    func_00260B30(self);
}
