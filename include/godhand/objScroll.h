/* include/godhand/objScroll.h - retail's objScroll (type string "9objScroll"), a
 * cObj whose model's UVs scroll, and its setup record. */
#ifndef GODHAND_OBJSCROLL_H
#define GODHAND_OBJSCROLL_H

#include "godhand/cObj.h"

/* The scroll object's setup record. */
typedef struct ScrollSet {
    char unk00[0x34];
    union {
        int flags;                      /* 0x34 */
        unsigned char flagByte[4];
    } u;
    char unk38[6];
    unsigned short uvSpeedU;            /* 0x3E F16 */
    unsigned short uvSpeedV;            /* 0x40 F16 */
    char unk42[2];
    float life;                         /* 0x44 seconds */
    unsigned short fadeIn;              /* 0x48 F16 */
    char unk4A[2];
    float rot[3];                       /* 0x4C degrees */
} ScrollSet;

typedef struct objScroll {
    COBJ_FIELDS
    cVec unk310;                        /* 0x310 */
    ScrollSet *set;                     /* 0x320 */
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
