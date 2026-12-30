/* sn-2.95.3-136 matched TU. */
extern "C" {
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cOmHitVolume.h"

/* A hit volume's override of func_001B7EA8: cOm49's table D_00427148 has this function at
 * 0x4271C4, where cOmBase's table D_00428A20 has func_001B7EA8 (0x428A9C). It turns it to rot
 * through that one; unless flags0 bit 1 is set, it then clears the skip bits (CPARTS_NO_LOCAL,
 * CPARTS_NO_PARENT) of children 1 up to the table count and the part count, rebuilds the parts
 * (cModel_calcParts) and sets the bits again. */
__attribute__((section(".text.func_001C3988")))
void func_001C3988(cOmHitVolume *self, cVec *rot)
{
    int frame[3];                       /* cOmBase_childAtRangeFrame's count store, sp+0 */
    int i;
    long flags;

    func_001B7EA8(&self->base, rot);
    /* unsigned: retail zero-extends the word (lwu, dsra), as in cOmBase_canCarry */
    flags = (unsigned int)self->base.flags0;
    if (((flags >> 1) & 1) == 0) {
        for (i = 1; i < self->count && i < self->base.partNum; i++) {
            cOmBase_childAtRangeFrame(&self->base, frame, i, 0)->partFlags &= ~CPARTS_NO_LOCAL;
            cOmBase_childAtRangeFrame(&self->base, frame, i, 0)->partFlags &= ~CPARTS_NO_PARENT;
        }
        /* cast: cOmBase begins with cModel's fields */
        cModel_calcParts((struct cModel *)self);
        for (i = 1; i < self->count && i < self->base.partNum; i++) {
            cOmBase_childAtRangeFrame(&self->base, frame, i, 0)->partFlags |= CPARTS_NO_LOCAL;
            cOmBase_childAtRangeFrame(&self->base, frame, i, 0)->partFlags |= CPARTS_NO_PARENT;
        }
    }
}

}
