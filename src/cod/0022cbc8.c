/* sn-2.95.3-136 matched TU. */
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cGameObj.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

#define PAIR_TURN_RATE  0.19634955f     /* pi/16, turn per frame at speed rate 1 */

/* A paired enemy's joint attack, one step of the step byte per call (jump table D_00438CF0). The
 * partner is the other enemy of D_005864F0.unk560: entry 1 for enemy 0x214, else entry 0. Every
 * call sets emFlags2 with 0x4 (0x22CC00); step 11 goes to 12 once unk5A2 of the manager is set.
 * 0: starts the motion and a sound, sets a timer of 150 and runs on into 1.
 * 1: turns and moves toward unk580, going on to 2 within 1 of it; without a partner, or when the
 *    timer runs out, clears the manager's bytes and calls func_002705D8.
 * 2: starts the waiting motion, marks this side in unk5A3, sets 90 frames and runs on into 3.
 * 3: faces the partner until unk5A0 is set; gives up as step 1 does.
 * 4: sets a wait of 16 frames on game level 5, else 45, and runs on into 5.
 * 5: faces the partner; gives up without one, else goes on when the wait ends.
 * 6: starts a motion, takes the way to a point beside the partner into home, and runs on into 7.
 * 7: moves a tenth of home, times the speed rate, each frame, and calls func_002705D8 when the
 *    motion ends. Goes on once unk5A1 is set; until then marks this side in unk5A4 at each
 *    motion end.
 * 8: starts a motion, puts itself on the partner and runs on into 9.
 * 9: goes on when the motion ends; while flag is clear, drops back to mode 1, phase 3.
 * 10: starts a motion, sets the rate factor to 1 and a delay of 30, and runs on into 11.
 * 11: plays at the partner's speed rate times the factor, which grows to 2; starts an effect
 *    when the delay ends; drops back as step 9 does.
 * 12: takes the manager's unk59C as yaw, starts a motion, sets home to a push of 1 (2 on game
 *    level 5) toward the player and runs on into 13.
 * 13: while seqFlags bit 0x10 is set, turns by 0.3 of the angle left and moves by home, both
 *    scaled by the speed rate; goes on when the motion ends; at each motion end goes to 16 if
 *    unk1864 is set, and otherwise clears it.
 * 14: starts a motion with a wait of 25 and runs on into 15.
 * 15: turns and moves as 13; goes to 16 when the wait ends, unk1864 is set or func_00275888
 *    finds the line ahead blocked.
 * 16: starts the last motion and runs on into 17.
 * 17: calls func_002705D8 when the motion ends.
 * In every case seqFlags bit 0x20 turns the enemy's collision off. The casts to cGameObj, cObj and
 * cObjBase are there because cEm00 starts with those classes' fields. */
__attribute__((section(".text.func_0022CBC8")))
void func_0022CBC8(cEm00 *self)
{
    cVec v;
    float mtx[16];
    CVEC_TEMPS;
    cVec t;
    cEm00 *mate;
    int flag;

    CVEC_ZERO(v);
    flag = 0;
    self->emFlags2 |= 4;
    /* The manager lists cEmActor, the part of cEm00 it reads; this uses cEm00's fields. */
    if (self->emNo == 0x214)
        mate = (cEm00 *)D_005864F0.unk560[1];
    else
        mate = (cEm00 *)D_005864F0.unk560[0];
    if (mate != 0) {
        /* Set in two arms (movn, 0x22CC58); as flag = the test, 860 instructions for 859. */
        if (mate->mode == 0 && mate->phase == 0x3B)
            flag = 1;
        else
            flag = 0;
    }
    CheckSlotsShort2FEAndSetByte1864_262A10(self);
    if (self->step == 11 && D_005864F0.unk5A2 != 0)
        self->step = 12;

    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        {
            int recA, recB;

            EM_MOTION_PAIR(self, recA, recB, 0x10C0, 0x10C8);
            func_002A8578(self, recA, recB, 10, 0.0f, 0, 0);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 10,
                           (struct cObj *)self, 0, 0, 0, 0);
        self->timer = 150.0f;
        self->step++;
    case 1:
        cGameObj_SetTgtTurn((cGameObj *)self, &self->unk580, self->speedRate * PAIR_TURN_RATE);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (capVu0MagnitudeSqXZ(&self->unk580.x, &self->pos->x) < 1.0f)
            self->step++;
        self->timer -= self->speedRate;
        if (mate == 0 || self->timer <= 0.0f) {
            Obj293_ClearBytes_5A0_5A3(&D_005864F0);
            func_002705D8(self);
        }
        break;
    case 2:
        {
            int p = EM_RES(self);
            int rec = EM_RES_REC(p, 0x1A98);

            func_002A8578(self, rec, rec, 10, 0.0f, 0, 0);
        }
        if (self->emNo == 0x214)
            Obj293_OrByte_5A3(&D_005864F0, 1);
        else
            Obj293_OrByte_5A3(&D_005864F0, 2);
        self->timer = 90.0f;
        self->step++;
    case 3:
        if (mate != 0)
            cGameObj_SetTgtTurn((cGameObj *)self, mate->pos, self->speedRate * PAIR_TURN_RATE);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        self->timer -= self->speedRate;
        if (mate == 0 || self->timer <= 0.0f) {
            Obj293_ClearBytes_5A0_5A3(&D_005864F0);
            func_002705D8(self);
        } else if (D_005864F0.unk5A0 != 0) {
            self->step++;
        }
        break;
    case 4:
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            self->timer = 16.0f;
        else
            self->timer = 45.0f;
        self->step++;
    case 5:
        if (mate != 0)
            cGameObj_SetTgtTurn((cGameObj *)self, mate->pos, self->speedRate * PAIR_TURN_RATE);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (mate == 0) {
            Obj293_ClearBytes_5A0_5A3(&D_005864F0);
            func_002705D8(self);
        } else {
            self->timer -= self->speedRate;
            if (self->timer <= 0.0f)
                self->step++;
        }
        break;
    case 6:
        {
            int recA, recB;

            EM_MOTION_PAIR(self, recA, recB, 0x1AA8, 0x1AAC);
            func_002A8578(self, recA, recB, 3, 0.0f, 0, 0);
        }
        self->unk590.x = 0.0f;
        self->unk590.y = 0.0f;
        self->unk590.z = 0.0f;
        if (mate != 0) {
            MtxInitRotY(mtx, mate->rot.y);
            v.x = self->scale.x * 0.0902f;
            v.y = 0.0f;
            v.z = self->scale.z * 1.8281f;
            cVec_applyMatrix(&v, mtx);
            {
                /* operator+ read back through a pointer (0x22D05C); with CVEC_INIT_ADD here and in
                 * step 8, 861 instructions for 859. */
                cVec *tp = &tmp_;

                CVEC_COPY(tmp_, mate->pos);
                CVEC_ADD_TO(tmp_, &v);
                CVEC_COPY(ret_, tp);
            }
            CVEC_FROM_RET(v);
            CVEC_SUB(&v, self->pos);
            cVec_copy3(&self->unk590, &ret_);
            self->unk590.y = 0.0f;
            self->rot.y = Adjust_theta(self->rot.y);
        }
        self->step++;
    case 7:
        CVEC_INIT_MUL_S_BOUND(tmp_, t, &self->unk590, 0.1f);
        CVEC_INIT_MUL_S_BOUND(ret_, t, &tmp_, self->speedRate);
        CVEC_FROM_RET(v);
        CVEC_ADD_TO(*self->pos, &v);
        VU0_VSUB_XYZ_IP(&self->unk590, 0, &v);
        if (moveMotion(self) != 0)
            func_002705D8(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (D_005864F0.unk5A1 != 0) {
            self->unk617 = 1;
            self->step++;
        } else if (self->seqFlags & GAMEOBJ_MOTION_END) {
            if (self->emNo == 0x214)
                Obj293_OrByte_5A4(&D_005864F0, 1);
            else
                Obj293_OrByte_5A4(&D_005864F0, 2);
        }
        break;
    case 8:
        {
            int recA, recB;

            EM_MOTION_PAIR(self, recA, recB, 0x1AB8, 0x1ABC);
            func_002A8578(self, recA, recB, 0, 0.0f, 0, 0);
        }
        if (mate != 0) {
            MtxInitRotY(mtx, mate->rot.y);
            v.x = self->scale.x * 0.0f;
            v.y = 0.0f;
            v.z = self->scale.z * 0.0f;
            cVec_applyMatrix(&v, mtx);
            {
                cVec *tp = &tmp_;

                CVEC_COPY(tmp_, mate->pos);
                CVEC_ADD_TO(tmp_, &v);
                CVEC_COPY(ret_, tp);
            }
            CVEC_ASSIGN_ARG(*self->pos, ret_);
            self->rot.y = Adjust_theta(self->rot.y);
        }
        self->step++;
    case 9:
        if (moveMotion(self) != 0)
            self->step++;
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (self->seqFlags & GAMEOBJ_MOTION_END) {
            StoreMotionParamsBoth_2609A8(self, 30, 0, 0x3E, -1, 0);
            func_00260B30(self);
        }
        self->unk617 = 1;
        if (flag == 0)
            cEm00_setState(self, 1, 3, 1);
        break;
    case 10:
        {
            int recA, recB;

            EM_MOTION_PAIR(self, recA, recB, 0x1AC8, 0x1ACC);
            func_002A8578(self, recA, recB, 0, 0.0f, 0, 0);
        }
        self->timer2 = 1.0f;
        self->timer3 = 30.0f;
        self->step++;
    case 11:
        self->timer2 += self->speedRate * 0.02f;
        if (self->timer2 > 2.0f)
            self->timer2 = 2.0f;
        SetMotionStep(self, mate->speedRate * self->timer2);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (self->timer3 > 0.0f) {
            self->timer3 -= self->speedRate;
            if (self->timer3 <= 0.0f)
                InitRenderStruct_2A8608((cGameObj *)self, 0x58, 0x28, 0, 0, 0);
        }
        if (self->seqFlags & GAMEOBJ_MOTION_END) {
            StoreMotionParamsBoth_2609A8(self, 40, 0, 0x3E, -1, 0);
            func_00260B30(self);
        }
        self->unk617 = 1;
        if (flag == 0)
            cEm00_setState(self, 1, 3, 1);
        break;
    case 12:
        self->rot.y = D_005864F0.unk59C;
        {
            int recA, recB;

            EM_MOTION_PAIR(self, recA, recB, 0x1AD8, 0x1ADC);
            func_002A8578(self, recA, recB, 0, 0.0f, 0, 0);
        }
        {
            /* A guess. With &self->pos->x in the call, 3 words differ (of 859): retail loads pos
             * before it calls Getplayer (0x22D4F0). */
            float *from = &self->pos->x;

            self->timer = Turn_dest(from, self->rot.y, &Getplayer()->pos->x, 0.7853982f);
        }
        {
            /* A local, so that the matrix's address is formed after the call (0x22D520); with
             * the call as the argument, 860 instructions for 859. */
            float yaw = Adjust_theta(self->rot.y + self->timer);

            MtxInitRotY(mtx, yaw);
        }
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.5f;           /* stored and then overwritten in every case (0x22D540) */
        /* One block per level (table D_00438D40), though four give the same push. */
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        case 1:
        default:
            v.z = 1.0f;
            break;
        case 2:
            v.z = 1.0f;
            break;
        case 3:
            v.z = 1.0f;
            break;
        case 4:
            v.z = 1.0f;
            break;
        case 5:
            v.z = 2.0f;
            break;
        }
        {
            cVec *t_ = &tmp_;

            CVEC_COPY(tmp_, &v);
            cVec_applyMatrix(t_, mtx);
            CVEC_COPY(ret_, t_);
        }
        cVec_copy3(&self->unk590, &ret_);
        self->step++;
    case 13:
        if (self->seqFlags & 0x10) {
            float k = self->speedRate;
            float d = self->timer * 0.3f * k;
            /* tp is formed first (0x22D624, 0x22D788) and the product is copied through it. With
             * &tmp_ in its place here and in step 15, 38 words differ (of 859); with
             * CVEC_COPY(ret_, tp), 6. */
            cVec *tp = &tmp_;

            self->rot.y += d;
            self->timer -= d;
            CVEC_COPY(tmp_, &self->unk590);
            CVEC_MUL_SCALAR(tmp_, k);
            VU0_LQC2_SQC2_MEM(4, &ret_, tp);
            CVEC_ADD_TO(*self->pos, &ret_);
        }
        if (moveMotion(self) != 0)
            self->step++;
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (self->seqFlags & GAMEOBJ_MOTION_END) {
            StoreMotionParamsBoth_2609A8(self, 40, 0, 0x3E, -1, 0);
            func_00260B30(self);
            if (self->unk1864 != 0)
                self->step = 16;
        } else {
            self->unk1864 = 0;
        }
        break;
    case 14:
        self->unk1864 = 0;
        {
            int recA, recB;

            EM_MOTION_PAIR(self, recA, recB, 0x1AE0, 0x1AE4);
            func_002A8578(self, recA, recB, 0, 0.0f, 0, 0);
        }
        self->timer2 = 25.0f;
        self->step++;
    case 15:
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        {
            float k = self->speedRate;
            float d = self->timer * 0.3f * k;
            cVec *tp = &tmp_;

            self->rot.y += d;
            self->timer -= d;
            CVEC_COPY(tmp_, &self->unk590);
            CVEC_MUL_SCALAR(tmp_, k);
            VU0_LQC2_SQC2_MEM(4, &ret_, tp);
            CVEC_ADD_TO(*self->pos, &ret_);
        }
        self->timer2 -= self->speedRate;
        if (self->timer2 <= 0.0f)
            self->step = 16;
        if (self->unk1864 != 0)
            self->step = 16;
        if (self->seqFlags & GAMEOBJ_MOTION_END) {
            StoreMotionParamsBoth_2609A8(self, 40, 0, 0x3E, -1, 0);
            func_00260B30(self);
        }
        if (func_00275888((cGameObj *)self, 2.5f) != 0)
            self->step = 16;
        break;
    case 16:
        {
            int recA, recB;

            EM_MOTION_PAIR(self, recA, recB, 0x1AE8, 0x1AEC);
            func_002A8578(self, recA, recB, 3, 0.0f, 0, 0);
        }
        self->step++;
    case 17:
        if (moveMotion(self) != 0)
            func_002705D8(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        break;
    }
    if (self->seqFlags & 0x20)
        cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
}

