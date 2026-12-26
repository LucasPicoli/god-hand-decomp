/* sn-2.95.3-136 matched TU. */
#include "godhand/cDamageUnit.h"

/* Give the node's collision unit back to the manager and clear the node's hold on it. Returns 1. */
__attribute__((section(".text.func_001FCBA0")))
int func_001FCBA0(cDamageNode *self)
{
    cCollisionUnit *unit = self->unit;
    /* steering: with &D_005E8040 passed directly, 28 words differ (of 71) */
    cCollisionManager *manager = &D_005E8040;

    if (unit != 0) {
        cCollisionManager_release(manager, unit);
    }
    self->unit = 0;
    self->ready = 0;
    return 1;
}
