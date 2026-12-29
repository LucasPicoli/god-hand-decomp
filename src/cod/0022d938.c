/* sn-2.95.3-136 matched TU. */

/* cEm00_stepCircleFoe: an enemy that circles toward a goal vector while a second
 * enemy (foe) is in reach, turns to face it, and after a growl pulls back
 * (steps 0 to 3), then shuffles for a timed burst before ending (steps 4 to
 * 9). Every step runs the motion update at the bottom. */
#include "godhand/cEm00.h"
#include "godhand/motion.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/cObjBaseFn.h"

extern void cCollisionSolidManage_SetActive(void *a0, void *a1, int a2);
extern int moveMotion(void *a0);
extern void *Getplayer(void);
extern float Turn_dest(void *a0, void *a1, float f12, float f13);
extern float Adjust_theta(float f12);
extern void MtxInitRotY(void *a0, float f12);
extern int cCoreSave_getGameLevel(void *a0);
extern void func_00274FE8(void *a0);
extern unsigned char D_00462FC0[];
extern char D_00569B70[];

__attribute__((section(".text.cEm00_stepCircleFoe")))
void cEm00_stepCircleFoe(cEm00 *self)
{
    float b[0x1C] __attribute__((aligned(16)));
    cEm00 *foe;
    float one;
    int res;
    int ra;
    int rb;

    self->emFlags2 = self->emFlags2 | 4;
    foe = self->foe;
    cCollisionSolidManage_SetActive(D_00462FC0, self, 0);
    self->unk1720 = 300.0f;
    switch (self->step) {
    case 0: {
        float *v;
        float *d;
        float *q;
        float *p;
        float k;

        self->unk1864 = 0;
        res = EM_RES(self);
        func_002A8578(self, EM_RES_REC(res, 0x215C), EM_RES_REC(res, 0x2160), 3, 1.0f, 0, 0);
        p = (float *)self->pos;
        q = &self->unk580.x;
        VU0_SQC2_VF0(b, 0x10);
        CEM00_REGALLOC_NUDGE(self);
        VU0_LQC2(4, q, 0);
        VU0_LQC2(5, p, 0);
        VU0_VSUB_XYZ(4, 4, 5);
        VU0_SQC2(4, b, 0x10);
        v = b + 4;
        VU0_LQC2(4, v, 0);
        VU0_SQC2(4, b, 0);
        d = &self->unk590.x;
        if (d != b) {
            float t0, t1, t2;

            t0 = b[0];
            t1 = b[1];
            self->unk590.x = t0;
            *(volatile float *)&d[1] = t1;
            t2 = *(volatile float *)&b[2];
            d[2] = t2;
        }
        k = 0.04f;
        VU0_LQC2(4, self, 0x590);
        VU0_LOAD_SCALAR(5, k);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, self, 0x590);
        self->timerA = 0;
        self->step = self->step + 1;
    }
    case 1:
        self->hitFlash = 2.0f;
        if ((self->seqFlags & 4) != 0) {
            float *v;
            float *p;
            float k;

            cGameObj_SetTgtTurn(self, &self->unk580, self->speedRate * 0.5235988f);
            k = self->speedRate;
            v = b + 4;
            VU0_LQC2(4, &self->unk590, 0);
            VU0_SQC2(4, b, 0x10);
            VU0_LQC2(4, b, 0x10);
            VU0_LOAD_SCALAR(5, k);
            VU0_VMULX_XYZ(4, 4, 5);
            VU0_SQC2(4, b, 0x10);
            VU0_LQC2(4, v, 0);
            VU0_SQC2(4, b, 0);
            p = (float *)self->pos;
            VU0_VADD_XYZ_IP(p, 0, b);
            self->timerA = 1;
        } else if (self->timerA != 0 && foe != 0) {
            cGameObj_SetTgtTurn(self, foe->pos, self->speedRate * 0.5235988f);
        } else {
            cGameObj_SetTgtTurn(self, &self->unk580, self->speedRate * 0.5235988f);
        }
        if (moveMotion(self) != 0) {
            self->step = self->step + 1;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
        cObjBase_addNullSpeed((cObjBase *)self, one);
        break;
    case 2: {
        float *d = &self->unk580.x;
        float *p;
        float *v;
        float *w;
        float zero = 0.0f;
        float pi;
        float ang;

        {
            int rs = EM_RES(self);

            func_002A8578(self, EM_RES_REC(rs, 0x2164), EM_RES_REC(rs, 0x2168), 3, zero, 0, 0);
        }
        p = (float *)self->pos;
        if (d != p) {
            self->unk580.x = p[0];
            d[1] = p[1];
            d[2] = p[2];
        }
        if (foe != 0) {
            VU0_SQC2_VF0(b, 0x0);
            pi = 3.14159274f;
            ang = Turn_dest(self->pos, foe->pos, self->rot.y, pi);
            self->rot.y = self->rot.y + ang;
            self->rot.y = Adjust_theta(self->rot.y);
            foe->rot.y = Adjust_theta((foe->rot.y = self->rot.y + pi));
            v = b + 8;
            MtxInitRotY(v, self->rot.y);
            b[0] = -0.2658f;
            b[1] = zero;
            b[2] = 3.7202f;
            sceVu0ApplyMatrix(b, v, b);
            w = b + 0x18;
            VU0_LQC2(4, self->pos, 0);
            VU0_SQC2(4, b, 0x60);
            VU0_LQC2(4, b, 0x60);
            VU0_LQC2(5, b, 0);
            VU0_VADD_XYZ(4, 4, 5);
            VU0_SQC2(4, b, 0x60);
            CEM00_REGALLOC_NUDGE(self);
            VU0_LQC2(4, w, 0);
            VU0_SQC2(4, b, 0x10);
            if (d != b + 4) {
                self->unk580.x = b[4];
                d[1] = b[5];
                CEM00_REGALLOC_NUDGE(self);
                d[2] = b[6];
            }
        }
        self->step = self->step + 1;
    }
    case 3:
        self->hitFlash = 2.0f;
        if (moveMotion(self) != 0) {
            self->step = self->step + 1;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
        cObjBase_addNullSpeed((cObjBase *)self, one);
        break;
    case 4: {
        float ang = self->rot.y + 0.6981317f;

        self->rot.y = ang;
        self->rot.y = Adjust_theta(ang);
        res = EM_RES(self);
        func_002A8578(self, EM_RES_REC(res, 0x218C), EM_RES_REC(res, 0x2190), 0, 0.0f, 0, 0);
        self->step = self->step + 1;
    }
    case 5:
        cGameObj_SetTgtTurn(self, ((cEm00 *)Getplayer())->pos, self->speedRate * 0.19634955f);
        if (moveMotion(self) != 0) {
            self->step = self->step + 1;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
        cObjBase_addNullSpeed((cObjBase *)self, one);
        goto tail;
    case 6:
        res = EM_RES(self);
        func_002A8578(self, EM_RES_REC(res, 0x2174), EM_RES_REC(res, 0x2178), 0, 0.0f, 0, 0);
        self->timer = 60.0f;
        self->timer2 = 0.3f;
        self->timerA = 1;
        if (cCoreSave_getGameLevel(D_00569B70) == 5) {
            self->timer2 = 0.5f;
            self->timer = 45.0f;
        }
        self->step = self->step + 1;
    case 7:
        if (36.0f < self->playerDist && self->timerA != 0) {
            cGameObj_SetTgtTurn(self, ((cEm00 *)Getplayer())->pos, self->speedRate * 0.19634955f);
        } else {
            self->timerA = 0;
        }
        one = 1.0f;
        moveMotion(self);
        self->nullSpeed.z = self->timer2 * self->speedRate;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
        cObjBase_addNullSpeed((cObjBase *)self, one);
        self->timer = self->timer - self->speedRate;
        if (self->timer <= 0.0f) {
            self->step = 8;
        }
tail:
        if (foe != 0 && foe->mode != 0) {
            self->step = 8;
        }
        break;
    case 8: {
        float ang = self->rot.y + 0.5235988f;

        res = EM_RES(self);
        ra = EM_RES_REC(res, 0x2184);
        rb = EM_RES_REC(res, 0x2188);
        self->rot.y = ang;
        self->rot.y = Adjust_theta(ang);
        func_002A8578(self, ra, rb, 0, 0.0f, 0, 0);
        self->step = self->step + 1;
    }
    case 9:
        if (moveMotion(self) != 0) {
            func_00274FE8(self);
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
        cObjBase_addNullSpeed((cObjBase *)self, one);
        break;
    }
    if ((self->seqFlags & 1) != 0) {
        StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
        func_00260B30(self);
    }
}
