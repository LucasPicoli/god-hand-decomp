/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmWeapon.h"
#include "godhand/cEmManage.h"
#include "godhand/cCamera.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"

/* A dropped weapon: spin, sink along a turned offset and vel, then fade out.
 * w holds &work after ApplyMatrix: retail forms that address first (0x1CE784).
 * With CVEC_COPY(work, &drop): 11 words differ (of 106). The four state bytes
 * are written mode, phase, step, stepArg. Retail's store order: 3 words. */
__attribute__((section(".text.func_001CE6C8")))
void func_001CE6C8(cOmWeapon *self)
{
    float mtx[16] __attribute__((aligned(16)));
    cVec drop;
    cVec step;
    cVec work;
    float rate;

    rate = cEmManage_GetSpeedRate(&D_005864F0);
    CVEC_ZERO(drop);
    switch (self->base.step) {
    case 0:
        self->life = 30.0f;
        self->base.step++;
        /* falls through */
    case 1:
        self->base.rot.x += rate * 0.17453292f;
        self->base.rot.x = Adjust_theta(self->base.rot.x);
        MtxInitRotVec(mtx, &self->base.rot, 0);
        drop.x = 0.0f;
        drop.y = -0.1f;
        drop.z = 0.0f;
        cVec_applyMatrix(&drop, mtx);
        {
            cVec *w = &work;

            CVEC_COPY(*w, &drop);
        }
        CVEC_MUL_SCALAR(work, rate);
        CVEC_COPY(step, &work);
        CVEC_ADD_TO(*self->base.pos, &step);
        CVEC_COPY(work, &self->vel);
        CVEC_MUL_SCALAR(work, rate);
        CVEC_COPY(step, &work);
        CVEC_ADD_TO(*self->base.pos, &step);
        self->life -= rate;
        if (self->life <= 0.0f) {
            self->base.tint.w -= rate * 0.1f;
            if (self->base.tint.w <= 0.0f) {
                self->base.mode = 1;
                self->base.phase = 0;
                self->base.step = 0;
                self->base.stepArg = 0;
            }
        }
        break;
    }
}
