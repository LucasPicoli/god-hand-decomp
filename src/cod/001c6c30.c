/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmSub.h"

#define SUBREC_TYPE_DEFAULT 2
#define SUBREC_ARG_DEFAULT  0x10

/* Initialise the record: default type and argument, zero the two offset
 * vectors apart from their height, copy the centre in and run the two setup calls. */
__attribute__((section(".text.SubRec_initCenter")))
void SubRec_initCenter(cOmSub *self, const cVec *center, float highY, float lowY, float extra)
{
    cVec *lo;
    cVec *hi;
    cVec *dst;

    self->type = SUBREC_TYPE_DEFAULT;
    self->flags = SUBREC_ARG_DEFAULT;
    self->mode = 0;
    lo = &self->movePos;
    self->movePos.x = 0.0f;
    lo->y = lowY;
    lo->z = 0.0f;
    hi = &self->unkF0;
    self->unkF0.x = 0.0f;
    hi->y = highY;
    hi->z = 0.0f;
    dst = &self->unk50;
    if (dst != center) {
        self->unk50.x = center->x;
        dst->y = center->y;
        dst->z = center->z;
    }
    self->unk154 = extra;
    func_001C7138(self);
    func_001C7310(self);
}
