/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmThrow.h"
#include "godhand/cEmManage.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/capVu0.h"

#define FLY_SPIN_STEP   0.87266463f     /* 50 degrees per frame */
#define FLY_GRAVITY     0.013f
#define FLY_FRAMES      15.0f

/* Phase 3 of cOmThrow's phase table D_003BDE50 (run by PhaseDispatch_callRow).
 * Step 0 faces the object along vel, gives it 15 frames and goes on to step 1
 * in the same frame. Step 1 spins child 0 if there is one, moves by vel under
 * gravity and, when life runs out, ends the throw (func_001C8DD8) and dies.
 * The spin, the move, gravity and life all scale with the enemy manager's speed
 * rate. Other steps do nothing. */
__attribute__((section(".text.func_001C8930")))
void func_001C8930(cOmThrow *self)
{
    int frame[3]; /* 12 bytes at sp+0x0 for cOmBase_childAt's dead store (sw at 0x1C8960) */
    CVEC_TEMPS;
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cOmBase *child = cOmBase_childAt(&self->base, frame, 0);
    float len;

    switch (self->base.step) {
    case 0:
        /* FPU_SQRT_S: __builtin_sqrtf gives 102 for 95 instructions. */
        FPU_SQRT_S(len, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
        self->base.rot.x = -capVu0Atan2(self->vel.y, len);
        self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
        self->life = FLY_FRAMES;
        self->base.step++;
        self->base.rot.z = 0.0f;
        /* fall through */
    case 1:
        if (child != 0) {
            child->rot.x += rate * FLY_SPIN_STEP;
        }
        /* Binding t_ before the copy keeps &tmp_ in a0 across the VU0 scale;
         * plain &tmp_ gives 10 words differ (of 95). CVEC_COPY(ret_, t_) for the
         * last copy gives 2. */
        {
            cVec *t_ = &tmp_;

            CVEC_COPY(tmp_, &self->vel);
            CVEC_MUL_SCALAR(tmp_, rate);
            VU0_LQC2_SQC2_MEM(4, &ret_, t_);
        }
        CVEC_ADD_TO(*self->base.pos, &ret_);
        self->life -= rate;
        self->vel.y -= rate * FLY_GRAVITY;
        if (self->life <= 0.0f) {
            func_001C8DD8(self);
            cOmBase_dieCommon(&self->base);
        }
        break;
    }
}
