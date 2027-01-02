/* include/godhand/cOmThrow.h - an object the player can pick up and throw.
 *
 * cOmThrow extends cOmBase: the first 0x5E0 bytes are the cOmBase record.
 * Its child list entry 0 is the body that SetThrow and SetFall re-aim. The
 * record's size is not known; only the fields its methods use are named.
 */
#ifndef GODHAND_COMTHROW_H
#define GODHAND_COMTHROW_H

#include "godhand/cOmBase.h"
#include "godhand/cDamageGive.h"

struct cGameObj;

typedef struct cOmThrow {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cDamageGive *give;                  /* 0x600 released by func_001C8DD8 */
    int sphereId;                       /* 0x604 SetParent's collision sphere; -1 once give
                                         * is released */
    char unk608[0x610 - 0x608];
    cVec vel;                           /* 0x610 x, y, z: throw velocity; (0, 0.065, 0) to fall */
    float life;                         /* 0x620 frames left: 90 or 15 */
    char unk624[0x628 - 0x624];
    float unk628;                       /* 0x628 frames before the flight starts to fall
                                         * (func_001C8288, 0x1C8388) */
    char unk62C[0x630 - 0x62C];
    cVec bodyAnchor;                    /* 0x630 x, y, z copied to the body's anchor */
    unsigned char unk640;               /* 0x640 1 once LineObjB_checkWaterHit finds water;
                                         * cleared by SetParent and SetThrow */
    char unk641[3];
    struct cGameObj *parent;            /* 0x644 SetParent's parent; cleared by SetThrow and
                                         * SetFall */
} cOmThrow;

typedef char cOmThrow_chk_give[((int)&((cOmThrow *)0)->give == 0x600) ? 1 : -1];
typedef char cOmThrow_chk_sphere[((int)&((cOmThrow *)0)->sphereId == 0x604) ? 1 : -1];
typedef char cOmThrow_chk_vel[((int)&((cOmThrow *)0)->vel == 0x610) ? 1 : -1];
typedef char cOmThrow_chk_life[((int)&((cOmThrow *)0)->life == 0x620) ? 1 : -1];
typedef char cOmThrow_chk_anchor[((int)&((cOmThrow *)0)->bodyAnchor == 0x630) ? 1 : -1];
typedef char cOmThrow_chk_parent[((int)&((cOmThrow *)0)->parent == 0x644) ? 1 : -1];

/* Throw it with velocity v: enter phase 1 and clear parent. With a body (child 0), put the
 * body back at bodyAnchor, turned a random 0 to 60 degrees about z, and clear unk640. */
void cOmThrow_SetThrow(cOmThrow *self, const cVec *v);

/* End a throw (func_001C8288, func_001C86E8 and func_001C8930 call it): release give, then
 * die through cOmBase_dieCommon when unk640 is set, or call vtable entry 20 otherwise.
 * cOmThrow's own table holds the pure-virtual stub func_0031DE70 there. */
void func_001C8DD8(cOmThrow *self);

/* Notes in unk640 that the object is over water (0017d488.c). */
void LineObjB_checkWaterHit(cOmThrow *self);

#endif /* GODHAND_COMTHROW_H */
