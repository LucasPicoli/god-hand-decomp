/* sn-2.95.3-136 matched TU. */
#include "godhand/cOl0e.h"
#include "godhand/cDamageUnit.h"

/* A helper, not the long f0 / long gone form at the call: that is 3 words off. */
static __inline__ unsigned char ol0e_flag0Bit(cOmBase *base, int bit)
{
    long flags = (unsigned int)base->flags0;
    return (flags >> bit) & 1;
}

static __inline__ void ol0e_setMode(cOmBase *base, unsigned char mode)
{
    base->mode = mode;
    base->phase = 0;
    base->step = 0;
    base->stepArg = 0;
}

/* Switch the object into the fake state (damage volumes off, hit entry
 * inactive, COL0E_FLAG2_REAL cleared, mode 1) or back out of it (all three
 * reversed, mode 0), unless flags0 bit 1 (gone) is set; either way reset the
 * mode state bytes and set tint.w to 1. fake is retail's bool
 * (setFake__5cOl0eb). */
__attribute__((section(".text.cOl0e_setFake")))
void cOl0e_setFake(cOl0e *self, int fake)
{
    /* Retail reads flags0 with lwu and shifts it as a doubleword; an int
     * read: 2 words off. */
    /* == 1, as retail shares the constant 1 with the fake test; != 0: 4 words off */
    if (ol0e_flag0Bit(&self->base, 1) == 1)
        return;

    self->fake = fake;
    if (fake == 1) {
        if (self->damage != 0)
            cDamageUnit_SetDamageCollActive(self->damage, 0);
        if (self->hit != 0)
            self->hit->flags &= ~COL0E_HIT_ACTIVE;
        self->base.flags2 &= ~COL0E_FLAG2_REAL;
        ol0e_setMode(&self->base, 1);
    } else {
        if (self->damage != 0)
            cDamageUnit_SetDamageCollActive(self->damage, 1);
        if (self->hit != 0)
            self->hit->flags |= COL0E_HIT_ACTIVE;
        self->base.flags2 |= COL0E_FLAG2_REAL;
        ol0e_setMode(&self->base, 0);
    }
    self->base.tint.w = 1.0f;
}
