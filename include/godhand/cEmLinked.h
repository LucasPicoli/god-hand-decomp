/* include/godhand/cEmLinked.h - an enemy that can be pushed along by a linked object. */
#ifndef GODHAND_CEMLINKED_H
#define GODHAND_CEMLINKED_H

#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cloth.h"

#define EMLINK_MODE_FREE  0x100         /* no usable link */
#define EMLINK_MODE_HELD  0x500         /* pushed along by the link */

typedef struct cEmLinked {
    cEm00 base;                         /* 0x0000 */
    char unk1980[0x2130 - 0x1980];
    char work[0x5C];                    /* 0x2130 step work */
    int mode;                           /* 0x218C EMLINK_MODE_* */
    cVec push;                          /* 0x2190 */
    char unk21A0[0x10];
    cGameObj *link;                     /* 0x21B0 */
} cEmLinked;
typedef char cEmLinked_chk_work[((int)&((cEmLinked *)0)->work == 0x2130) ? 1 : -1];
typedef char cEmLinked_chk_link[((int)&((cEmLinked *)0)->link == 0x21B0) ? 1 : -1];

/* Steps the cloth: work is its CLOTH_INFO (0x104018), model its PEN_INFO records (0x1042D4). */
void func_00104010(void *self, void *work, void *model);

#endif
