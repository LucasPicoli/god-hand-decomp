/* sn-2.95.3-136 matched TU. */
#include "godhand/cWorldLight.h"

/* The current slot's fog entry for self->areaId. The slot is
 * fadeSlot while a fade runs, else unk16288. Returns 0 when that slot is
 * empty or has no entries, when there is no area table, or when areaId is 0
 * (which also clears areaIdPrev). When areaId equals areaIdPrev it returns
 * the cached entry areaIdx; otherwise it records areaId in areaIdPrev, finds
 * areaId in areaTbl and then in the slot, caches the entry's index in
 * areaIdx and returns it, or returns 0 if either search fails. areaIdPrev
 * is set before the search, so after a failed search the next call with the
 * same areaId returns ent[areaIdx] from the last search that succeeded. */
__attribute__((section(".text.cWorldLight_getAreaFog")))
cWorldLightSlotEnt *cWorldLight_getAreaFog(cWorldLight *self)
{
    int idx;
    unsigned int i;
    unsigned int j;

    idx = self->unk16288;
    if (self->flags & WORLDLIGHT_FLAG_FADING) {
        idx = self->fadeSlot;
    }
    if (self->stage.slot[idx] == 0) {
        return 0;
    }
    if (self->areaTbl == 0) {
        return 0;
    }
    if (self->stage.slot[idx]->num == 0) {
        return 0;
    }
    if (self->areaId == 0) {
        self->areaIdPrev = 0;
        return 0;
    }
    if (self->areaIdPrev == self->areaId) {
        return &self->stage.slot[idx]->ent[self->areaIdx];
    }
    self->areaIdPrev = self->areaId;
    for (i = 0; i < self->areaTbl->num; i++) {
        if (self->areaId == self->areaTbl->ent[i].id) {
            for (j = 0; j < self->stage.slot[idx]->num; j++) {
                if (self->areaTbl->ent[i].id == self->stage.slot[idx]->ent[j].id) {
                    self->areaIdx = j;
                    return &self->stage.slot[idx]->ent[j];
                }
            }
        }
    }
    return 0;
}
