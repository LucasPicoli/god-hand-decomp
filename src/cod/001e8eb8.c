/* sn-2.95.3-136 matched TU. */
#include "godhand/Slot2.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/turnObj.h"

#define FULL_TURN  360.0f

/* Picks the ring entry that the angle falls in and stores it with its two
 * neighbours (wrapping at both ends). */
__attribute__((section(".text.Ring_pickByAngle")))
void Ring_pickByAngle(Slot2Reel *self)
{
    unsigned int idx;
    /* (TurnObj *): a reel starts with the fields of one */
    float angle = func_001E9078((TurnObj *)self);
    idx = fptoui(angle / (FULL_TURN / self->num));
    if (idx == self->num - 1) {
        self->sym[0] = self->strip[0];
    } else {
        self->sym[0] = self->strip[idx + 1];
    }
    self->sym[1] = self->strip[idx];
    if (idx == 0) {
        self->sym[2] = self->strip[self->num - 1];
    } else {
        self->sym[2] = self->strip[idx - 1];
    }
}
