/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmBase.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/cModel.h"
#include "godhand/effectPos.h"
#include "godhand/cSnd.h"
#include "godhand/objField.h"
#include "godhand/rand.h"
#include "godhand/vu0.h"

extern void MtxCopy(void *dst, void *src);
extern void MtxInitRotVec(void *a0, float *a1, unsigned char order);
extern void MtxMulScaleVec(int a0, int a1, int a2);
extern void Adjust_theta_vec(cVec *v);

typedef struct cOmBreakTwo {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int fxId;                           /* 0x5EC */
    int fxKind;                         /* 0x5F0 */
    char unk5F4[0x14];
    cDamageGive *bodyHit;               /* 0x608 */
    char unk60C[0x4];
    cOmBreakDebris debris[18];          /* 0x610..0xCD0 */
    short timer;                        /* 0xCD0 */
    char unkCD2[4];
    signed char lastPart;               /* 0xCD6 */
    char unkCD7[9];
} cOmBreakTwo;                          /* 0xCE0 */

/* const: a .rodata table; SN keeps its byte pairs out of reload paths (non-const: 64 words off). */
extern const cOmPartGroup D_004236C0[];

extern void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);
extern void func_0018A3B8(char *self, int index);
extern void func_0018A3E8(char *p, unsigned int layer, int idx);
extern void func_00147C88(void *a0, void *a1, int a2);
extern void CopyVec3ToField30_147C40(float *a0, float *a1);
extern unsigned char GetField_54_173900(unsigned char *a0);

static __inline__ void omBreak_setVec3(cVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    /* The const int & helper; a by-value copy: 154 words off. */
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

static __inline__ void debris_launch(cOmBreakDebris *rec, float *mtx, cVec *vel, cVec *spin, float gravity)
{
    cVec scale;

    Obj0000_Set_Byte_54(rec, 1);
    Obj0000_Set_Field_50_173998(rec, mtx);
    ForwardVec3At30_147C60(rec, mtx);
    func_00147C88(&rec->rot, mtx, 0);
    CopyVec3ToField20_173908((char *)rec, &vel->x);
    CopyVec3ToField30_173938((char *)rec, &spin->x);
    cVec_set4(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
    CopyVec3ToField40_173968((char *)rec, &scale.x);
    rec->gravity = gravity;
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
        vec_add_ip(&rec->rot, &step);

        Adjust_theta_vec(&rec->rot);
        float mtx[16] __attribute__((aligned(16)));
        MtxInitRotVec(mtx, &rec->rot.x, 0);
        CopyVec3ToField30_147C40(mtx, &rec->pos.x);
        MtxMulScaleVec((int)mtx, (int)mtx, (int)&rec->scale);
        MtxCopy(rec->mtx, mtx);
        rec->vel.y += rec->gravity * rate;
        if (rec->vel.y < minVelY) {
            Obj0000_Set_Byte_54(rec, 0);
        }
    }
}

/* Breakable two-part object phase machine (phases 0..5) and 18-slot debris
 * update: break the hit side and launch the opposite side plus core as debris,
 * wait 18 frames (phase 1), break the opposite side and core (phase 2), wait
 * 30 frames then release bodyHit (phase 3), fade tint.w over 15 frames
 * (phase 4), enter mode 3 (phase 5), and step all active debris records. */
__attribute__((section(".text.func_00189818")))
void func_00189818(cOmBreakTwo *self)
{
    int i;

    switch (self->base.phase) {
    case 0: {
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        {
            cVec vel __attribute__((aligned(16)));
            cVec spin __attribute__((aligned(16)));

            cVec_set4(&vel, 0.0f, 0.0f, 0.0f, 1.0f);
            VU0_SQC2_VF0_MEM(&spin, 0);
            spin.x += fRand1_1() * 0.01f;
            spin.y += fRand1_1() * 0.01f;
            spin.z += fRand1_1() * 0.01f;
            if (self->lastPart == 0) {
                int idx;
                cOmBase *p;

                func_0018A3E8((char *)self, 0, 3);
                ((cParts *)childAtRange(&self->base, D_004236C0[1].first, 0))->partFlags |= CPARTS_NO_LOCAL;
                ((cParts *)childAtRange(&self->base, D_004236C0[1].first, 0))->partFlags |= CPARTS_NO_PARENT;
                idx = D_004236C0[1].first;
                p = childAtRange(&self->base, idx, 0);
                debris_launch(&self->debris[idx], p->mtx, &vel, &spin, -0.02f);
            } else {
                int idx;
                cOmBase *p;

                func_0018A3E8((char *)self, 1, 4);
                ((cParts *)childAtRange(&self->base, D_004236C0[0].first, 0))->partFlags |= CPARTS_NO_LOCAL;
                ((cParts *)childAtRange(&self->base, D_004236C0[0].first, 0))->partFlags |= CPARTS_NO_PARENT;
                idx = D_004236C0[0].first;
                p = childAtRange(&self->base, idx, 0);
                debris_launch(&self->debris[idx], p->mtx, &vel, &spin, -0.02f);
            }
            {
                int idx;
                cOmBase *p;

                ((cParts *)childAtRange(&self->base, D_004236C0[2].first, 0))->partFlags |= CPARTS_NO_LOCAL;
                ((cParts *)childAtRange(&self->base, D_004236C0[2].first, 0))->partFlags |= CPARTS_NO_PARENT;
                idx = D_004236C0[2].first;
                p = childAtRange(&self->base, idx, 0);
                debris_launch(&self->debris[idx], p->mtx, &vel, &spin, -0.02f);
            }
        }
        func_0018A3B8((char *)self, self->lastPart);
        if (self->fxId != 0) {
            cVec fxPos __attribute__((aligned(16)));

            VU0_SQC2_VF0_MEM(&fxPos, 0);
            SetEffectPos(self->fxKind, self->fxId, 0, &fxPos, 1.0f, -1);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        omBreak_setVec3(&self->base.knock, 0.0f, 12.0f, 0.0f);
        self->timer = 18;
        if (self->bodyHit != 0) {
            cDamageUnit_SetDamageCollActive((cDamageUnit *)self->bodyHit, 1);
        }
        self->base.phase = 1;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
        /* fallthrough */
    case 1:
        if (--self->timer <= 0) {
            self->base.phase = 2;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 2:
        if (self->lastPart == 0) {
            func_0018A3B8((char *)self, 1);
            func_0018A3E8((char *)self, 1, 4);
        } else {
            func_0018A3B8((char *)self, 0);
            func_0018A3E8((char *)self, 0, 3);
        }
        func_0018A3E8((char *)self, 2, 5);
        self->timer = 30;
        self->base.phase = 3;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    case 3:
        if (--self->timer <= 0) {
            self->timer = 15;
            self->base.phase = 4;
            self->base.step = 0;
            self->base.stepArg = 0;
            if (self->bodyHit != 0) {
                cDamageManage_ReleaseDamageGive(&D_00574380, self->bodyHit);
                self->bodyHit = 0;
            }
        }
        break;
    case 4:
        self->timer--;
        self->base.tint.w = (float)self->timer / 15.0f;
        if (self->timer <= 0) {
            self->base.phase = 5;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 5:
        self->base.mode = 3;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }

    for (i = 0; i < 18 && self->base.partNum != i; i++) {
        debris_update(&self->debris[i], -1000.0f);
    }
}

}
