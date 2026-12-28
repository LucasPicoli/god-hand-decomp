/* sn-2.95.3-136 matched TU. */
#include "godhand/cDamageUnit.h"

/* cCollisionManager_release, called through the vtable (slot 6: 0x44BA9C and
 * 0x44BAE4). Nothing when unit is 0. */
__attribute__((section(".text.func_002BAE98")))
void func_002BAE98(cCollisionManager *self, cCollisionUnit *unit)
{
    if (unit != 0) {
        cCollisionManager_release(self, unit);
    }
}
