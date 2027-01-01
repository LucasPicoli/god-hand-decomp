/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmWeapon.h"
#include "godhand/cEmManage.h"
#include "godhand/cCamera.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vecInline.h"

/* A dropped weapon: spin it, sink it along a turned offset and vel, and when life runs out fade
 * it, then go to mode 1. Any step but 0 and 1 returns at once (0x1CE704). */
__attribute__((section(".text.cOmWeapon_moveSinkFade")))
void cOmWeapon_moveSinkFade(cOmWeapon *self)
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
        vec3_set(&drop.x, 0.0f, -0.1f, 0.0f);
        cVec_applyMatrix(&drop, mtx);
        {
            /* retail forms &work before &drop (0x1CE784, 0x1CE788) */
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
                /* retail stores stepArg, mode, phase, step; in that order here, 3 words differ */
                self->base.mode = 1;
                self->base.phase = 0;
                self->base.step = 0;
                self->base.stepArg = 0;
            }
        }
        break;
    }
}
