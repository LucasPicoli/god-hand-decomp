/* include/godhand/cOmbe.h - cOmbe, the object the player and enemies throw.
 *
 * The class name is retail's: SetSpeed__5cOmbeP8cGameObjRC4cVec9OMBE_TYPE is
 * cOmbe::SetSpeed(cGameObj *, const cVec &, OMBE_TYPE). The field names are
 * ours. Only the fields cOmbe_SetSpeed writes are named; unknown spans stay
 * unkNNN. The record's size isn't checked here.
 */
#ifndef GODHAND_COMBE_H
#define GODHAND_COMBE_H

#include "godhand/cOmBase.h"
#include "godhand/cDamageGive.h"

typedef struct cOmbe {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cDamageGive *give0;                 /* 0x600 */
    char unk604[4];
    cDamageGive *give1;                 /* 0x608 */
    char unk60C[4];
    int kind;                           /* 0x610 the type SetSpeed was given */
    float life;                         /* 0x614 frames left: the cOmbe update counts it down
                                         * (0x1B978C) and goes to mode 1 once it is no
                                         * longer above 0 (0x1B9750, 0x1BB4E4) */
    float unk618;                       /* 0x618 */
    int unk61C;                         /* 0x61C */
    char unk620[4];
    float timer;                        /* 0x624 */
    float unk628;                       /* 0x628 */
    cGameObj *owner;                    /* 0x62C the thrower */
} cOmbe;

/* Start the thrown object for move type `type` (retail's OMBE_TYPE), moving
 * along speed; owner is the thrower. */
void cOmbe_SetSpeed(cOmbe *self, cGameObj *owner, const cVec *speed, int type);

#endif
