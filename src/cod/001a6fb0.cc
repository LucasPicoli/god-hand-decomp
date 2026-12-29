/* sn-2.95.3-136 matched TU. */

extern "C" {

#include "godhand/obj1A6F00.h"

/* For each of parts 1 to 31 that exists: take the change of its anchor's z
 * since prevZ as its velocity and save z in prevZ; take 0.1 off the velocity
 * when z is above 0, add 0.1 when below; add the velocity to z, then set z to
 * 0 and clear the part's unk748 byte. Then sets unk748[0] and unk768. */
__attribute__((section(".text.func_001A6FB0")))
void func_001A6FB0(Obj1A6F00 *self)
{
    unsigned int i;
    cOmBase *p;

    /* unsigned: retail tests with sltiu (int: 1 word differs). */
    for (i = 1; i < 32; i++) {
        p = cOmBase_childAtRange(&self->base, i, 0);
        if (p != 0) {
            self->velZ[i] = p->anchor->z - self->prevZ[i];
            self->prevZ[i] = p->anchor->z;
            if (p->anchor->z > 0.0f) {
                self->velZ[i] -= 0.1f;
            }
            if (p->anchor->z < 0.0f) {
                self->velZ[i] += 0.1f;
            }
            /* Retail stores the sum, then overwrites it with 0. */
            p->anchor->z += self->velZ[i];
            p->anchor->z = 0.0f;
            self->unk748[i] = 0;
        }
    }
    self->unk748[0] = 1;
    self->unk768 = 1;
}

}
