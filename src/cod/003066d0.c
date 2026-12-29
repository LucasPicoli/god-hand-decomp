/* sn-2.95.3-136 matched TU. */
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
int func_003066D0(int num, espSpawn *recs, cObj *owner, cObj *follow, cEffectParam *param,
                  int kind, int handle, unsigned short id)
{
    cObj *obj;
    espPooled *h;
    unsigned int left = num;            /* as int, 4 words differ (of 90); retail's end value
                                         * is 0xFFFFFFFF (0x306720) */

    for (; left-- != 0; recs++) {
        /* Without param, the records of group 0. As an if / else that skips with continue, or as
         * continue on a ?: that tests param == 0 first, 50 words differ (of 90). The cast: retail
         * loads unk74 unsigned (0x30672C); without it 68 words differ. */
        if ((param == 0 && espSpawn_getGroup(recs) == 0) ||
            (param != 0 && (unsigned char)param->unk74 == espSpawn_getGroup(recs))) {
            obj = owner;
            if (param != 0 && (param->flags & EFFECT_PARAM_EVENT_OWNER)) {
                /* getEventObjPtr returns the object's address as an int */
                obj = (cObj *)getEventObjPtr(recs->eventId);
            }
            if (obj == 0 && recs->lock != ESP_SPAWN_NO_OWNER &&
                recs->lock != ESP_SPAWN_LOCK_OWNER) {
                return 0;
            }
            h = func_00300458(recs->kind);
            if (h == 0) {
                return 0;
            }
            /* char *: the vtable's this-adjustment is in bytes, and func_003005D8 takes
             * char * (002909b8.c) */
            if (func_00303A30(h, recs, obj, follow, param, kind, handle, id) == 0 ||
                h->vt->start((char *)h + h->vt->startDelta) == 0) {
                /* (char *): func_003005D8 takes the emitter as bytes */
                func_003005D8((char *)h);
                return 0;
            }
        }
    }
    return 1;
}
