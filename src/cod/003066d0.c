/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjBase.h"
#include "godhand/espSpawn.h"

/* A record's group as an int. With recs->group read in place, 68 words differ (of 90): the
 * loop's end value is then built on every pass instead of once at 0x306720. With recs->group in
 * place and no cast on unk74 below, 5 words differ. */
static __inline__ int espSpawn_getGroup(const espSpawn *rec)
{
    return rec->group;
}

/* Start the records of recs[0..num-1] in param's group (group 0 without param). */
__attribute__((section(".text.func_003066D0")))
int func_003066D0(unsigned int num, espSpawn *recs, cObj *owner, cObj *follow, cEffectParam *param,
                  int kind, int handle, unsigned short id)
{
    cObj *obj;
    espEmitter *h;
    espSpawnVt *vt;

    for (; num-- != 0; recs++) {
        /* Without param, the records of group 0. As an if / else that skips with continue, or as
         * continue on a ?: that tests param == 0 first, 50 words differ (of 90). The cast: retail
         * loads unk74 unsigned (0x30672C); without it 68 words differ. */
        if ((param == 0 && espSpawn_getGroup(recs) == 0) ||
            (param != 0 && param->unk74 == espSpawn_getGroup(recs))) {
            obj = owner;
            if (param != 0 && (param->flags & EFFECT_PARAM_EVENT_OWNER)) {
                obj = getEventObjPtr(recs->eventId);
            }
            if (obj == 0 && recs->lock != ESP_SPAWN_NO_OWNER &&
                recs->lock != ESP_SPAWN_LOCK_OWNER) {
                return 0;
            }
            h = func_00300458(recs->kind);
            if (h == 0) {
                return 0;
            }
            /* char *: the vtable's this-adjustment is in bytes */
            if (func_00303A30(h, recs, obj, follow, param, kind, handle, id) == 0 ||
                (vt = h->base.vt)->start((char *)h + vt->startDelta) == 0) {
                func_003005D8(h);
                return 0;
            }
        }
    }
    return 1;
}
