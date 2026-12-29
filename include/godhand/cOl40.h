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
#include "godhand/objField.h"

#define OL40_DEBRIS_NUM 20

typedef struct cOl40 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    struct cDamageTake *take[7];        /* 0x600 one per part */
    short partHp[7];                    /* 0x61C current, from D_00422F70 */
    short partHpMax[7];                 /* 0x62A maximum, from D_00422F70 */
    float partTimer[7];                 /* 0x638 frames until the part can be hit again */
    unsigned char unk654[7];            /* 0x654 cleared by func_00183980 */
    unsigned char unk65B[7];            /* 0x65B cleared by func_00183980 */
    short damage;                       /* 0x662 the last hit's strength (0x1847B8) */
    char unk664[0x670 - 0x664];
    cOmBreakDebris debris[OL40_DEBRIS_NUM]; /* 0x670 */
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

/* The parts' starting hit points (00183980.cc). */
extern const short D_00422F70[7];

static __inline__ void cOl40_setPartHp(cOl40 *self, unsigned int idx, short hp)
{
    if (idx < 7) {
        self->partHpMax[idx] = hp;
        self->partHp[idx] = hp;
    }
}

/* unk65B[0], nonzero once the whole object is broken (func_00185180 sets it, 0x1851A8). */
unsigned char cOl40_isDead(unsigned char *self);
/* The part damage. */
void func_001846D8(cOl40 *self);
/* One update each for parts 1 to 6. */
void func_00184A40(void *self);
void func_00184B60(void *self);
void func_00184CE0(void *self);
void func_00184E60(void *self);
void func_00184FE0(void *self);
void func_001850B0(void *self);
/* Break the whole object. */
void func_00185180(unsigned char *self);
/* Set the shake amplitudes from the hit strength. */
void func_00186598(void *self, float strength);

/* Shake part 5 and let the amplitudes decay. */
void func_00186398(cOl40 *self);

#endif /* GODHAND_COL40_H */
