/* sn-2.95.3-136 matched TU. */

/* cEm00_stepFollowFoe: the other half of cEm00_stepCircleFoe's pair: the enemy that
 * follows a foe, keeps its position glued to the foe in the later steps and
 * ends at step 8 when the foe's mode changes. */
#include "godhand/cEm00.h"
#include "godhand/motion.h"
#include "godhand/vu0.h"

extern void cCollisionSolidManage_SetActive(void *a0, void *a1, int a2);
extern int moveMotion(void *a0);
extern float Adjust_theta(float f12);
extern void MtxInitRotY(void *a0, float f12);
extern void sceVu0ApplyMatrix(void *a0, void *a1, void *a2);
extern void cObjBase_addNullSpeed_Rotation(void *a0, float f);
extern void cObjBase_addNullSpeed(void *a0, float f);
extern int cCoreSave_getGameLevel(void *a0);
extern void func_00274FE8(void *a0);
extern unsigned char D_00462FC0[];
extern char D_00569B70[];

__attribute__((section(".text.cEm00_stepFollowFoe")))
void cEm00_stepFollowFoe(cEm00 *self)
{
    float b[0x1C] __attribute__((aligned(16)));
    cEm00 *foe;
    float k;
    float one;
    float zero;
    float ang;
    int res;
    int ra;
    int rb;
    int next;

    foe = self->foe;
    VU0_SQC2_VF0(b, 0x0);
    self->emFlags2 = self->emFlags2 | 4;
    cCollisionSolidManage_SetActive(D_00462FC0, self, 0);
    self->unk1720 = 300.0f;
    switch (self->step) {
    case 0: {
        float *w;
        float *d;
        float *q;
        float *p;
        float *src;

        self->unk1864 = 0;
        res = EM_RES(self);
        func_002A8578(self, EM_RES_REC(res, 0x215C), EM_RES_REC(res, 0x2160), 3, 0.0f, 0, 0);
        src = b + 4;
        p = (float *)self->pos;
        q = &self->unk580.x;
        VU0_SQC2_VF0(b, 0x20);
        CEM00_REGALLOC_NUDGE(self);
        VU0_LQC2(4, q, 0);
        VU0_LQC2(5, p, 0);
        VU0_VSUB_XYZ(4, 4, 5);
        VU0_SQC2(4, b, 0x20);
        w = b + 8;
        VU0_LQC2(4, w, 0);
        VU0_SQC2(4, b, 0x10);
        d = &self->unk590.x;
        if (d != src) {
            float t0, t1, t2;

            t0 = b[4];
            t1 = b[5];
            self->unk590.x = t0;
            *(volatile float *)&d[1] = t1;
            t2 = *(volatile float *)&b[6];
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
            float *w;

            cGameObj_SetTgtTurn(self, &self->unk580, self->speedRate * 0.5235988f);
            k = self->speedRate;
            v = b + 8;
            VU0_LQC2(4, &self->unk590, 0);
            VU0_SQC2(4, b, 0x20);
            VU0_LQC2(4, b, 0x20);
            VU0_LOAD_SCALAR(5, k);
            VU0_VMULX_XYZ(4, 4, 5);
            VU0_SQC2(4, b, 0x20);
            VU0_LQC2(4, v, 0);
            VU0_SQC2(4, b, 0x10);
            p = (float *)self->pos;
            w = b + 4;
            VU0_VADD_XYZ_IP(p, 0, w);
            self->timerA = 1;
        } else if (self->timerA != 0 && foe != 0) {
            cGameObj_SetTgtTurn(self, foe->pos, self->speedRate * 0.5235988f);
        } else {
            cGameObj_SetTgtTurn(self, &self->unk580, self->speedRate * 0.5235988f);
        }
        if (moveMotion(self) != 0) {
            next = self->step + 1;
        } else {
            goto tail;
        }
        self->step = next;
        goto tail;
    case 2: {
        float *d;
        float *p;
        float *v;
        float *q;
        float *m;

        {
            int rs = EM_RES(self);

            zero = 0.0f;
            func_002A8578(self, EM_RES_REC(rs, 0x216C), EM_RES_REC(rs, 0x2170), 3, zero, 0, 0);
        }
        self->unk590.x = zero;
        self->unk590.y = zero;
        self->unk590.z = zero;
        if (foe != 0) {
            m = b + 0xC;
            MtxInitRotY(m, self->rot.y);
            b[0] = -0.2658f;
            b[1] = zero;
            b[2] = 3.7202f;
            sceVu0ApplyMatrix(b, m, b);
            p = (float *)self->pos;
            VU0_LQC2(4, b, 0);
            VU0_LQC2(5, p, 0);
            VU0_VADD_XYZ(4, 4, 5);
            VU0_SQC2(4, b, 0);
            CEM00_REGALLOC_NUDGE(self);
            q = (float *)foe->pos;
            v = b + 4;
            VU0_SQC2_VF0(b, 0x20);
            VU0_LQC2(4, q, 0);
            VU0_LQC2(5, b, 0);
            VU0_VSUB_XYZ(4, 4, 5);
            VU0_SQC2(4, b, 0x20);
            {
                float *u = b + 8;

                VU0_LQC2(4, u, 0);
            }
            VU0_SQC2(4, b, 0x10);
            d = &self->unk590.x;
            if (d != v) {
                float t0, t1, t2;

                t0 = b[4];
                t1 = b[5];
                self->unk590.x = t0;
                *(volatile float *)&d[1] = t1;
                t2 = *(volatile float *)&b[6];
                d[2] = t2;
            }
        }
        self->step = self->step + 1;
    }
    case 3:
        self->hitFlash = 2.0f;
        if ((self->seqFlags & 4) != 0) {
            float *v1;
            float *v2;
            float *p;

            k = 0.1f;
            v1 = b + 0xC;
            VU0_LQC2(4, &self->unk590, 0);
            VU0_SQC2(4, b, 0x30);
            VU0_LQC2(4, b, 0x30);
            VU0_LOAD_SCALAR(5, k);
            VU0_VMULX_XYZ(4, 4, 5);
            VU0_SQC2(4, b, 0x30);
            VU0_LQC2(4, v1, 0);
            VU0_SQC2(4, b, 0x20);
            k = self->speedRate;
            v2 = b + 8;
            VU0_LQC2(4, v2, 0);
            VU0_SQC2(4, b, 0x30);
            VU0_LQC2(4, b, 0x30);
            VU0_LOAD_SCALAR(5, k);
            VU0_VMULX_XYZ(4, 4, 5);
            VU0_SQC2(4, b, 0x30);
            VU0_LQC2(4, v1, 0);
            VU0_SQC2(4, b, 0x10);
            v2 = b + 4;
            if (b != v2) {
                float t0, t1, t2;

                t0 = b[4];
                t1 = b[5];
                t2 = b[6];
                b[0] = t0;
                b[1] = t1;
                b[2] = t2;
            }
            p = (float *)self->pos;
            VU0_LQC2(4, p, 0);
            VU0_LQC2(5, b, 0);
            VU0_VADD_XYZ(4, 4, 5);
            VU0_SQC2(4, p, 0);
            VU0_LQC2(4, self, 0x590);
            VU0_LQC2(5, b, 0);
            VU0_VSUB_XYZ(4, 4, 5);
            VU0_SQC2(4, self, 0x590);
        }
        if (moveMotion(self) != 0) {
            if (foe != 0) {
                cVec_copy3(self->pos, foe->pos);
            }
            next = self->step + 1;
            self->step = next;
        }
        goto tail;
    case 4:
        res = EM_RES(self);
        func_002A8578(self, EM_RES_REC(res, 0x2194), EM_RES_REC(res, 0x2198), 0, 0.0f, 0, 0);
        self->step = self->step + 1;
    case 5:
        if (foe != 0) {
            cVec_copy3(self->pos, foe->pos);
            self->rot.y = foe->rot.y;
        }
        if (moveMotion(self) != 0) {
            self->step = self->step + 1;
        }
        if (foe != 0 && foe->mode != 0) {
            self->step = 8;
        }
tail:
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation(self, one);
        cObjBase_addNullSpeed(self, one);
        break;
    case 6:
        res = EM_RES(self);
        func_002A8578(self, EM_RES_REC(res, 0x217C), EM_RES_REC(res, 0x2180), 0, 0.0f, 0, 0);
        self->timer = 60.0f;
        if (cCoreSave_getGameLevel(D_00569B70) == 5) {
            self->timer = 45.0f;
        }
        self->step = self->step + 1;
    case 7:
        if (foe != 0) {
            cVec_copy3(self->pos, foe->pos);
            self->rot.y = foe->rot.y;
        }
        one = 1.0f;
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation(self, one);
        cObjBase_addNullSpeed(self, one);
        self->timer = self->timer - self->speedRate;
        if (self->timer <= 0.0f) {
            self->step = 8;
        }
        if (foe != 0 && foe->mode != 0) {
            self->step = 8;
        }
        break;
    case 8:
        ang = self->rot.y + -0.5235988f;
        res = EM_RES(self);
        ra = EM_RES_REC(res, 0x2184);
        rb = EM_RES_REC(res, 0x2188);
        self->rot.y = ang;
        self->rot.y = Adjust_theta(ang);
        func_002A8578(self, ra, rb, 0, 0.0f, 0, 0);
        self->step = self->step + 1;
    case 9:
        if (moveMotion(self) != 0) {
            func_00274FE8(self);
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation(self, one);
        cObjBase_addNullSpeed(self, one);
        break;
    }
}
