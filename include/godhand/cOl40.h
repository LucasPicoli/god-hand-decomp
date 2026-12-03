/* include/godhand/cOl40.h - the breakable six-sided object.
 *
 * AllocInitObj183848_317CE0 allocates and clears 0x1CC0 bytes and constructs
 * them with func_00183848, which clears twenty 0x60-byte blocks from 0x670 up
 * to 0xDF0 and the two shake vectors. A hit shakes the object: func_00186598 sets the shake amplitudes from the
 * hit strength, func_00186398 applies them to part 5 and lets them decay.
 * func_00183980 sets it up: seven take volumes, the part hit points and the
 * shake rest pose. The class name is retail's type name; the field names are
 * ours. Offsets are exact.
 */
#ifndef GODHAND_COL40_H
#define GODHAND_COL40_H

#include "godhand/cOmBase.h"

typedef struct cOl40 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    struct cDamageTake *take[7];        /* 0x600 one per part */
    short partHp[7];                    /* 0x61C current, from D_00422F70 */
    short partHpMax[7];                 /* 0x62A maximum, from D_00422F70 */
    char unk638[0x654 - 0x638];
    unsigned char unk654[7];            /* 0x654 cleared by func_00183980 */
    unsigned char unk65B[7];            /* 0x65B cleared by func_00183980 */
    char unk662[0xDF0 - 0x662];
    cVec shakePos;                      /* 0xDF0 rest position of the shaken part */
    cVec shakeRot;                      /* 0xE00 rest rotation of the shaken part */
    float shakeY;                       /* 0xE10 height amplitude */
    float shakeRotX;                    /* 0xE14 x rotation amplitude */
    float shakeRotZ;                    /* 0xE18 z rotation amplitude */
    float shakePhase;                   /* 0xE1C 0 or pi at the hit, steps by pi/4 */
    char shadowWork[2][0x750];          /* 0xE20 cObjBase_KageInit's two shadow work areas; base.kageWork points here */
} cOl40;

typedef char cOl40_size_check[(sizeof(cOl40) == 0x1CC0) ? 1 : -1];

/* The part the shake moves. */
#define OL40_SHAKE_PART 5

/* Shake part 5 and let the amplitudes decay. */
void func_00186398(cOl40 *self);

#endif /* GODHAND_COL40_H */
