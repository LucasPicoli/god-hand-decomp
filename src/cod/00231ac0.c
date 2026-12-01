/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cGameObj.h"
#include "godhand/cCoreSave.h"
#include "godhand/cCamera.h"
#include "godhand/motion.h"
#include "godhand/player.h"

extern void InitRenderStruct_2A8608(cGameObj *a0, int a1, int a2, int a3, int t0, void *t1);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);

/* A turn in place. It sets CEM00_FLAG2_ATTACKING each frame. Step 0 picks the
 * turn motion for the enemy type and the facing to turn to (enemies 0x209 and
 * 0x21F also start effect 0x61 and a timer3 of 16 frames, 13 on level 5).
 * Step 1 sets EMFLAG_RUSH while timer2 counts down and turns toward the player
 * for a level-scaled number of frames; when the motion ends func_002705D8
 * picks the next action. Only enemy 0x21F reaches step 2, when timer3 runs
 * out: step 2 starts the turn back with effect 0x77 and step 3 turns toward
 * the player until the motion ends and func_002705D8 runs. After the step,
 * func_00260B30 runs while unk1864 is 0; from the first frame with seqFlags
 * bit 1 or 2 (timerC) CEM00_FLAG2_ATTACKING is cleared again. */
__attribute__((section(".text.func_00231AC0")))
void func_00231AC0(cEm00 *self)
{
    unsigned short sel;
    int recA;
    int recB;
    float angle;
    cVec *from;

    self->unk186A = 2;
    self->emFlags2 |= CEM00_FLAG2_ATTACKING;
    CheckSlotsShort2FEAndSetByte1864_262A10(self);
    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        self->timer2 = 0.0f;
        self->timer3 = 0.0f;
        self->timer = self->rot.y + 3.14159274f;
        self->timer = Adjust_theta(self->timer);
        self->timerC = 0;
        switch (self->emNo) {
        default:
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3E, -1, 0);
            recA = EM_RES_REC(EM_RES(self), 0x8FC);
            recB = EM_RES_REC(EM_RES(self), 0x900);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0x904);
            }
            break;
        case 0x20C:
        case 0x24F:
            StoreMotionParamsBoth_2609A8(self, 0x14, 0, 0x3E, 0, 0xF0);
            recA = EM_RES_REC(EM_RES(self), 0x8FC);
            recB = EM_RES_REC(EM_RES(self), 0x900);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0x904);
            }
            break;
        case 0x218:
        case 0x246:
        case 0x278:
        case 0x279:
            StoreMotionParamsBoth_2609A8(self, 0x14, 0x24, 0x3E, -1, 0);
            recA = EM_RES_REC(EM_RES(self), 0xCD8);
            recB = EM_RES_REC(EM_RES(self), 0xCDC);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0xCE0);
            }
            self->timer2 = 30.0f;
            break;
        case 0x209:
        case 0x21F:
            StoreMotionParamsBoth_2609A8(self, 0x32, 0x24, 0x3E, 0, 0xF0);
            recA = EM_RES_REC(EM_RES(self), 0x34E8);
            recB = EM_RES_REC(EM_RES(self), 0x34EC);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0x34F0);
                InitRenderStruct_2A8608((cGameObj *)self, 0x61, 0x14, 0, 2, self->weapon375);
            } else {
                InitRenderStruct_2A8608((cGameObj *)self, 0x61, 0x13, 0, 2, self->weapon375);
            }
            self->timer3 = 16.0f;
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                self->timer3 = 13.0f;
            }
            self->timer2 = 30.0f;
            break;
        case 0x264:
            if (1.9198622f < self->unk760) {
                if (0.0f < self->unk75C) {
                    StoreMotionParamsBoth_2609A8(self, 0x3C, 0x34, 0x3E, -1, 0);
                    recA = EM_RES_REC(EM_RES(self), 0x32F4);
                    recB = EM_RES_REC(EM_RES(self), 0x32F8);
                    if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                        recB = EM_RES_REC(EM_RES(self), 0x32FC);
                    }
                } else {
                    StoreMotionParamsBoth_2609A8(self, 0x3C, 0x34, 0x3E, -1, 0);
                    recA = EM_RES_REC(EM_RES(self), 0x32E8);
                    recB = EM_RES_REC(EM_RES(self), 0x32EC);
                    if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                        recB = EM_RES_REC(EM_RES(self), 0x32F0);
                    }
                }
            } else {
                if (0.0f < self->unk75C) {
                    StoreMotionParamsBoth_2609A8(self, 0x3C, 0x35, 0x3E, -1, 0);
                    recA = EM_RES_REC(EM_RES(self), 0x32C4);
                    recB = EM_RES_REC(EM_RES(self), 0x32C8);
                    if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                        recB = EM_RES_REC(EM_RES(self), 0x32CC);
                    }
                    self->timer = self->rot.y + 0.785398185f;
                    self->timer = Adjust_theta(self->timer);
                } else {
                    StoreMotionParamsBoth_2609A8(self, 0x3C, 0x35, 0x3E, -1, 0);
                    recA = EM_RES_REC(EM_RES(self), 0x32D0);
                    recB = EM_RES_REC(EM_RES(self), 0x32D4);
                    if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                        recB = EM_RES_REC(EM_RES(self), 0x32D8);
                    }
                    self->timer = self->rot.y + -0.785398185f;
                    self->timer = Adjust_theta(self->timer);
                }
            }
            self->timer2 = 30.0f;
            break;
        case 0x265:
            if (0.0f < self->unk75C) {
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0x38, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x3800);
                recB = EM_RES_REC(EM_RES(self), 0x3804);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x3808);
                }
                self->timer = self->rot.y + 1.57079637f;
                self->timer = Adjust_theta(self->timer);
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0x38, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x37F4);
                recB = EM_RES_REC(EM_RES(self), 0x37F8);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x37FC);
                }
                self->timer = self->rot.y + -1.57079637f;
                self->timer = Adjust_theta(self->timer);
            }
            self->timer2 = 30.0f;
            break;
        case 0x21C:
        case 0x225:
        case 0x22C:
        case 0x22D:
        case 0x22E:
        case 0x22F:
        case 0x24D:
        case 0x252:
        case 0x25A:
            StoreMotionParamsBoth_2609A8(self, 0x14, 9, 0x3E, -1, 0);
            recA = EM_RES_REC(EM_RES(self), 0x1200);
            recB = EM_RES_REC(EM_RES(self), 0x1204);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0x1208);
            }
            self->timer2 = 30.0f;
            break;
        }
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        self->timerA = 30;
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        case 1:
        default:
            self->timerA = self->timerA * 0.75f;
            break;
        case 2:
            self->timerA = self->timerA * 0.8f;
            break;
        case 3:
        case 4:
            self->timerA = self->timerA * 0.9f;
            break;
        case 5:
            break;
        }
        self->step++;
        /* fallthrough */
    case 1:
        if (0.0f < self->timer2) {
            self->emFlags |= EMFLAG_RUSH;
            self->timer2 -= self->speedRate;
        }
        if (self->timerA != 0) {
            self->timerA--;
            from = self->pos; /* bound: &self->pos->x at the call is 9 words off */
            angle = Turn_dest(&from->x, self->timer, &Getplayer()->pos->x, self->speedRate * 0.19634955f);
            self->timer += angle;
            self->timer = Adjust_theta(self->timer);
            self->rot.y += angle;
            self->rot.y = Adjust_theta(self->rot.y);
        }
        if (moveMotion(self) != 0) {
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->emNo == 0x21F) {
            self->timer3 -= self->speedRate;
            if (self->timer3 <= 0.0f) {
                self->step = 2;
            }
        }
        break;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        StoreMotionParamsBoth_2609A8(self, 0x32, 0x1A, 0x37, 0, 0xF0);
        recA = EM_RES_REC(EM_RES(self), 0x35A0);
        recB = EM_RES_REC(EM_RES(self), 0x35A4);
        if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
            recB = EM_RES_REC(EM_RES(self), 0x35A8);
        }
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
            InitRenderStruct_2A8608((cGameObj *)self, 0x77, 0x18, 0, 2, self->weapon375);
        } else {
            InitRenderStruct_2A8608((cGameObj *)self, 0x77, 0x17, 0, 2, self->weapon375);
        }
        self->timerA = 30;
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        case 1:
        default:
            self->timerA = self->timerA * 0.75f;
            break;
        case 2:
            self->timerA = self->timerA * 0.8f;
            break;
        case 3:
        case 4:
            self->timerA = self->timerA * 0.9f;
            break;
        case 5:
            break;
        }
        self->timer = self->rot.y + 3.14159274f;
        self->timer = Adjust_theta(self->timer);
        self->step++;
        self->timerC = 0;
        /* fallthrough */
    case 3:
        if (self->timerA != 0) {
            self->timerA--;
            from = self->pos; /* bound: &self->pos->x at the call is 10 words off */
            angle = Turn_dest(&from->x, self->timer, &Getplayer()->pos->x, self->speedRate * 0.19634955f);
            self->timer += angle;
            self->timer = Adjust_theta(self->timer);
            self->rot.y += angle;
            self->rot.y = Adjust_theta(self->rot.y);
        }
        if (moveMotion(self) != 0) {
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    if (self->unk1864 == 0) {
        func_00260B30(self);
    }
    if (self->seqFlags & (GAMEOBJ_MOTION_END | GAMEOBJ_MOTION_LOOP)) {
        self->timerC = 1;
    }
    if (self->timerC != 0) {
        self->emFlags2 &= ~CEM00_FLAG2_ATTACKING;
    }
}
