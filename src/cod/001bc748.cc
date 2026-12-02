/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 52 words off. */

#include "godhand/cOmBase.h"
#include "godhand/cOmBreak.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

extern void MtxCopy(void *dst, void *src);
extern void MtxInitRotVec(void *a0, float *a1, unsigned char order);
extern void MtxMulScaleVec(int a0, int a1, int a2);
extern void Adjust_theta_vec(cVec *v);

/* rot through an offset and a separate cVec *: vec_add_ip(&rec->rot, ...) then
 * Adjust_theta_vec is 2 words off. */
#define DEBRIS_ROT_OFF ((int)&((cOmBreakDebris *)0)->rot)

extern char D_005CAE50[];
extern void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);
extern void func_0012EC58(void *pool, void *handle);
extern void CopyVec3ToField30_147C40(float *a0, float *a1);
extern unsigned char GetField_54_173900(unsigned char *a0);

/* long f2 from an unsigned read: int f2 = self->flags2 is 2 words off. */
static __inline__ long omBase_flag2Bit(cOmBase *self, int bit)
{
    long f2 = (unsigned int)self->flags2;

    return (f2 >> bit) & 1;
}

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

/* cOmPartsBox break phase machine (phases 0..3) and debris update (parts
 * 1..partCount-1): spawn break effect 0/0x1A and sound, scatter parts,
 * release stage collision, wait 30 frames (phase 1), fade tint.w over 15
 * frames (phase 2), enter mode 3 (phase 3), and step active debris. */
__attribute__((section(".text.func_001BC748")))
void func_001BC748(cOmPartsBox *self)
{
    int i;

    switch (self->base.phase) {
    case 0: {
        cEffectParam param __attribute__((aligned(16)));
        cVec pos __attribute__((aligned(16)));
        cVec *p;

        cEffectParam_init(&param);
        param.unk70 = 0;
        param.unk72 = 0;
        param.unk74 = 0;
        param.unk78 = 0;
        if (omBase_flag2Bit(&self->base, 5)) {
            param.flags = 2;
        }
        VU0_SQC2_VF0_MEM(&pos, 0);
        p = CVCALL_FN(&self->base, 16, cVec *(*)(void *))(CVCALL_THIS(&self->base, 16));
        /* the inlined operator= self check; if (1) is 11 words off */
        if (&pos != p) {
            pos.x = p->x;
            pos.y = p->y;
            pos.z = p->z;
        }
        SetEffect(0, 0x1A, (cObj *)self, &param, -1, EFFECT_FOLLOW_OWNER);
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0, (cObj *)self, 0, 0, 0, 0);
        cOmPartsBox_placeParts(self);
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        if (self->coll != 0) {
            func_0012EC58(&D_005CAE50, self->coll);
            self->coll = 0;
        }
        self->base.phase = 1;
        self->timer = 30;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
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

    for (i = 1; i < self->partCount && self->base.partNum != i; i++) {
        debris_update(&self->debris[i], -1000.0f);
    }
}

}
