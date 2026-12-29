/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmSub.h"

extern void func_001C7310(cOmSub *self);
extern void cOmSub_setReverse(cOmSub *self, int on);

/* Initialise a sub-object: byte header, scale from the unsigned count, two positions, two sizes (each stored twice), then run the two setup calls and clear the reverse flag. */
__attribute__((section(".text.SubInit_init")))
void SubInit_init(cOmSub *self, unsigned int count, const cVec *a, const cVec *b, float w, float h,
                  unsigned int arg)
{
    self->flags = arg;
    self->type = 0;
    self->mode = 0;
    self->length = (float)count;
    cVec_copy3(&self->movePos, a);
    cVec_copy3(&self->moveRot, b);
    self->endA = w;
    self->endB = h;
    self->curA = w;
    self->curB = h;
    func_001C7138(self);
    func_001C7310(self);
    cOmSub_setReverse(self, 0);
}
