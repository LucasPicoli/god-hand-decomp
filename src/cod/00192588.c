/* sn-2.95.3-136 matched TU. */
#include "godhand/cOm15.h"
#include "godhand/cVec.h"
#include "godhand/rand.h"

/* Go to the start of mode. */
static __inline__ void cOm15_setMode(cOm15 *self, int mode)
{
    self->base.mode = mode;
    self->base.phase = 0;
    self->base.step = 0;
    self->base.stepArg = 0;
}

/* Mode 0 of cOm15, called by cOmBase_tickModeTableC through D_00424308: copy the hit's direction to
 * knock, then go to COM15_MODE_VANISH or COM15_MODE_WAIT as the hit's flag bits say. The way to
 * COM15_MODE_VANISH also sets COMBASE_F0_ACTIVE. With both COM15_TAKE_BIT_REACT and
 * COM15_TAKE_BIT_CHANCE set the random pick decides the mode, and COMBASE_F0_ACTIVE stays set if
 * the first test set it. Nothing without a take. */
__attribute__((section(".text.func_00192588")))
void func_00192588(cOm15 *self)
{
    cVec v;      /* retail copies through the stack; without it: 69 for 70 instructions */
    long flags;  /* long: retail tests with dsra; unsigned int for both: 5 words differ (of 70) */
    long chance; /* flags used again instead: 2 words differ (of 70) */

    if (self->bodyHit == 0) {
        return;
    }
    CVEC_COPY(v, &self->bodyHit->hitVec);
    cVec_copy3(&self->base.knock, &v);
    flags = self->bodyHit->hitFlags;
    /* The == 1 of the three tests; without them: 76 for 70 instructions */
    if (((flags >> COM15_TAKE_BIT_REACT) & 1) == 1) {
        if (((flags >> COM15_TAKE_BIT_STRONG) & 1) == 1) {
            cOm15_setMode(self, COM15_MODE_VANISH);
            self->base.flags0 |= COMBASE_F0_ACTIVE;
        } else {
            cOm15_setMode(self, COM15_MODE_WAIT);
        }
    }
    chance = self->bodyHit->hitFlags;
    if (((chance >> COM15_TAKE_BIT_CHANCE) & 1) == 1) {
        if (fRand0_1() < COM15_VANISH_CHANCE) {
            cOm15_setMode(self, COM15_MODE_VANISH);
            self->base.flags0 |= COMBASE_F0_ACTIVE;
        } else {
            cOm15_setMode(self, COM15_MODE_WAIT);
        }
    }
}
