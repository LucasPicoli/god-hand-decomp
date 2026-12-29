/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, fp_hazard_rules mtc1 */
#include "godhand/cOmSub.h"

/* Start a shake: frames and period, then the amplitude on each axis. */
__attribute__((section(".text.cOmSub_setVibration")))
void cOmSub_setVibration(cOmSub *self, unsigned int frames, unsigned int period, float x, float y,
                         float z)
{
    self->flags |= COMSUB_F_VIBRATE;
    /* Only to match: both barriers keep retail's order: flag, frames, then the int-to-float of
     * period. Without them 12 words differ (of 15), without the first 9, without the second 7;
     * the plain statements match in none of their 720 orders. */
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
