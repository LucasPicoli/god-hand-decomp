/* sn-2.95.3-136 matched TU. */

#include "godhand/turnObj.h"

extern void cObj_setFloatAndVec(TurnObj *self, float angle);

/* Advance the angle by step, clamp it against limit (above it for a positive limit, below it
 * otherwise), then apply it. */
__attribute__((section(".text.TurnObj_addAngleClamped")))
void TurnObj_addAngleClamped(TurnObj *self, float step, float limit)
{
    self->angle += step;
    if (limit > 0.0f) {
        if (self->angle > limit) {
            self->angle = limit;
        }
    } else {
        if (self->angle < limit) {
            self->angle = limit;
        }
    }
    cObj_setFloatAndVec(self, self->angle);
}
