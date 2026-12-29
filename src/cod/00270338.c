/* sn-2.95.3-136 matched TU. */
/* 0x00270338, 668 bytes, enemies: pitches child 29 (the bust) of the listed enemies with a damped
 * swing, driven by where the point 0.03 along the bust's z axis was last frame, carried along by
 * this frame's XZ step. cObjSimple_MoveBust (0x2B6A40) swings the props' child 29 the same way. */
#include "godhand/cEm00.h"
#include "godhand/cOmBase.h"
#include "godhand/mtx.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"

#define EMBUST_CHILD     29
#define EMBUST_MAX_TILT  0.5235988f

/* self->bustTip += *step (operator+=), returning tip, which is &self->bustTip. Steering, the
 * pointer passed in as well as the object (counts of 167 words): a plain local, or a helper that
 * takes only self and keeps the pointer in a local, 5 differ (the last copy stores y before it
 * loads z, 0x2705A0, 0x2705A4); adding through the pointer, as retail's 0x1950($s2) does not
 * (0x270400), 11 differ. */
static __inline__ cVec *cEm00_addBustTip(cEm00 *self, cVec *tip, const cVec *step)
{
    CVEC_ADD_TO(self->bustTip, step);
    return tip;
}

__attribute__((section(".text.func_00270338")))
void func_00270338(cEm00 *self)
{
    int frame[3];
    float inv[16];
    cVec v;
    CVEC_TEMPS;
    cOmBase *bust;
    cVec *tip;
    float len;
    float tilt;

    switch (self->emNo) {
    case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E:
    case 0x225:
    case 0x22C: case 0x22D: case 0x22E: case 0x22F:
    case 0x248: case 0x249:
    case 0x24C: case 0x24D: case 0x24E:
    case 0x252:
    case 0x25A:
        /* (cOmBase *): an enemy starts with cOmBase's fields */
        bust = cOmBase_childAt((cOmBase *)self, frame, EMBUST_CHILD);
        if (bust == 0) {
            return;
        }
        CVEC_ZERO(v);
        /* the step, x and z only; CVEC_SET_SUB(v, ...) is 171 for 167 instructions */
        CVEC_SUB(self->pos, &self->posA);
        v.x = ret_.x;
        v.z = ret_.z;
        v.y = 0.0f;
        tip = cEm00_addBustTip(self, &self->bustTip, &v);
        MtxInverse(inv, bust->mtx);
        /* tmp_ = inv * *tip, written out: CVEC_APPLY swaps retail's s0 (&inv) and s1 (&tmp_)
         * (0x270418, 0x270430), 8 words differ (of 167) */
        CVEC_COPY(tmp_, tip);
        cVec_applyMatrix(&tmp_, inv);
        CVEC_COPY(ret_, &tmp_);
        v.x = ret_.x;
        v.y = ret_.y;
        v.z = ret_.z;
        /* __builtin_sqrtf is 173 for 167 instructions */
        FPU_SQRT_S(len, v.x * v.x + v.z * v.z);
        tilt = -capVu0Atan2(v.y, len);
        if (tilt > EMBUST_MAX_TILT) {
            tilt = EMBUST_MAX_TILT;
        }
        if (tilt < -EMBUST_MAX_TILT) {
            tilt = -EMBUST_MAX_TILT;
        }
        /* scaled in place: retail multiplies $f2 by 0.5 before the speed rate (0x2704CC); 16 words
         * differ (of 167) with the 0.5f left in the next line */
        tilt *= 0.5f;
        bust->rot.x += tilt * self->speedRate;
        bust->rot.x += self->bustSwing * self->speedRate;
        if (bust->rot.x > EMBUST_MAX_TILT) {
            bust->rot.x = EMBUST_MAX_TILT;
            self->bustSwing = 0.0f;
        }
        if (bust->rot.x < -EMBUST_MAX_TILT) {
            bust->rot.x = -EMBUST_MAX_TILT;
            self->bustSwing = 0.0f;
        }
        self->bustSwing *= 1.0f - self->speedRate * 0.2f;
        self->bustSwing += -bust->rot.x * 0.5f * self->speedRate;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.03f;
        cVec_applyMatrix(&v, bust->mtx);
        cVec_copy3(tip, &v);
        break;
    }
}
