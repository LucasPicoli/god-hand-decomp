/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, fp_hazard_rules mtc1 */
#include "godhand/cEm00.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cDamageGive.h"
#include "godhand/cEmManage.h"
#include "godhand/motion.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/vu0.h"

extern int Obj0000_Get_Byte_17C3_NZ_2_276468(void *a0);
extern void InitRenderStruct_2A8608(cGameObj *a0, int a1, int a2, int a3, int t0, void *t1);
extern void func_00262750(void *a0, int a1);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);

#define EM_GRAB_TURN_RATE   0.19634955f     /* pi / 16 per frame, scaled by the speed rate */
#define EM_GRAB_FAR         99999.9f        /* posB before the first frame of the hold */
#define EM_GRAB_HOLD_TIME   5               /* frames of step 7 before the hold ends */
#define EM_GRAB_STILL_HITS  2               /* frames the player must stay within reach */

/* The grab of enemies 0x221 and 0x222: steps 0 to 3 turn toward the player
 * through the reach motions, step 4 starts the hold (0x221 also starts its
 * render effect), step 5 drags the hold along home scaled by the speed rate
 * until the player is hit, breaks free, or stays still for two frames, and
 * steps 6 and 7 play the release. Every step then starts the hit volume and,
 * on a motion end, latches timerC and sets emFlags 0x1000. */
__attribute__((section(".text.cEm00_moveGrab")))
void cEm00_moveGrab(cEm00 *self)
{
    unsigned char buf[0x20] __attribute__((aligned(16)));
    unsigned char *tmp;
    int sel;
    int b;
    float one;
    float rate;
    float reach;
    float dist;
    float *d;

    self->unk186A = 2;
    self->emFlags2 |= CEM00_FLAG2_ATTACKING;
    CheckSlotsShort2FEAndSetByte1864_262A10(self);
    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        self->home.z = 0.5f;
        self->home.w = 1.0f;
        self->home.x = 0.0f;
        self->home.y = 0.0f;
        if (self->emNo != 0x222) {
            StoreMotionParamsBoth_2609A8(self, 0x32, 10, 0x41, -1, 0);
        } else {
            StoreMotionParamsBoth_2609A8(self, 0x3C, 10, 0x41, -1, 0);
        }
        {
            int res = EM_RES(self);

            func_002A8578(self, EM_RES_REC(res, 0x1C50), EM_RES_REC(res, 0x1C54), 10, 0.0f, sel, 0);
        }
        self->timerC = 0;
        self->step = self->step + 1;
        cGameObj_SetTgtTurn((struct cGameObj *)self, Getplayer()->pos,
                            self->speedRate * EM_GRAB_TURN_RATE);
        if (moveMotion(self) != 0) {
            self->step = self->step + 1;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
        cObjBase_addNullSpeed((cObjBase *)self, one);
        break;
    case 2:
        self->unk1864 = 0;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        b = EM_RES(self);
        func_002A8578(self, EM_RES_REC(b, 0x1C58), EM_RES_REC(b, 0x1C5C), 2, 0.0f, sel, 0);
        self->step = self->step + 1;
    case 3:
        self->unk1865 = 2;
        self->unk17D4 = 4.0f;
    case 1:
        cGameObj_SetTgtTurn((struct cGameObj *)self, Getplayer()->pos,
                            self->speedRate * EM_GRAB_TURN_RATE);
        if (moveMotion(self) != 0) {
            self->step = self->step + 1;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
        cObjBase_addNullSpeed((cObjBase *)self, one);
        break;
    case 4:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        b = EM_RES(self);
        func_002A8578(self, EM_RES_REC(b, 0x1C60), EM_RES_REC(b, 0x1C64), 2, 0.0f, sel, 0);
        if (self->emNo == 0x221) {
            InitRenderStruct_2A8608((cGameObj *)self, 0x58, 0x38, 0, 2, 0);
        }
        self->posB.x = EM_GRAB_FAR;
        self->posB.y = EM_GRAB_FAR;
        self->posB.z = EM_GRAB_FAR;
        self->step = self->step + 1;
        self->timerB = 0;
    case 5:
        self->unk1865 = 2;
        self->unk17D4 = 4.0f;
        if (moveMotion(self) != 0) {
            self->timerA = self->timerA - 1;
            if (self->timerA <= 0) {
                self->step = 6;
                break;
            }
        }
        rate = self->speedRate;
        tmp = buf + 0x10;
        VU0_LQC2(4, &self->home, 0x0);
        VU0_SQC2(4, buf, 0x10);
        VU0_LQC2(4, buf, 0x10);
        VU0_LOAD_SCALAR(5, rate);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, buf, 0x10);
        VU0_LQC2(4, tmp, 0x0);
        VU0_SQC2(4, buf, 0x0);
        d = (float *)&self->nullSpeed;
        if (d != (float *)buf) {
            float x = ((float *)buf)[0];
            float y = ((float *)buf)[1];
            float z;

            /* volatile on the middle store and the last read: retail's order */
            d[0] = x;
            *(volatile float *)(d + 1) = y;
            z = *(volatile float *)((float *)buf + 2);
            d[2] = z;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
        cObjBase_addNullSpeed((cObjBase *)self, one);
        if (self->give[0].give->attacker != 0) {
            self->step = 6;
        }
        if (self->unk1864 != 0) {
            self->step = 6;
        }
        if (cEmManage_CkPlSorry(&D_005864F0) != 0 || cEmManage_CkPlCatched(&D_005864F0) != 0) {
            self->step = 6;
        }
        dist = capVu0MagnitudeSqXZ(&self->posB.x, &self->posA.x);
        reach = self->home.z * 0.5f;
        if (dist < reach * reach) {
            self->timerB = self->timerB + 1;
            if (self->timerB >= EM_GRAB_STILL_HITS) {
                self->step = 6;
            }
        } else {
            self->timerB = 0;
        }
        {
            float *dst = (float *)&self->posB;
            float *src = (float *)&self->posA;

            if (dst != src) {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
            }
        }
        func_00262750(self, 1);
        break;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        StoreMotionParamsBoth_2609A8(self, 0x28, 10, 0x3E, -1, 0);
        {
            int res = EM_RES(self);

            func_002A8578(self, EM_RES_REC(res, 0x1C68), EM_RES_REC(res, 0x1C6C), 2, 0.0f, sel, 0);
        }
        self->timerA = EM_GRAB_HOLD_TIME;
        self->step = self->step + 1;
    case 7:
        if (moveMotion(self) != 0) {
            func_002705D8(self);
            return;
        }
        break;
    }
    func_00260B30(self);
    if (self->seqFlags & 3) {
        self->unk16F8 = 10;
        self->timerC = 1;
        self->emFlags = self->emFlags | 0x1000;
    }
    if (self->timerC != 0) {
        self->emFlags2 = self->emFlags2 & ~CEM00_FLAG2_ATTACKING;
    }
}
