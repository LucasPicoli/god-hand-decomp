/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cOmBaseRetire.h"
#include "godhand/cGameObj.h"
#include "godhand/cOm15.h"
#include "godhand/cVec.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"

/* The steps of mode 2 (cOm15.phase). */
#define FADE_START        0
#define FADE_HOLD         1
#define FADE_OUT          2
#define FADE_DONE         3

#define FADE_HOLD_FRAMES  30
#define FADE_OUT_FRAMES   15
#define FADE_EFFECT       7
#define FADE_CHILD_MAX    10

/* Mode 2: play an effect and a sound and switch the object off, hold, fade its alpha to zero,
 * then go to mode 3. */
__attribute__((section(".text.func_00192700")))
void func_00192700(cOm15 *self)
{
    cVec pos;
    int i;

    switch (self->base.phase) {
    case FADE_START: {
        cVec *src;
        CVEC_ZERO(pos);
        src = cGameObj_vLockOn((cGameObj *)self);
        cVec_copy3(&pos, src);
        SetEffectPos(0, FADE_EFFECT, 0, &pos, 1.0f, -1);
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0, (struct cObj *)self, 0, 0, 0, 0);
        cOmDamaged_switchOff(self);
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        self->base.phase = FADE_HOLD;
        self->modeTimer = FADE_HOLD_FRAMES;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
    /* falls through */
    case FADE_HOLD:
        if (--self->modeTimer > 0) {
            break;
        }
        self->modeTimer = FADE_OUT_FRAMES;
        self->base.phase = FADE_OUT;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    case FADE_OUT:
        /* cast: the timer is an int; the alpha is its share of FADE_OUT_FRAMES */
        self->base.tint.w = (float)--self->modeTimer / FADE_OUT_FRAMES;
        if (self->modeTimer > 0) {
            break;
        }
        self->base.phase = FADE_DONE;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    case FADE_DONE:
        self->base.mode = COM15_MODE_RELEASE;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }
    /* An empty loop over up to ten of the parts: retail only counts it (0x192874-0x192894).
     * What its body did isn't known. */
    for (i = 0; i < FADE_CHILD_MAX && self->base.partNum != i; i++) {
    }
}
