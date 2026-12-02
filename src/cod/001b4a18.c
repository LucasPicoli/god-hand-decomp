/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

extern void MtxCopy(void *dst, void *src);
extern void MtxInitRotVec(void *a0, float *a1, unsigned char order);
extern void MtxMulScaleVec(int a0, int a1, int a2);
extern void Adjust_theta_vec(cVec *v);

typedef struct cOmPathBlade {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x68];
    int se;                             /* 0x648 */
    char unk64C[4];
    cDamageUnit *hit0;                  /* 0x650 */
    cDamageUnit *hit1;                  /* 0x654 */
    cDamageUnit *hit2;                  /* 0x658 */
    char unk65C[4];
    cOmBreakDebris debris[8];           /* 0x660..0x960 */
    short timer;                        /* 0x960 */
} cOmPathBlade;

extern void cSnd_SeStop(cSnd *self, int handle);
extern void func_001B4F48(char *p);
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

static __inline__ void debris_update(cOmBreakDebris *rec)
{
    if (GetField_54_173900((unsigned char *)rec) == 1) {
        float rate = cEmManage_GetSpeedRate(&D_005864F0);
        cVec step __attribute__((aligned(16)));

        vec_scale_to(&step, &rec->vel, rate);
        vec_add_ip(&rec->pos, &step);

        vec_scale_to(&step, &rec->spin, rate);
        vec_add_ip(&rec->rot, &step);

        Adjust_theta_vec(&rec->rot);
        {
            float mtx[16] __attribute__((aligned(16)));

            MtxInitRotVec(mtx, &rec->rot.x, 0);
            CopyVec3ToField30_147C40(mtx, &rec->pos.x);
            MtxMulScaleVec((int)mtx, (int)mtx, (int)&rec->scale);
            MtxCopy(rec->mtx, mtx);
        }
        rec->vel.y += rec->gravity * rate;
        if (rec->vel.y < -1000.0f) {
            Obj0000_Set_Byte_54(rec, 0);
        }
    }
}

/* Spinning-blade break phase machine (phases 0..3) and debris update (parts
 * 1..7): disable all three damage units, stop the blade SE, scatter parts,
 * wait 30 frames (phase 1), fade tint.w over 15 frames (phase 2), enter
 * mode 4 (phase 3), and step active debris. */
__attribute__((section(".text.func_001B4A18")))
void func_001B4A18(cOmPathBlade *self)
{
    int i;

    switch (self->base.phase) {
    case 0:
        if (self->hit0 != 0) {
            cDamageUnit_SetDamageCollActive(self->hit0, 0);
        }
        if (self->hit1 != 0) {
            cDamageUnit_SetDamageCollActive(self->hit1, 0);
        }
        if (self->hit2 != 0) {
            cDamageUnit_SetDamageCollActive(self->hit2, 0);
        }
        cSnd_SeStop(&D_005FEE00, self->se);
        self->se = 0;
        func_001B4F48((char *)self);
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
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
        self->base.mode = 4;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }

    for (i = 1; i < 8 && self->base.partNum != i; i++) {
        debris_update(&self->debris[i]);
    }
}
