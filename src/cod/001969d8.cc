/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 120 words off. */

#include "godhand/cOmBase.h"
#include "godhand/cOmBreak.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cModel.h"
#include "godhand/effectPos.h"
#include "godhand/cSnd.h"
#include "godhand/objField.h"
#include "godhand/rand.h"
#include "godhand/vu0.h"

extern void MtxMultiply(void *dst, void *a, void *b);

/* const: a .rodata table; SN keeps its byte pairs out of reload paths (non-const: 63 words off). */
extern const cOmPartGroup D_00424ED0[];

extern void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);
extern void SetSlotDeadBit_197430(int *a0, unsigned int a1);
extern void func_001974A0(char *p, unsigned int layer, int idx);
extern void func_00147C88(void *a0, void *a1, int a2);

static __inline__ int bit_test(unsigned int *bits, unsigned int i)
{
    return (bits[i >> 5] & (0x80000000U >> (i & 0x1F))) != 0;
}

static __inline__ void omBreak_setVec3(cVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    /* The const int & helper; a by-value copy: 116 words off. */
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

/* Single-part breakable object phase machine (phases 0..5): break the hit part,
 * return to mode 0 if no broken bit is set; otherwise launch unbroken part and
 * core as debris, trigger break effect/sound, wait 18 frames (phase 1), break each part
 * still whole, sync layer-3 matrices to the core and break the core (phase 2), wait 25 frames
 * then disable bodyHit (phase 3), fade tint.w over 15 frames (phase 4), and
 * enter mode 3 (phase 5). */
__attribute__((section(".text.func_001969D8")))
void func_001969D8(cOmBreakOne *self)
{
    switch (self->base.phase) {
    case 0: {
        int n;

        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        switch (self->lastPart) {
        case 0:
            func_001974A0((char *)self, 0, 2);
            break;
        }
        SetSlotDeadBit_197430((int *)self, self->lastPart);
        n = 0;
        {
            unsigned int i;
            for (i = 0; i < 1; i++) {
                if (bit_test(self->broken, i)) {
                    n++;
                }
            }
        }
        if (n == 0) {
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
            break;
        }
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        {
            cVec vel __attribute__((aligned(16)));
            cVec spin __attribute__((aligned(16)));
            unsigned int i;

            cVec_set4(&vel, 0.0f, 0.0f, 0.0f, 1.0f);
            VU0_SQC2_VF0_MEM(&spin, 0);
            spin.x += fRand1_1() * 0.01f;
            spin.y += fRand1_1() * 0.01f;
            spin.z += fRand1_1() * 0.01f;
            for (i = 0; i < 1; i++) {
                if (!bit_test(self->broken, i)) {
                    ((cParts *)childAtRange(&self->base, D_00424ED0[3].first + i, 0))->partFlags |= CPARTS_NO_LOCAL;
                    ((cParts *)childAtRange(&self->base, D_00424ED0[3].first + i, 0))->partFlags |= CPARTS_NO_PARENT;
                    {
                        int idx = D_00424ED0[3].first + i;
                        cOmBase *p = childAtRange(&self->base, idx, 0);

                        debris_launch(&self->debris[idx], p->mtx, &vel, &spin, -0.02f);
                    }
                }
            }
            {
                int idx;
                cOmBase *p;

                ((cParts *)childAtRange(&self->base, D_00424ED0[1].first, 0))->partFlags |= CPARTS_NO_LOCAL;
                ((cParts *)childAtRange(&self->base, D_00424ED0[1].first, 0))->partFlags |= CPARTS_NO_PARENT;
                idx = D_00424ED0[1].first;
                p = childAtRange(&self->base, idx, 0);
                debris_launch(&self->debris[idx], p->mtx, &vel, &spin, -0.02f);
            }
        }
        if (self->fxId != 0) {
            cVec fxPos __attribute__((aligned(16)));

            VU0_SQC2_VF0_MEM(&fxPos, 0);
            SetEffectPos(self->fxKind, self->fxId, 0, &fxPos, 1.0f, -1);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        omBreak_setVec3(&self->base.knock, 0.0f, 12.0f, 0.0f);
        self->timer = 18;
        if (self->bodyHit != 0) {
            cDamageUnit_SetDamageCollActive(self->bodyHit, 1);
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
    case 2: {
        unsigned int i;
        float *coreMtx;

        for (i = 0; i < 1; i++) {
            if (!bit_test(self->broken, i)) {
                switch (i) {
                case 0:
                    func_001974A0((char *)self, 0, 2);
                    break;
                }
            }
        }
        coreMtx = childAtRange(&self->base, D_00424ED0[1].first, 0)->mtx;
        {
            unsigned int j;
            for (j = D_00424ED0[3].first; j < (unsigned int)(D_00424ED0[3].first + D_00424ED0[3].num); j++) {
                float *dstMtx = childAtRange(&self->base, j, 0)->mtx;
                cOmBase *src = childAtRange(&self->base, j, 0);

                MtxMultiply(dstMtx, coreMtx, src);
            }
        }
        func_001974A0((char *)self, 1, 3);
        self->timer = 25;
        self->base.phase = 3;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }
    case 3:
        if (--self->timer <= 0) {
            self->timer = 15;
            self->base.phase = 4;
            self->base.step = 0;
            self->base.stepArg = 0;
            if (self->bodyHit != 0) {
                cDamageUnit_SetDamageCollActive(self->bodyHit, 0);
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
}

}
