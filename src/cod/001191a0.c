/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/pl00.h"
#include "godhand/sceVu0.h"

#define ROOM_CATCH_AT_ORIGIN 0x4E   /* the catch happens at the origin */
#define ROOM_CATCH_FIXED     0x602  /* the catch happens at a fixed point */

extern void CallWithAndClearField698_12AC28(char *a0);
extern void func_0012B928(char *a0);
extern void cEm00_GetPlMotion(void *a0, int a1, float f12, float f13);
extern void func_002DB7A8(void);
extern void func_00124EC0(void *obj);
extern void pl00_clearMotionCam(void *a0, int a1, int a2);
extern void SetMotionStep(void *a0, float f12);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);

/* The player's caught state, a pl00 state (entry 0x3BD2F4 of the state table
 * D_003BD0F0). em is the enemy that caught the player (unk694). Step 0 puts
 * em at the catch point (the player's position, or a fixed point in two
 * rooms), the player beside it, em turned to face the player, and starts
 * em's motion 0x49 through cEm00_GetPlMotion; steps 1 and 3 carry the player
 * along with em's velocity, and step 5 for 15 frames with its own. Step 3 is
 * the struggle: the face buttons pressed in each 10-frame window set the pace
 * (0.7 to 2.0) and it ends with the motion once the 90-frame minimum has run
 * out. Steps 0, 2 and 4 start em's motions 0x49, 0x4A and 0x4B and fall into
 * the step after them; step 5 ends the state with the motion. */
__attribute__((section(".text.func_001191A0")))
void func_001191A0(pl00 *self)
{
    float mtx[16];
    cVec pos;
    cVec ofs;
    CVEC_TEMPS;
    cEm00 *em;
    int goal;

    em = self->unk694;
    CVEC_ZERO(pos);
    CVEC_ZERO(ofs);
    self->base.objFlags |= 0x10000;
    self->base.hitFlash = 5.0f;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    cEmManage_SetSlotWait(&D_005864F0, 2);
    self->unk15F4 |= 0x80000;
    switch (self->base.step) {
    case 0:
        CallWithAndClearField698_12AC28((char *)self);
        func_0012B928((char *)self);
        switch (D_007474A0.room) {
        default:
            CVEC_ASSIGN(pos, self->base.pos);
            break;
        case ROOM_CATCH_AT_ORIGIN:
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            break;
        case ROOM_CATCH_FIXED:
            pos.y = -13.575f;
            pos.z = -20.0f;
            pos.x = 0.0f;
            break;
        }
        CVEC_PUT(em->pos, pos);
        MtxInitRotY(mtx, self->base.rot.y);
        ofs.x = 1.8033f;
        ofs.z = -4.3902f;
        ofs.y = 0.0f;
        cVec_applyMatrix(&ofs, mtx);
        /* *self->base.pos = *em->pos + ofs: CVEC_ADD, but with the temporary
         * bound as t_ before the copy into the return slot (CVEC_ADD reads
         * &tmp_ by name). */
        {
            cVec *a_ = em->pos;
            cVec *b_ = &ofs;
            cVec *t_ = &tmp_;

            VU0_LQC2(4, a_, 0);
            VU0_SQC2_MEM(4, &tmp_, 0);
            VU0_VADD_XYZ_IP(&tmp_, 0, b_);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            CVEC_PUT(self->base.pos, ret_);
        }
        em->rot.y = self->base.rot.y + 3.1415927f;
        em->rot.y = Adjust_theta(em->rot.y);
        cEm00_GetPlMotion(em, 0x49, 0.0f, 0.0f);
        cCoreSave_addGameLevelPoint(&D_00569B70, 100);
        self->base.unk56A = 1;
        self->base.step++;
        /* fall through */
    case 1:
        func_002DB7A8();
        if (em != 0) {
            CVEC_ADD_TO(*self->base.pos, &em->vel);
        }
        func_00124EC0(self);
        if (moveMotion(self) != 0) {
            self->base.step++;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 2:
        cEm00_GetPlMotion(em, 0x4A, 0.0f, 0.0f);
        self->base.unk568 = 90;
        self->unk15B0 = 0;
        self->base.step++;
        self->stepCount = 0;
        self->unk15B8 = 0;
        /* fall through */
    case 3:
        func_002DB7A8();
        if (em != 0) {
            CVEC_ADD_TO(*self->base.pos, &em->vel);
        }
        if (self->base.unk568 != 0) {
            self->base.unk568--;
        }
        if (self->unk15B8 != 0) {
            self->unk15B8--;
        }
        self->unk15B0++;
        if (D_007474A0.padBtn & 0xF0) {
            switch (self->stepCount) {
            case 0:
            default:
                goal = 999;
                break;
            case 1:
                goal = 6;
                break;
            case 2:
                goal = 5;
                break;
            case 3:
                goal = 4;
                break;
            case 4:
                goal = 3;
                break;
            case 5:
                goal = 2;
                break;
            }
            if (self->unk15B0 < goal) {
                self->stepCount++;
            }
            if (goal < self->unk15B0) {
                self->stepCount--;
            }
            if (self->stepCount < 0) {
                self->stepCount = 0;
            }
            if (self->stepCount >= 5) {
                self->stepCount = 4;
            }
            self->unk15B0 = 0;
            self->unk15B8 = 10;
        } else if (self->unk15B8 <= 0) {
            self->unk15B8 = 5;
            self->stepCount--;
            if (self->stepCount < 0) {
                self->stepCount = 0;
            }
        }
        switch (self->stepCount) {
        case 0:
        default:
            self->base.speedRate = 0.7f;
            break;
        case 1:
            self->base.speedRate = 1.0f;
            break;
        case 2:
            self->base.speedRate = 1.3f;
            break;
        case 3:
            self->base.speedRate = 1.6f;
            break;
        case 4:
            self->base.speedRate = 2.0f;
            break;
        }
        SetMotionStep(self, self->base.speedRate);
        func_00124EC0(self);
        if (moveMotion(self) != 0 && self->base.unk568 <= 0) {
            self->base.step = 4;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 4:
        cEm00_GetPlMotion(em, 0x4B, 0.0f, 0.0f);
        self->base.unk56E = 15;
        self->base.step++;
        /* fall through */
    case 5:
        /* retail checks em here but adds the player's own velocity */
        if (self->base.unk56E != 0 && em != 0) {
            self->base.unk56E--;
            CVEC_ADD_TO(*self->base.pos, &self->base.vel);
        }
        func_00124EC0(self);
        if (moveMotion(self) != 0) {
            pl00_clearMotionCam(self, 0, 0);
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
}
