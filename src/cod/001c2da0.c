/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

extern void MtxCopy(void *dst, void *src);
extern void MtxInitRotVec(void *a0, float *a1, unsigned char order);
extern void MtxMulScaleVec(int a0, int a1, int a2);
extern void Adjust_theta_vec(cVec *v);
extern void cDamageUnit_SetDamageCollFlashActive(char *self, int active, short val);

/* rot through an offset and a separate cVec *: vec_add_ip(&rec->rot, ...) then
 * Adjust_theta_vec is 2 words off. */
#define DEBRIS_ROT_OFF ((int)&((cOmBreakDebris *)0)->rot)

typedef struct cOmBreakDyn {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x24];
    cDamageUnit *bodyHit;               /* 0x604 */
    cOmBreakDebris *debris;             /* 0x608 */
    signed char debrisCount;            /* 0x60C */
    char unk60D;
    short timer;                        /* 0x60E */
} cOmBreakDyn;

extern void func_001C3540(cOmBreakDyn *self);
extern void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);
extern void CopyVec3ToField30_147C40(float *a0, float *a1);
extern unsigned char GetField_54_173900(unsigned char *a0);

static __inline__ void vec_scale_to(cVec *out, const cVec *in, float s)
{
    cVec tmp __attribute__((aligned(16)));

    VU0_LQC2_SQC2_MEM(4, &tmp, in);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
    VU0_LQC2_SQC2_MEM(4, out, &tmp);
}

static __inline__ void vec_add_ip(cVec *dst, const cVec *rhs)
{
    VU0_VADD_XYZ_IP(dst, 0, rhs);
}

static __inline__ void debris_update(cOmBreakDebris *rec, float minVelY)
{
    if (GetField_54_173900((unsigned char *)rec) == 1) {
        float rate = cEmManage_GetSpeedRate(&D_005864F0);
        cVec step __attribute__((aligned(16)));

        vec_scale_to(&step, &rec->vel, rate);
        vec_add_ip(&rec->pos, &step);

        vec_scale_to(&step, &rec->spin, rate);
        {
            cVec *rot = &rec->rot;

            VU0_VADD_XYZ_IP(rec, DEBRIS_ROT_OFF, &step);
            Adjust_theta_vec(rot);
        }
        {
            float mtx[16] __attribute__((aligned(16)));

            MtxInitRotVec(mtx, &rec->rot.x, 0);
            CopyVec3ToField30_147C40(mtx, &rec->pos.x);
            MtxMulScaleVec((int)mtx, (int)mtx, (int)&rec->scale);
            MtxCopy(rec->mtx, mtx);
        }
        rec->vel.y += rec->gravity * rate;
        if (rec->vel.y < minVelY) {
            Obj0000_Set_Byte_54(rec, 0);
        }
    }
}

/* Breakable object phase machine (phases 0..3) and dynamic debris update: call
 * vtable break hooks 22 and 24, scatter parts, flash bodyHit, wait 30 frames
 * (phase 1), fade tint.w over 15 frames (phase 2), enter mode 3 (phase 3), and
 * step active debris. */
__attribute__((section(".text.func_001C2DA0")))
void func_001C2DA0(cOmBreakDyn *self)
{
    int i;

    switch (self->base.phase) {
    case 0:
        CVCALL_FN(&self->base, 22, void (*)(void *))(CVCALL_THIS(&self->base, 22));
        CVCALL_FN(&self->base, 24, void (*)(void *))(CVCALL_THIS(&self->base, 24));
        func_001C3540(self);
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        if (self->bodyHit != 0) {
            cDamageUnit_SetDamageCollFlashActive((char *)self->bodyHit, 1, 4);
        }
        self->base.phase = 1;
        self->timer = 30;
        self->base.step = 0;
        self->base.stepArg = 0;
        /* fallthrough */
    case 1:
        if (--self->timer <= 0) {
            self->timer = 15;
            self->base.phase = 2;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 2:
        self->timer--;
        self->base.tint.w = (float)self->timer / 15.0f;
        if (self->timer <= 0) {
            self->base.phase = 3;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 3:
        self->base.mode = 3;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }

    for (i = 0; i < self->debrisCount && i < self->base.partNum; i++) {
        debris_update(&self->debris[i], -1000.0f);
    }
}
