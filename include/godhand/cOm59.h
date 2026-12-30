/* include/godhand/cOm59.h - cOm59, a breakable map object.
 *
 * Its method table is D_00427CF0: func_001A9A30 sets it up, cOmBase_switchOff
 * switches it off and its move (func_001AA188) reaches func_001AAB10, which
 * breaks it. Offsets are exact; unknown spans stay unkNNN.
 */
#ifndef GODHAND_COM59_H
#define GODHAND_COM59_H

#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cDamageGive.h"
#include "godhand/cCollisionScroll.h"

typedef struct cOm59 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x604 - 0x5E0];
    cDamageTake *take;                  /* 0x604 */
    cDamageGive *give;                  /* 0x608 */
    cCollisionScrollSolid *coll[3];     /* 0x60C scroll-collision boxes */
    int takeId;                         /* 0x618 */
    int giveSphereId;                   /* 0x61C */
    int giveBoxId;                      /* 0x620 */
    char unk624[0x630 - 0x624];
    cVec followPos;                     /* 0x630 the hit position FollowObjB_getHitPos returns */
    char unk640[0x9A0 - 0x640];
    int unk9A0;                         /* 0x9A0 */
    int unk9A4;                         /* 0x9A4 */
    char unk9A8[0x9D0 - 0x9A8];
    unsigned int killFlags;             /* 0x9D0 bit 31: kill with the fade-out mode, set
                                         * when it breaks or is switched off */
    char unk9D4[0x9EC - 0x9D4];
    int effKind0;                       /* 0x9EC first idle effect, 0x4E2 for none */
    int effId0;                         /* 0x9F0 0x101 for none */
    int effKind1;                       /* 0x9F4 second idle effect */
    int effId1;                         /* 0x9F8 */
} cOm59;

#endif
