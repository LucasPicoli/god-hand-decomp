/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, fp_hazard_rules mtc1 */
#include "godhand/cOmSub.h"

/* Start a shake: frames and period, then the amplitude on each axis. */
__attribute__((section(".text.cOmSub_setVibration")))
void cOmSub_setVibration(cOmSubVib *self, int frames, int period, float x, float y, float z)
{
    self->base.flags |= COMSUB_F_VIBRATE;
    /* both barriers keep retail's order: flag, frames, then the int-to-float of period; without either the stores interleave */
    do {
    } while (0);
    self->vibFrames = frames;
    do {
    } while (0);
    self->vibPeriod = period;
    self->vibX = x;
    self->vibY = y;
    self->vibZ = z;
}
