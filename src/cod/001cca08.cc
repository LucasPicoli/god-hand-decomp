/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, 29 words differ (of 245). */
extern "C" {

#include "godhand/cOmWeapon.h"
#include "godhand/cEmManage.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"

/* Thrown weapon that circles its target; "rate" is the manager's speed rate (0x1CCA28). Step 0
 * sets unk531 to 2, fallVel to 300 and speed to 0.005 (0x1CCA80..0x1CCAAC). Step 1, with a target,
 * adds speed times rate to pos.y; more than 2.0 above the target speed falls by 0.01 times rate
 * and step 2 starts once it reaches 0, else it grows by 0.002 times rate up to 0.15
 * (0x1CCAB8..0x1CCB6C). Step 2, with a target, sets spin to self's heading from the target and the
 * orbit offset to (0, height, XZ distance) (0x1CCBA4..0x1CCC38), then sets unk531, fallVel 300 and
 * speed to one degree (0x1CCC3C..0x1CCC68) and falls into step 3. Step 3 calls func_00294A88,
 * which plays a sound (0x1CCC6C), turns the offset by spin about the target (0x1CCC74..0x1CCCB8)
 * and moves rate times 0.2 of the way there (0x1CCD28..0x1CCD98); spin grows by speed times rate
 * and speed by one degree up to twenty (0x1CCCBC..0x1CCD24). Steps 1 and 3 count fallVel down by
 * rate and break the weapon at 0 (0x1CCB74..0x1CCB90, 0x1CCD9C..0x1CCDBC). Row 12 of the phase
 * table D_003BDE98 (0x3BDEFC), which PhaseDispatch_callRowC runs (001b2708.c:90). */
__attribute__((section(".text.func_001CCA08")))
void func_001CCA08(cOmWeapon *self)
{
    float mtx[16];
    cVec goal;
    cVec step;
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cGameObj *target = self->target;

    CVEC_ZERO(goal);
    CVEC_ZERO(step);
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
            /* CVEC_SUB(self->base.pos, target->pos) written out, with a fence round its reload of
             * tmp_: it puts target->pos in v1 (retail 0x1CCBAC) and &tmp_ in v0 (0x1CCBC4).
             * Without the fence, as with CVEC_SUB, the two registers swap and 4 words differ
             * (of 245). */
            {
                cVec *a_ = self->base.pos;
                cVec *b_ = target->pos;

                VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);
                do {
                    VU0_LQC2(4, &tmp_, 0);
                } while (0);
                VU0_SQC2_MEM(4, &ret_, 0);
            }
            d.x = ret_.x;
            d.y = ret_.y;
            d.z = ret_.z;
            self->spin = capVu0Atan2(d.x, d.z);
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
        cVec *t_;
        cVec *p;

        func_00294A88(&D_005864F0);
        MtxInitRotY(mtx, self->spin);
        if (target != 0)
            CopyVec3ToField30_147C40(mtx, target->pos);
        /* Set after the translation, as retail sets s0 on both paths (0x1CCC84, 0x1CCC94). Set at
         * its declaration, 13 words differ (of 245); with &tmp_ in its place, 8. */
        t_ = &tmp_;
        CVEC_COPY(tmp_, &self->orbit);
        sceVu0ApplyMatrix(t_, mtx, t_);
        CVEC_COPY(ret_, t_);
        goal.x = ret_.x;
        goal.y = ret_.y;
        goal.z = ret_.z;
        self->spin += self->speed * rate;
        self->spin = Adjust_theta(self->spin);
        self->speed += 0.017453292f;
        if (0.34906584f < self->speed)
            self->speed = 0.34906584f;
        /* Retail loads self->base.pos once (0x1CCD28) for the sub and the add (0x1CCD8C). Without
         * p, the function is 246 for 245 instructions. */
        p = self->base.pos;
        CVEC_SUB(&goal, p);
        step.x = ret_.x;
        step.y = ret_.y;
        step.z = ret_.z;
        CVEC_MUL_SCALAR(step, rate * 0.2f);
        CVEC_ADD_TO(*p, &step);
        self->fallVel -= rate;
        if (self->fallVel <= 0.0f)
            cOmWeapon_SetBreak(self);
        break;
    }
    }
}

}
