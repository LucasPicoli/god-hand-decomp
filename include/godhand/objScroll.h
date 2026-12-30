/* include/godhand/objScroll.h - retail's objScroll (type string "9objScroll"), a
 * cObj whose model's UVs scroll. Its setup record is the mesh descriptor, cMeshInfo. */
#ifndef GODHAND_OBJSCROLL_H
#define GODHAND_OBJSCROLL_H

#include "godhand/cObj.h"

typedef struct objScroll {
    COBJ_FIELDS
    cVec unk310;                        /* 0x310 */
    cMeshInfo *set;                     /* 0x320 */
    float uvSpeed[2];                   /* 0x324 */
    unsigned char unk32C;
    unsigned char unk32D;
    unsigned char unk32E;
    char unk32F;
    unsigned short unk330;
    char unk332[0xE];
    cVec startRot;                      /* 0x340 radians */
    unsigned int bits[1];               /* 0x350 */
} objScroll;

/* objScroll's init (0x3187D8). Returns 1. */
int objScroll_init(objScroll *self);

#endif
