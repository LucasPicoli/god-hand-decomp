/* sn-2.95.3-136 matched TU. */
/* SN C++: the retreat shared at 0x116F3C comes from the inline helpers below. */

extern "C" {

#include "godhand/pl00.h"
#include "godhand/player.h"
#include "godhand/angle.h"
#include "godhand/gameWork.h"
#include "godhand/cEmManage.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/capVu0.h"
#include "godhand/motion.h"
#include "godhand/rand.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/cCamera.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/pl00Fn.h"
#include "godhand/pl00Step.h"

/* The retreat steps as inline helpers (our guess), so that the copies in steps 1 and 3 come from
 * the same source lines and gcc merges them: retail shares step 1's retreat with step 3's
 * (0x116F3C). */

/* *v = *v at length 1 (cVec_unitOf into the return slot tmp, then operator= through ret). */
static __inline__ void catchNormalize(cVec *v, cVec *ret, cVec *tmp)
{
    cVec_unitOf(tmp, v);
    VU0_LQC2_SQC2_MEM(4, ret, tmp);
    CVEC_ASSIGN_VEC(*v, *ret);
}

static __inline__ void catchScale(cVec *v, float s)
{
    CVEC_MUL_SCALAR(*v, s);
}

static __inline__ void catchRetreat(cVec *pos, const cVec *v)
{
    VU0_VSUB_XYZ_IP(pos, 0, v);
}

/* The player's catch hold. Every frame it holds off other hits and marks the enemy manager.
 * Step 0 picks one of two variants at random and starts it; step 1 plays it and, when the motion
 * ends, goes to step 4 with nothing held, drops to state 0 if the held object is more than 4 away
 * in XZ, and else goes to step 2. Steps 2 and 3 are the hold: 90 frames, in which presses of
 * padBtn 0xF0 timed against the current level raise or lower the speed, 1.25 to 3. While it
 * holds, steps 1 and 3 keep the two apart. Steps 4 and 5 play the release and go to state 0. */
__attribute__((section(".text.func_00116A88")))
void func_00116A88(pl00 *self)
{
    self->base.objFlags |= 0x10000;
    self->base.hitFlash = 5.0f;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    cEmManage_SetSlotWait(&D_005864F0, 2);
    self->unk15F4 |= 0x80000;

    switch (self->base.step) {
    case 0:
        CallWithAndClearField698_12AC28(self);
        func_0012B928(self);
        pl00_clearMotionCam(self, 1, 0);
        self->comboSlot = 0;
        self->comboSet = 0;
        self->base.stepArg = irand() & 1;
        if (self->base.stepArg) {
            /* (int): g++ warns on a float passed as int */
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, (int)(self->unk600 * 3.0f), 4,
                                                             0x2C, 0, 10);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(
                /* (int): as above */
                self, (int)(self->unk600 * 20.0f), 4, 0x1D, 0, 10);
            func_002A8578(self, COBJ_PACK_ENTRY(&self->base, 0x69C),
                          COBJ_PACK_ENTRY(&self->base, 0x6A0), 3, 0.0f, 0, 0);
        } else {
            /* (int): as above */
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, (int)(self->unk600 * 3.0f), 4,
                                                             0x2C, 0, 10);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(
                /* (int): as above */
                self, (int)(self->unk600 * 20.0f), 4, 0x1D, 0, 10);
            func_002A8578(self, COBJ_PACK_ENTRY(&self->base, 0x800),
                          COBJ_PACK_ENTRY(&self->base, 0x804), 3, 0.0f, 0, 0);
        }
        self->unk1684 = 0;
        self->base.step++;
        self->unk15B8 = 0;
        /* falls through */
    case 1:
        func_002DB7A8();
        if (self->held != 0) {
            self->unk648 = 0x1E;
        }
        InvokeVirtualAtField214AndForward_124E68(self, 0.3926991f);
        if (D_007474A0.padBtn & 0xF0) {
            self->unk15B8++;
        }
        if (moveMotion(self)) {
            if (self->held == 0) {
                self->base.step = 4;
            } else {
                /* a local: retail reads pos before the held object's getPos (0x116D10) */
                cVec *from = self->base.pos;

                if (16.0f < capVu0MagnitudeSqXZ(&from->x, &cGameObj_vGetPos(self->held)->x)) {
                    self->base.mode = 0;
                    self->base.phase = 0;
                    self->base.step = 0;
                    self->base.stepArg = 0;
                } else {
                    self->base.step = 2;
                }
            }
        }
        if (self->held != 0) {
            cVec v;
            CVEC_TEMPS;
            float len;

            CVEC_ZERO(v);
            CVEC_SET_SUB_Z(v, cGameObj_vGetPos(self->held), self->base.pos);
            v.y = 0.0f;
            len = __builtin_sqrtf(capVu0LengthSq(&v));
            if (len < 4.0f) {
                float moveInOver;      /* move in while farther than this */
                float moveOutUnder;    /* move out while nearer than this */

                if (self->base.stepArg) {
                    moveOutUnder = 1.1f;
                    moveInOver = 0.9f;
                } else {
                    moveOutUnder = 1.3f;
                    moveInOver = 1.1f;
                }
                if (moveInOver < len) {
                    CVEC_SET_UNIT(v, &v);
                    CVEC_MUL_SCALAR(v, 0.1f);
                    CVEC_ADD_TO(*self->base.pos, &v);
                }
                if (len < moveOutUnder) {
                    catchNormalize(&v, &ret_, &tmp_);
                    catchScale(&v, 0.05f);
                    catchRetreat(self->base.pos, &v);
                }
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 2:
        {
            int motA;
            int motB;

            if (self->base.stepArg) {
                motA = COBJ_PACK_ENTRY(&self->base, 0x6A4);
                motB = COBJ_PACK_ENTRY(&self->base, 0x6A8);
            } else {
                motA = COBJ_PACK_ENTRY(&self->base, 0x808);
                motB = COBJ_PACK_ENTRY(&self->base, 0x80C);
            }
            func_002A8578(self, motA, motB, 3, 0.0f, 0, 0);
        }
        self->base.unk568 = 90;
        self->unk15B0 = 0;
        self->stepCount = 0;
        self->unk15B8 = 0;
        if (self->held != 0) {
            cVec *from = self->base.pos;    /* as above (0x116FA4) */

            if (capVu0MagnitudeSqXZ(&from->x, &cGameObj_vGetPos(self->held)->x) < 6.25f) {
                self->held->rot.y = self->base.rot.y + 3.1415927f;
                self->held->rot.y = Adjust_theta(self->held->rot.y);
            }
        }
        self->base.step++;
        /* falls through */
    case 3:
        func_002DB7A8();
        if (self->held != 0) {
            self->unk648 = 0x1E;
        }
        InvokeVirtualAtField214AndForward_124E68(self, 0.3926991f);
        if (self->unk15B8 != 0) {
            self->unk15B8--;
        }
        self->unk15B0++;
        if (D_007474A0.padBtn & 0xF0) {
            int beat;

            /* frames between presses that keep the current speed */
            switch (self->stepCount) {
            case 0:
            default:
                beat = 9;
                break;
            case 1:
                beat = 8;
                break;
            case 2:
                beat = 7;
                break;
            case 3:
                beat = 6;
                break;
            case 4:
                beat = 5;
                break;
            case 5:
                beat = 4;
                break;
            case 6:
                beat = 3;
                break;
            case 7:
                beat = 2;
                break;
            }
            if (self->unk15B0 < beat) {
                self->stepCount++;
            }
            if (beat < self->unk15B0) {
                self->stepCount--;
            }
            if (self->stepCount < 0) {
                self->stepCount = 0;
            }
            if (self->stepCount >= 8) {
                self->stepCount = 7;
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
            self->base.speedRate = 1.25f;
            break;
        case 1:
            self->base.speedRate = 1.5f;
            break;
        case 2:
            self->base.speedRate = 1.75f;
            break;
        case 3:
            self->base.speedRate = 2.0f;
            break;
        case 4:
            self->base.speedRate = 2.25f;
            break;
        case 5:
            self->base.speedRate = 2.5f;
            break;
        case 6:
            self->base.speedRate = 2.75f;
            break;
        case 7:
            self->base.speedRate = 3.0f;
            break;
        }
        SetMotionStep(self, self->base.speedRate);
        func_00124EC0(self);
        moveMotion(self);
        if (self->base.unk568 == 0 || --self->base.unk568 <= 0) {
            self->base.step++;
        }
        if (self->held != 0) {
            cVec v;
            CVEC_TEMPS;
            float len;

            CVEC_ZERO(v);
            CVEC_SET_SUB_Z(v, cGameObj_vGetPos(self->held), self->base.pos);
            v.y = 0.0f;
            len = __builtin_sqrtf(capVu0LengthSq(&v));
            if (len < 2.5f) {
                if (1.0f < len) {
                    CVEC_SET_UNIT(v, &v);
                    CVEC_MUL_SCALAR(v, 0.05f);
                    CVEC_ADD_TO(*self->base.pos, &v);
                }
                if (len < 0.8f) {
                    catchNormalize(&v, &ret_, &tmp_);
                    catchScale(&v, 0.05f);
                    catchRetreat(self->base.pos, &v);
                }
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 4:
        {
            int motA;
            int motB;

            if (self->base.stepArg) {
                motA = COBJ_PACK_ENTRY(&self->base, 0x6AC);
                motB = COBJ_PACK_ENTRY(&self->base, 0x6B0);
            } else {
                motA = COBJ_PACK_ENTRY(&self->base, 0x810);
                motB = COBJ_PACK_ENTRY(&self->base, 0x814);
            }
            func_002A8578(self, motA, motB, 3, 0.0f, 0, 0);
        }
        self->base.step++;
        /* falls through */
    case 5:
        func_00124EC0(self);
        if (moveMotion(self)) {
            pl00_clearMotionCam(self, 1, 0);
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    func_0010A438(self);
    if (func_00123938(self, 1)) {
        pl00_clearMotionCam(self, 0, 0);
    } else if (self->base.seqFlags & 0x100) {
        cEmManage_SetSpeedRate(&D_005864F0, 0.05f);
    }
}

}
