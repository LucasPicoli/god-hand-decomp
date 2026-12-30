/* sn-2.95.3-136 matched TU. */

#include "godhand/cDamageUnit.h"

#define REC_FLAG_USED   0x001
#define REC_FLAG_SKIP   0x200

/* Hand every used, not skipped record to the pool's handler. */
__attribute__((section(".text.RecPool_dispatchUsed")))
void RecPool_dispatchUsed(cCollisionManager *self)
{
    unsigned int i;
    char *rec;

    if (self->units != 0) {
        for (i = 0; i < self->num; i++) {
            rec = self->units + self->unitSize * i;
            if (((*(unsigned int *)rec & (REC_FLAG_USED | REC_FLAG_SKIP)) ^ REC_FLAG_USED) == 0)
                /* cast: cVtEnt's pfn is untyped */
                ((void (*)(void *, void *))self->vt[CCOLLISION_MANAGER_RELEASE].pfn)(
                    (char *)self + self->vt[CCOLLISION_MANAGER_RELEASE].delta, rec);
        }
    }
}
