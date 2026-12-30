/* sn-2.95.3-136 matched TU. */
#include "godhand/player.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cOm59.h"
#include "godhand/cGameObj.h"

/* Follow the hit position of a linked collision record: when the object has a
 * link (0x604) whose record (looked up with the key at 0x618) has the type
 * bits 0x203 equal to 3, take the position from its shape (virtual call 8 on
 * the shape at 0x34 of the record, vtable at 0x100), copy it to 0x630, lower
 * the height by 2 and keep it at least 0.5 above the player's feet position
 * (getPos). Returns the position at 0x630. Without a link return the
 * object's own getPos. */

#define HIT_TYPE_MASK   0x203
#define HIT_TYPE_BOTH   0x3
#define VT_SHAPE_POS    8
#define DROP_HEIGHT     2.0f
#define FLOOR_OFFSET    0.5f

__attribute__((section(".text.FollowObjB_getHitPos")))
void *FollowObjB_getHitPos(cOm59 *self)
{
    cCollisionUnit *hit;
    float *src;
    float *dst;
    float floor;
    if (self->take != 0) {
        hit = func_001FD8D8(self->take, self->takeId);
        if (hit != 0 && ((hit->flags & HIT_TYPE_MASK) ^ HIT_TYPE_BOTH) == 0) {
            cCollisionShape *shape = hit->shape;
            cVtEnt *ent = &shape->vt[VT_SHAPE_POS];
            dst = (float *)&self->followPos; /* (float *): copied by component through pointers */
            /* cast: cVtEnt's pfn is untyped; the method returns the position */
            src = ((float *(*)(void *))ent->pfn)((char *)shape + ent->delta);
            if (dst != src) {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
            }
            self->followPos.y = self->followPos.y - DROP_HEIGHT;
            floor = FLOOR_OFFSET;
            /* (float *): read by component through src, as the shape's position above */
            src = (float *)cGameObj_vLockOn(Getplayer());
            if (self->followPos.y < src[1] + floor) {
                src = (float *)cGameObj_vLockOn(Getplayer());
                self->followPos.y = src[1] + floor;
            }
            return dst;
        }
    }
    /* (cGameObj *): cOmBase starts with cGameObj's fields but has no member for it */
    return cGameObj_vLockOn((cGameObj *)self);
}
