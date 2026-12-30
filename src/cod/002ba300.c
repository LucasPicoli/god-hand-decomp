/* sn-2.95.3-136 matched TU. */
#include "godhand/cDamageUnit.h"

/* Put unit on the live list unless it is already there, and return it. The name is our guess. */
static __inline__ cCollisionUnit *cCollisionManager_link(cCollisionManager *pool,
                                                         cCollisionUnit *unit)
{
    cCollisionUnit *p;

    for (p = pool->head; p != 0; p = p->next) {
        if (p == unit) {
            return unit;
        }
    }
    unit->next = pool->head;
    pool->head = unit;
    return unit;
}

/* Take the first free unit of pool: set it up through methods 4 and 7 and put it on the live
 * list. Returns it, or 0 when no unit is free or method 7 returns 0. */
__attribute__((section(".text.create")))
cCollisionUnit *create(cCollisionManager *pool, int kind)
{
    unsigned int i;
    cCollisionUnit *unit;

    for (i = 0; i < pool->num; i++) {
        /* cast: units is stepped in bytes, unitSize of them per unit */
        unit = (cCollisionUnit *)(pool->units + pool->unitSize * i);
        if (unit->flags & COLL_UNIT_FLAGS_IN_USE) {
            continue;
        }
        /* casts: pfn is a void *, delta counts bytes */
        ((void (*)(void *, cCollisionUnit *, int, unsigned int))
             pool->vt[CCOLLISION_MANAGER_SETUP].pfn)(
            (char *)pool + pool->vt[CCOLLISION_MANAGER_SETUP].delta, unit, pool->unitSize, i);
        /* casts: as in the call above */
        if (((int (*)(void *, cCollisionUnit *, int))pool->vt[CCOLLISION_MANAGER_TAKE].pfn)(
                (char *)pool + pool->vt[CCOLLISION_MANAGER_TAKE].delta, unit, kind) == 0) {
            return 0;
        }
        return cCollisionManager_link(pool, unit);
    }
    return 0;
}
