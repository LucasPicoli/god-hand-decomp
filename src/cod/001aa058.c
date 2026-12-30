/* sn-2.95.3-136 matched TU. */
#include "godhand/player.h"

/* Follow the hit position of a linked collision record: when the object has a
 * link (0x604) whose record (looked up with the key at 0x618) has the type
 * bits 0x203 equal to 3, take the position from its shape (virtual call 8 on
 * the shape at 0x34 of the record, vtable at 0x100), copy it to 0x630, lower
 * the height by 2 and keep it at least 0.5 above the player's feet position
 * (virtual call 16). Returns the position at 0x620. Without a link return the
 * object's own virtual call 16. */

typedef struct VObj {
    char unk000[0x214];
    cVtEnt *vt;                          /* 0x214 */
} VObj;

typedef struct ShapeRec {
    char unk000[0x100];
    cVtEnt *vt;                          /* 0x100 */
} ShapeRec;

typedef struct HitRec {
    unsigned int type;                  /* 0x00 */
    char unk04[0x30];
    ShapeRec *shape;                    /* 0x34 */
} HitRec;

typedef struct FollowObj {
    char unk000[0x214];
    cVtEnt *vt;                          /* 0x214 */
    char unk218[0x3EC];
    void *link;                         /* 0x604 */
    char unk608[0x10];
    int key;                            /* 0x618 */
    char unk61C[0x14];
    float pos[3];                       /* 0x630 */
} FollowObj;

#define HIT_TYPE_MASK   0x203
#define HIT_TYPE_BOTH   0x3
#define VT_SHAPE_POS    8
#define VT_OBJ_POS      16
#define DROP_HEIGHT     2.0f
#define FLOOR_OFFSET    0.5f




__attribute__((section(".text.FollowObjB_getHitPos")))
void *FollowObjB_getHitPos(FollowObj *self)
{
    HitRec *hit;
    float *src;
    float *dst;
    float floor;
    if (self->link != 0) {
        hit = func_001FD8D8(self->link, self->key);
        if (hit != 0 && ((hit->type & HIT_TYPE_MASK) ^ HIT_TYPE_BOTH) == 0) {
            ShapeRec *shape = hit->shape;
            cVtEnt *ent = &shape->vt[VT_SHAPE_POS];
            dst = self->pos;
            /* cast: cVtEnt's pfn is untyped; the method returns the position */
            src = ((float *(*)(void *))ent->pfn)((char *)shape + ent->delta);
            if (dst != src) {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
            }
            self->pos[1] = self->pos[1] - DROP_HEIGHT;
            floor = FLOOR_OFFSET;
            {
                VObj *pl = (VObj *)Getplayer();
                cVtEnt *pe = &pl->vt[VT_OBJ_POS];
                /* cast: cVtEnt's pfn is untyped; the method returns the position */
                src = ((float *(*)(void *))pe->pfn)((char *)pl + pe->delta);
            }
            if (self->pos[1] < src[1] + floor) {
                VObj *pl = (VObj *)Getplayer();
                cVtEnt *pe = &pl->vt[VT_OBJ_POS];
                /* cast: cVtEnt's pfn is untyped; the method returns the position */
                src = ((float *(*)(void *))pe->pfn)((char *)pl + pe->delta);
                self->pos[1] = src[1] + floor;
            }
            return dst;
        }
    }
    {
        cVtEnt *e = &self->vt[VT_OBJ_POS];
        /* cast: cVtEnt's pfn is untyped; the method returns the position */
        return ((void *(*)(void *))e->pfn)((char *)self + e->delta);
    }
}
