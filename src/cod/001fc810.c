/* sn-2.95.3-136 matched TU. */
/* func_001FC810: when the node's collision unit is live, sort the unit's hit list by ascending
 * squared distance, then copy its live units into out, returning once max are stored. The list and
 * the distances are filled by func_002B8F48 (0x2B9BA4-0x2B9D00). max is checked after a unit is
 * stored. out isn't terminated here. */
#include "godhand/cDamageUnit.h"

/* Steering: an int getter; with num read directly everywhere, 90 for 93 instructions (the loop
 * bounds of the sort and of the copy are the reads that need it). */
static inline int cCollisionHits_size(const cCollisionHits *self)
{
    return self->num;
}

/* The unit at i, or 0 past the end. */
static inline cCollisionUnit *cCollisionHits_get(const cCollisionHits *self, unsigned int i)
{
    if (i >= cCollisionHits_size(self))
        return 0;
    return self->unit[i];
}

static inline int cCollisionUnit_isLive(const cCollisionUnit *self)
{
    return (self->flags & COLL_UNIT_FLAGS_MASK) == COLL_UNIT_FLAGS_LIVE;
}

/* The size >= 2 test is retail's; without it, 89 for 93 instructions. */
__attribute__((section(".text.func_001FC810")))
void func_001FC810(cDamageNode *self, cCollisionUnit **out, unsigned short max)
{
    cCollisionUnit *unit;
    cCollisionHits *hits;
    unsigned short n;
    unsigned int i;
    unsigned int j;
    int k;

    unit = self->unit;
    n = 0;
    if (unit == 0 || !cCollisionUnit_isLive(unit))
        return;
    hits = &unit->hits;
    if (cCollisionHits_size(hits) <= 0)
        return;
    if (cCollisionHits_size(hits) >= 2) {
        for (i = 0; i < cCollisionHits_size(hits) - 1; i++) {
            for (j = i; j < cCollisionHits_size(hits); j++) {
                if (hits->dist[i] > hits->dist[j]) {
                    cCollisionUnit *u = hits->unit[i];
                    float d = hits->dist[i];

                    hits->unit[i] = hits->unit[j];
                    hits->dist[i] = hits->dist[j];
                    hits->unit[j] = u;
                    hits->dist[j] = d;
                }
            }
        }
    }
    /* self->unit is read again on each pass, as retail does; with hits in this loop, 84
     * instructions for 93. */
    for (k = 0; k < cCollisionHits_size(&self->unit->hits); k++) {
        cCollisionUnit *e = cCollisionHits_get(&self->unit->hits, k);

        /* Steering: without the == 1, 92 for 93 instructions. */
        if (e != 0 && cCollisionUnit_isLive(e) == 1) {
            out[n++] = e;
            if (n >= max)
                return;
        }
    }
}
