/* sn-2.95.3-136 matched TU. */
/* C++: compiled as plain C, 254 for 253 instructions and the frame is 0x120. */
extern "C" {

#include "godhand/cOmWeapon.h"
#include "godhand/cEmManage.h"
#include "godhand/cEma2.h"
#include "godhand/cObj.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/sceVu0.h"

/* Phase 0x14 of D_003BDE98 (word 0x3BDF3C). func_001D0340 lets go of the holder
 * and enters that state (001ad818.c). Step 0 sets a default velocity, looks for
 * a nearby cEma2, and when one is found aims at a point 1.8 above it (0x1CE8F4
 * to 0x1CEAF8). Step 0 then takes the XZ length of vel and does not use it
 * (0x1CEAFC). Step 0 falls through to step 1 (0x1CEB54). Step 1 spins part 0,
 * moves pos by vel, applies gravity, and counts life down. When life expires it
 * looks up a nearby cEma2 again and calls func_002896B0 (0x1CEC10), then sets
 * mode 1. Any other step returns (0x1CE8EC). */
__attribute__((section(".text.cOmWeapon_arcNearEnemy")))
void cOmWeapon_arcNearEnemy(cOmWeapon *self)
{
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cParts *part;

    {
        /* frame[3]: 57 words differ. The child count store is at 0x1CE8C4. */
        int frame[4];

        part = cOmBase_childAt(&self->base, frame, 0);
    }
    switch (self->base.step) {
    case 0:
        {
            cEma2 *em;
            float len;

            /* cVec_set4: 255 for 253 instructions. cVec_copy3 of a set4 local:
             * 260 for 253. */
            self->vel.x = 0.0f;
            self->vel.y = 0.0f;
            self->vel.z = 0.1f;
            self->fallSpeed = 0.013f;
            em = cEmManage_findEma2Near(&D_005864F0, self->base.pos, 10.0f);
            self->life = 30.0f;
            if (em != 0) {
                /* Slot 0x0, which this block never touches: the vectors start at 0x10
                 * (0x1CE944). Without it, 252 for 253 instructions. */
                cVec spare;
                cVec target;
                /* Function-scope CVEC_TEMPS: 251 for 253 instructions. */
                CVEC_TEMPS;
                float frames;

                CVEC_ZERO(target);
                cVec_copy3(&target, em->base.pos);
                target.y += 1.8f;
                {
                    /* Retail keeps &tmp_ in $s3 and &ret_ in $s4 (0x1CE974, 0x1CE984).
                     * CVEC_SUB: 16 words differ. */
                    cVec *t_ = &tmp_;
                    cVec *r_ = &ret_;

                    VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, &target, self->base.pos);
                    VU0_LQC2(4, t_, 0);
                    VU0_SQC2_MEM(4, r_, 0);
                }
                cVec_copy3(&self->vel, &ret_);
                /* __builtin_sqrtf: 276 for 253 instructions. Retail's sqrt is at 0x1CE9EC. */
                FPU_SQRT_S(len, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
                {
                    float dy = self->vel.y;
                    float fall;

                    /* absf: 250 for 253 instructions. */
                    if (dy < 0.0f)
                        dy = -dy;
                    /* One nop before this divide (0x1CEA0C). A plain / : 254 for 253. */
                    FPU_NOP_DIV_S(fall, dy, self->fallSpeed);
                    FPU_SQRT_S(fall, fall);
                    frames = fall + 20.0f;
                }
                self->vel.y = 0.0f;
                {
                    cVec unit;
                    float speed;

                    cVec_unitOf(&unit, &self->vel);
                    CVEC_COPY(tmp_, &unit);
                    speed = len / frames;
                    CVEC_COPY(unit, &tmp_);
                    CVEC_MUL_SCALAR(unit, speed);
                    CVEC_COPY(ret_, &unit);
                    cVec_copy3(&self->vel, &ret_);
                }
                self->vel.y = self->fallSpeed * 10.0f;
                self->life = frames - 2.0f;
            }
            {
                float unused;

                /* Retail takes this length and does not use it (0x1CEAFC). */
                FPU_SQRT_S(unused, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
            }
            self->base.rot.x = -0.17453292f;
            self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
            self->base.unk568 = 1;
            self->base.unk531 = 2;
            self->base.step++;
            self->base.rot.z = 0.0f;
        }
        /* fall through */
    case 1:
        {
            cVec ret;
            cVec tmp;
            /* Retail forms &tmp in $v1 before the spin (0x1CEB58). Without it, 10 words. */
            cVec *p = &tmp;

            if (part != 0)
                part->rot.y += rate * 0.5235988f;
            CVEC_COPY(tmp, &self->vel);
            CVEC_MUL_SCALAR(tmp, rate);
            CVEC_COPY(ret, p);
            CVEC_ADD_TO(*self->base.pos, &ret);
        }
        self->vel.y -= self->fallSpeed * rate;
        func_00292F70(&D_005864F0, self->base.pos);
        self->life -= rate;
        if (self->life <= 0.0f) {
            cEma2 *em = cEmManage_findEma2Near(&D_005864F0, self->base.pos, 10.0f);

            if (em != 0)
                /* func_002896B0 takes the enemy as a cObj. */
                func_002896B0((cObj *)em);
            self->base.stepArg = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.mode = 1;
        }
        break;
    }
}

}
