/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 14 words off. */

#include "godhand/bitWord.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmBreak.h"
#include "godhand/objField.h"
#include "godhand/rand.h"
#include "godhand/cSnd.h"
#include "godhand/vu0.h"
#include "godhand/effectPos.h"
#include "godhand/mtx.h"

extern void func_00147C88(void *a0, void *a1, int a2);
extern void func_001A37F0(void *a0, int a1);
extern void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);

/* Sets x, y and z without touching w. */
static __inline__ void omPartBreak_setVec3(cVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Launches one debris slot from a child matrix with initial linear/angular
 * velocity and gravity. */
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

/* Break sequence state machine (phases 0..5): breaks the hit part and returns
 * to mode 0 if no parts are marked broken; otherwise launches the body child as
 * debris with random spin, plays its effect and sound, waits 10 frames, breaks
 * remaining parts and updates falling children, waits 25 frames, fades tint.w
 * over 15 frames, and hands off to mode 3. */
__attribute__((section(".text.func_001A2E88")))
void func_001A2E88(cOmPartBreak *self)
{
    switch (self->base.phase) {
    case 0: {
        cVec pos __attribute__((aligned(16)));
        cVec spin __attribute__((aligned(16)));
        unsigned int i;
        int n;

        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        if (self->brokenNum == 0) {
            self->hitNew = 1;
        }
        switch (self->hitPart) {
        case 0:
            func_001A3860(self, 0, 3);
            break;
        case 1:
            func_001A3860(self, 1, 4);
            break;
        }
        func_001A37F0(self, self->hitPart);
        self->hitNew = 0;
        n = 0;
        for (i = 0; i < 2; i++) {
            if (TestBitArray(self->broken, i)) {
                n++;
            }
        }
        self->brokenNum = n;
        if (n == 0) {
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
            break;
        }
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        pos.w = 1.0f;
        VU0_SQC2_VF0_MEM(&spin, 0);
        spin.x += fRand1_1() * 0.01f;
        spin.y += fRand1_1() * 0.01f;
        spin.z += fRand1_1() * 0.01f;
        cOmBase_childAtRange(&self->base, D_00427040[2].first, 0)->partFlags |= CPARTS_NO_LOCAL;
        cOmBase_childAtRange(&self->base, D_00427040[2].first, 0)->partFlags |= CPARTS_NO_PARENT;
        {
            int idx = D_00427040[2].first;
            cOmBase *p = cOmBase_childAtRange(&self->base, idx, 0);

            debris_launch(&self->debris[idx], p->mtx, &pos, &spin, -0.02f);
        }
        if (self->effectId != 0) {
            VU0_SQC2_VF0_MEM(&pos, 0);
            SetEffectPos(self->effectKind, self->effectId, 0, &pos, 1.0f, -1);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        omPartBreak_setVec3(&self->base.knock, 0.0f, 12.0f, 0.0f);
        self->timer = 10;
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
        float *bodyMtx;
        unsigned int i;

        for (i = 0; i < 2; i++) {
            if (!TestBitArray(self->broken, i)) {
                switch (i) {
                case 0:
                    func_001A3860(self, 0, 3);
                    break;
                case 1:
                    func_001A3860(self, 1, 4);
                    break;
                }
            }
        }
        bodyMtx = cOmBase_childAtRange(&self->base, D_00427040[2].first, 0)->mtx;
        for (i = D_00427040[5].first; i < (unsigned int)(D_00427040[5].first + D_00427040[5].num); i++) {
            MtxMultiply(cOmBase_childAtRange(&self->base, i, 0)->mtx, bodyMtx,
                        ((cParts *)cOmBase_childAtRange(&self->base, i, 0))->mtxLocal);
        }
        func_001A3860(self, 2, 5);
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
        }
        break;
    case 4:
        self->base.tint.w = (float)--self->timer / 15.0f;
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
