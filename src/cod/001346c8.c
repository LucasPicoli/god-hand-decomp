/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"

/* The unit of owner in the manager's list, or 0. */
__attribute__((section(".text.func_001346C8")))
cCollisionSolidManageUnit *func_001346C8(cCollisionSolidManage *self, struct cGameObj *owner)
{
    cCollisionSolidManageUnit *unit;

    if (owner == 0) {
        return 0;
    }
    for (unit = self->first; unit != 0; unit = unit->next) {
        if (unit->owner == owner) {
            break;
        }
    }
    return unit;
}
