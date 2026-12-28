/* include/godhand/cEmLinked.h - an enemy that can be pushed along by a linked object. */
#ifndef GODHAND_CEMLINKED_H
#define GODHAND_CEMLINKED_H

#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cloth.h"

typedef struct cEmLinked {
    cEm00 base;                         /* 0x0000 */
    char unk1980[0x2130 - 0x1980];
    CLOTH_INFO cloth;                   /* 0x2130; the link sets its drift (0x2190) */
    cGameObj *link;                     /* 0x21B0 */
} cEmLinked;
typedef char cEmLinked_chk_cloth[((int)&((cEmLinked *)0)->cloth == 0x2130) ? 1 : -1];
typedef char cEmLinked_chk_link[((int)&((cEmLinked *)0)->link == 0x21B0) ? 1 : -1];

#endif
