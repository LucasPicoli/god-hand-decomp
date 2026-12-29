/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"

/* The nearest enemy (actor id 0x200 to 0x27F) that is alive, within 2 of pos in height, within
 * range on the ground plane and within angle of heading dir, and whose canAnger method returns
 * nonzero; 0 when there is none. The later one in the list wins a tie. */
__attribute__((section(".text.cEmManage_SetEmAnger")))
struct cGameObj *cEmManage_SetEmAnger(cEmManage *self, cVec *pos, float dir, float range,
                                      float angle)
{
    cEmSlot *slot;
    struct cGameObj *best = 0;
    float bestD = range * range;

    for (slot = self->list.top; slot != 0; slot = slot->next) {
        /* (cGameObj *): a listed enemy starts with cGameObj's fields */
        struct cGameObj *em = (struct cGameObj *)slot->em;
        /* Steering: the height limit is a local set in the loop; retail loads it once, ahead of
         * the loop (0x291BE4). With 2.0f in the test 90 of 110 words differ; set before the loop,
         * 14. */
        float height = 2.0f;
        float d;
        float dy;
        float t;

        if (em == 0)
            continue;
        if ((cGameObj_idInRange(em, 0x200, 0x300) & 0xFF) == 0)
            continue;
        /* through the helper for retail's slti/xori pair (0x291C18); with the test written here
         * the code is 109 for 110 instructions */
        if (cGameObj_actorIdFrom280(em))
            continue;
        if (em->hp <= 0)
            continue;
        /* On its own line, here and for t: with either absf inside its test, 109 for 110
         * instructions. */
        dy = pos->y - em->pos->y;
        dy = absf(dy);
        if (height < dy)
            continue;
        d = capVu0MagnitudeSqXZ(&pos->x, &em->pos->x);
        if (range * range < d)
            continue;
        t = Turn_dest(&pos->x, dir, &em->pos->x, 3.1415927f);
        t = absf(t);
        if (angle < t)
            continue;
        /* (char *): the method table's deltas are in bytes */
        if (cGameObj_vt(em)->canAnger((char *)em + cGameObj_vt(em)->canAngerDelta) == 0)
            continue;
        if (d <= bestD) {
            bestD = d;
            best = em;
        }
    }
    return best;
}
