/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, fp_hazard_rules mtc1 */
#include "godhand/cOmSub.h"

/* Start a shake: frames and period, then the amplitude on each axis. */
__attribute__((section(".text.cOmSub_setVibration")))
void cOmSub_setVibration(cOmSub *self, unsigned int frames, unsigned int period, float x, float y,
                         float z)
{
    self->flags |= COMSUB_F_VIBRATE;
    /* both barriers keep retail's order: flag, frames, then the int-to-float of period; without either the stores interleave */
    do {
    } while (0);
    self->vibFrames = (int)frames;
    do {
    } while (0);
    self->vibPeriod = (int)period;
    self->vibX = x;
    self->vibY = y;
    self->vibZ = z;
}
