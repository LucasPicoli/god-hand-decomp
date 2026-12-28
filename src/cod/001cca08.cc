/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, 29 words differ (of 245). Step 3's temporaries reuse step 2's stack
 * slots (sp+0x60 and 0x70: 0x1CCBE4, 0x1CCBCC, then 0x1CCCB8, 0x1CCCA0), hence a CVEC_TEMPS in
 * each; one for the function: 14 words differ. */
extern "C" {

#include "godhand/cOmWeapon.h"
#include "godhand/cEmManage.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"

/* ret_ = *a - *b; CVEC_SUB with tmp_ zeroed in its own statement. CVEC_SUB in its place in step 2:
 * 4 words differ (of 245); this in place of CVEC_SUB in step 3: 2 words. */
#define SUB_TO_RET(a, b)                                        \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* ret_ = m * *a; CVEC_SET_APPLY without its operator=. cVec_applyMatrix(&tmp_, m) between two
 * CVEC_COPY: 9 words differ (of 245). */
#define APPLY(m, a)                                             \
    {                                                           \
        cVec *a_ = (a);                                         \
        void *m_ = (m);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2_SQC2_MEM(4, &tmp_, a_);                        \
        sceVu0ApplyMatrix(t_, m_, t_);                          \
        VU0_LQC2_SQC2_MEM(4, &ret_, t_);                        \
    }

/* Thrown weapon that circles its target; "rate" is the manager's speed rate (0x1CCA28).
 * Step 0 sets unk531 to 2, fallVel to 300 and speed to 0.005 (0x1CCA80..0x1CCAAC), then falls into
 * step 1. Step 1 adds speed times rate to pos.y: more than 2.0 above the target, speed falls by
 * 0.01 times rate and the step goes to 2 once it is 0 or less, else it grows by 0.002 times rate up
 * to 0.15 (0x1CCAB8..0x1CCB6C); without a target only the countdown below runs (0x1CCAB0).
 * Step 2 sets spin to self's heading from the target and the orbit offset to (0, height, XZ
 * distance) (0x1CCBA4..0x1CCC38), or leaves both without a target (0x1CCB9C), then sets unk531 to
 * 2, fallVel to 300 and speed to one degree (0x1CCC3C..0x1CCC68) and falls into step 3.
 * Step 3 calls func_00294A88, which plays a sound when its own counter is 0 (0x1CCC6C), turns the
 * offset by spin about the target (0x1CCC74..0x1CCCB8), or about the origin without one
 * (0x1CCC80), and moves rate times 0.2 of the way there (0x1CCD28..0x1CCD98). Before the move, spin
 * grows by speed times rate and speed by one degree, whatever the rate, up to twenty
 * (0x1CCCBC..0x1CCD24). Step 3 is the last; any other step does nothing (0x1CCA78).
 * Steps 1 and 3 count fallVel down by rate and break the weapon at 0 or less (0x1CCB70..0x1CCB90,
 * 0x1CCD9C..0x1CCDBC). Row 12 of the phase table D_003BDE98 (function word at 0x3BDEFC), which
 * PhaseDispatch_callRowC runs. */
__attribute__((section(".text.cOmWeapon_moveCircleTarget")))
void cOmWeapon_moveCircleTarget(cOmWeapon *self)
{
    float mtx[16];
    cVec goal;
    cVec move;
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cGameObj *target = self->target;

    CVEC_ZERO(goal);
    CVEC_ZERO(move);
    switch (self->base.step) {
    case 0:
        self->base.unk531 = 2;
        self->fallVel = 300.0f;
        self->speed = 0.005f;
        self->base.step++;
        /* fall through */
    case 1:
        if (target != 0) {
            self->base.pos->y += self->speed * rate;
            if (self->base.pos->y > target->pos->y + 2.0f) {
                self->speed -= rate * 0.01f;
                if (self->speed <= 0.0f)
                    self->base.step++;
            } else {
                self->speed += rate * 0.002f;
                if (0.15f < self->speed)
                    self->speed = 0.15f;
            }
        }
        self->fallVel -= rate;
        if (self->fallVel <= 0.0f)
            cOmWeapon_SetBreak(self);
        break;
    case 2:
        if (target != 0) {
            cVec d;
            CVEC_TEMPS;

            CVEC_ZERO(d);
            SUB_TO_RET(self->base.pos, target->pos);
            cVec_copy3(&d, &ret_);
            self->spin = capVu0Atan2(d.x, d.z);
            /* one component at a time; with vec3_set, 247 for 245 instructions */
            self->orbit.x = 0.0f;
            self->orbit.y = d.y;
            self->orbit.z = __builtin_sqrtf(d.x * d.x + d.z * d.z);
        }
        self->base.unk531 = 2;
        self->fallVel = 300.0f;
        self->speed = 0.017453292f;
        self->base.step++;
        /* fall through */
    case 3: {
        CVEC_TEMPS;
        cVec *p;

        func_00294A88(&D_005864F0);
        MtxInitRotY(mtx, self->spin);
        if (target != 0)
            CopyVec3ToField30_147C40(mtx, target->pos);
        APPLY(mtx, &self->orbit);
        cVec_copy3(&goal, &ret_);
        /* Stored before and after the wrap, as in retail (0x1CCCEC, 0x1CCD10); in one statement,
         * 243 for 245 instructions. */
        self->spin += self->speed * rate;
        self->spin = Adjust_theta(self->spin);
        self->speed += 0.017453292f;
        if (0.34906584f < self->speed)
            self->speed = 0.34906584f;
        /* Retail loads self->base.pos once (0x1CCD28) for the sub and the add (0x1CCD8C); without
         * p, 246 for 245 instructions. */
        p = self->base.pos;
        CVEC_SUB(&goal, p);
        cVec_copy3(&move, &ret_);
        CVEC_MUL_SCALAR(move, rate * 0.2f);
        CVEC_ADD_TO(*p, &move);
        self->fallVel -= rate;
        if (self->fallVel <= 0.0f)
            cOmWeapon_SetBreak(self);
        break;
    }
    }
}

}
