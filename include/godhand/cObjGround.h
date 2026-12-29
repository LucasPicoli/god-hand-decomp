/* include/godhand/cObjGround.h - the object with a ground effect and a wall effect and a motion
 * node that follows it: func_002E64B0 sets it up, func_002E6868 steps it. */
#ifndef GODHAND_COBJGROUND_H
#define GODHAND_COBJGROUND_H

#include "godhand/cNode.h"
#include "godhand/cObjSimple.h"
#include "godhand/cVecType.h"

/* cObjGround.ground bits. */
#define GROUND_ON    0x1                /* on the ground (read as a bitfield in 002e6868.c) */
#define GROUND_FADE  0x4                /* start the fade (set 0x2E66E0, cleared 0x2E6928) */

/* The object a link at 0x120 points to. */
typedef struct cObjLink {
    char unk00[8];
    float factor;                       /* 0x08 */
    cObjSimple *owner;                  /* 0x0C */
    int flags;                          /* 0x10 LINK_* */
} cObjLink;

/* The parameter block at cObjGround.param, as func_002E64B0 copies it. */
typedef struct cObjGroundParam {
    char unk000[0x12E];
    unsigned char modelNo;              /* 0x12E */
    char unk12F[0x13C - 0x12F];
    float ofsX;                         /* 0x13C */
    float ofsY;                         /* 0x140 */
    char unk144[0x16C - 0x144];
    unsigned int groundMode;            /* 0x16C */
    unsigned int wallMode;              /* 0x170 */
    unsigned char disabled;             /* 0x174 */
    char unk175[0x18C - 0x175];
    signed char gndKind;                /* 0x18C */
    unsigned char gndNo;                /* 0x18D */
    signed char wallKind;               /* 0x18E */
    unsigned char wallNo;               /* 0x18F */
    unsigned char fadeInit;             /* 0x190 */
    unsigned char c5;                   /* 0x191 */
    unsigned char c6;                   /* 0x192 */
    char unk193[0x293 - 0x193];
    unsigned char keepAlpha;            /* 0x293 nonzero: don't start at full alpha */
} cObjGroundParam;

typedef char cObjGroundParam_chk_keep[((int)&((cObjGroundParam *)0)->keepAlpha) == 0x293 ? 1 : -1];

typedef struct cObjGround {
    cNode base;                         /* 0x000 */
    char unk0F4[0x110 - 0xF4];
    cObjGroundParam *param;             /* 0x110 */
    char unk114[0x11C - 0x114];
    unsigned int flags;                 /* 0x11C */
    cObjLink *link;                     /* 0x120 0 when none */
    char unk124[0x188 - 0x124];
    float color[4];                     /* 0x188 copied to the motion node's tint */
    char unk198[0x238 - 0x198];
    short alpha;                        /* 0x238 */
    char unk23A[0x24C - 0x23A];
    unsigned char fadeLen;              /* 0x24C */
    unsigned char fadePos;              /* 0x24D */
    char unk24E[0x2B0 - 0x24E];
    cObjSimple *mot;                    /* 0x2B0 motion node, 0 when none */
    int modelNo;                        /* 0x2B4 */
    char unk2B8[0x2C0 - 0x2B8];
    cVec ofs;                           /* 0x2C0 */
    signed char gndKind;                /* 0x2D0 -1 or the ground effect kind */
    unsigned char gndNo;                /* 0x2D1 */
    signed char wallKind;               /* 0x2D2 -1 or the wall effect kind */
    unsigned char wallNo;               /* 0x2D3 */
    unsigned int groundMode;            /* 0x2D4 */
    unsigned int wallMode;              /* 0x2D8 */
    unsigned int ground;                /* 0x2DC GROUND_* */
    char unk2E0[0x2E4 - 0x2E0];
    unsigned char disabled;             /* 0x2E4 */
    unsigned char fadeInit;             /* 0x2E5 fade length, 0 for the default */
    unsigned char c5;                   /* 0x2E6 */
    unsigned char c6;                   /* 0x2E7 */
    float f2E8;                         /* 0x2E8 */
} cObjGround;

#define COBJGROUND_OFS(f) ((int)&((cObjGround *)0)->f)
typedef char cObjGround_chk_link[COBJGROUND_OFS(link) == 0x120 ? 1 : -1];
typedef char cObjGround_chk_mot[COBJGROUND_OFS(mot) == 0x2B0 ? 1 : -1];
typedef char cObjGround_chk_ofs[COBJGROUND_OFS(ofs) == 0x2C0 ? 1 : -1];
typedef char cObjGround_chk_ground[COBJGROUND_OFS(ground) == 0x2DC ? 1 : -1];
typedef char cObjGround_chk_disabled[COBJGROUND_OFS(disabled) == 0x2E4 ? 1 : -1];
typedef char cObjGround_chk_f2E8[COBJGROUND_OFS(f2E8) == 0x2E8 ? 1 : -1];

/* func_002E64B0's messages. */
extern char D_0044E438[];
extern char D_0044E460[];
extern char D_0044E498[];
extern char D_0044E4B8[];
extern char D_0044E4E0[];
extern char D_0044E518[];

/* Create and set up the motion node's model; 0 on failure (002e63c0.c). */
int func_002E63C0(char *self);

#endif /* GODHAND_COBJGROUND_H */
