/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/cSubScr.h"
#include "godhand/gameWork.h"

/* While bit 0x08000000 of flags5E4 is set, fade scale 1 to 0, scale 2 to 0.45 and scale 3 to 0.45
 * or 1 (the first sub screen is kind 0 or not); otherwise all three to 1. Then step every scale
 * toward its target. */
__attribute__((section(".text.func_002CAF28")))
void func_002CAF28(cSnd *self)
{
    int i;

    if (GAMEWORK_AT(flags5E4) & 0x08000000) {
        cSnd_setFade(&self->scaleTarget[1], &self->scaleStep[1], 0.0f);
        cSnd_setFade(&self->scaleTarget[2], &self->scaleStep[2], 0.45f);
        if (cSubScr_isBase0(D_003BD930)) {
            cSnd_setFade(&self->scaleTarget[3], &self->scaleStep[3], 0.45f);
        } else {
            cSnd_setFade(&self->scaleTarget[3], &self->scaleStep[3], 1.0f);
        }
    } else {
        cSnd_setFade(&self->scaleTarget[1], &self->scaleStep[1], 1.0f);
        cSnd_setFade(&self->scaleTarget[2], &self->scaleStep[2], 1.0f);
        cSnd_setFade(&self->scaleTarget[3], &self->scaleStep[3], 1.0f);
    }
    for (i = 0; i < 5; i++) {
        if (self->scale[i] != self->scaleTarget[i]) {
            if (self->scaleTarget[i] < self->scale[i]) {
                self->scale[i] = self->scale[i] - self->scaleStep[i];
                if (self->scale[i] < self->scaleTarget[i])
                    self->scale[i] = self->scaleTarget[i];
            } else {
                self->scale[i] = self->scale[i] + self->scaleStep[i];
                if (self->scaleTarget[i] < self->scale[i])
                    self->scale[i] = self->scaleTarget[i];
            }
        }
    }
}
