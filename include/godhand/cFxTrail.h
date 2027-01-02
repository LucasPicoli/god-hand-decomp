/* include/godhand/cFxTrail.h - cFxTrail, an effect node that draws a ribbon behind a moving point (sn code at 0x2EBF98).
 *
 * A trail keeps one point per segment (up to 0x78, 16 by default) and two
 * arrays of 0x40-byte segment records that carry the ribbon's width and
 * end weights. The setup fills every segment with the start point and a
 * width that fades along the trail, and picks the ribbon's two end weights
 * from the direction flags.
 *
 * Field names are ours; offsets are exact. The object size is not known.
 */
#ifndef GODHAND_CFXTRAIL_H
#define GODHAND_CFXTRAIL_H

#include "godhand/cNode.h"
#include "godhand/cObjGround.h"
#include "godhand/espSys.h"

#define FXTRAIL_SEG_MAX      0x78
#define FXTRAIL_SEG_DEF      0x10
#define FXTRAIL_FLIP_A       0x10000000   /* flags: first end weight is -1 */
#define FXTRAIL_FLIP_B       0x08000000   /* flags: second end weight is +1 */
#define FXTRAIL_LIFE_SET     0x2          /* flags2: the trail has a fixed life */
#define FXTRAIL_HIDDEN       0x00800000   /* flags: do not draw */
#define FXTRAIL_USE_CAMERA   0x01000000   /* flags: project through the camera matrix */
#define FXTRAIL_ZTST_ALWAYS  0x1000       /* flags: the depth test always passes: ZTST is ALWAYS,
                                           * not GEQUAL (0x2EC550, 0x2F37CC); the name is ours */
#define FXTRAIL_NO_ZTEST     0x00080000   /* flags: write depth (ZMSK 0; 0x2EC854, 0x2F3820);
                                           * despite the name, the test is FXTRAIL_ZTST_ALWAYS's */
#define FXTRAIL_TWO_ROWS     0x4          /* flags2: the second edge comes from pts2 */
#define FXTRAIL_TEXTURED     0x1          /* flags2: write texture coordinates */
#define FXTRAIL_WIDE         0x8          /* flags2: 0x60-byte vertex records (wideA, wideB) */

/* The node a trail follows, seen from the trail's draw. */
typedef struct FxTrailOwner {
    char unk000[0x24C];
    float alpha;                        /* 0x24C */
    int flags;                          /* 0x250 bit 2: hidden */
    char unk254[0x62];
    unsigned char fadeA;                /* 0x2B6 three 0..255 fade factors */
    unsigned char fadeB;                /* 0x2B7 */
    char unk2B8[4];
    unsigned char fadeC;                /* 0x2BC */
} FxTrailOwner;

/* cFxTrail.flags as bit fields, for the one test retail makes with a shift. */
typedef struct FxTrailFlagBits {
    unsigned int b0_6 : 7;
    unsigned int noOwnerAlpha : 1;      /* 0x80 use the trail's own fade, not the owner's alpha */
    unsigned int pad : 24;
} FxTrailFlagBits;

/* One segment record. */
typedef struct FxTrailSeg {
    char unk00[0x60];
    long k60;                           /* 0x60 */
    long k68;                           /* 0x68 */
    char unk70[0x30];
    int a0;                             /* 0xA0 */
    float fade;                         /* 0xA4 width fade of this segment */
    long k0A8;                          /* 0xA8 */
    char unkB0[0x10];
    float end0;                           /* 0xC0 end weight */
    float end1;                           /* 0xC4 */
    long kC8;                           /* 0xC8 */
    char unkD0[0x10];
} FxTrailSeg;                           /* 0x40 apart, see segStride */

typedef struct cFxTrail {
    cNode base;                         /* 0x000 */
    char unkF4[0xD];
    signed char lod;                    /* 0x101 */
    char unk102[0xE];
    espSpawn *param;                    /* 0x110 the record the trail was spawned from */
    FxTrailOwner *owner;                /* 0x114 */
    int texArg;                         /* 0x118 texture request passed to func_00151398 */
    unsigned int flags;                 /* 0x11C */
    cObjLink *link;                     /* 0x120 its factor scales the alpha when flags has bit 1 */
    char unk124[0x64];
    FxTrailColor color;                 /* 0x188 1.0 is full */
    char unk198[0x220 - 0x198];
    unsigned int seed;                  /* 0x220 EspAnim.seed (0x2F5818) */
    char unk224[0x244 - 0x224];
    signed char frame;                  /* 0x244 current cell of the texture sheet */
    unsigned char cols;                 /* 0x245 cells per row */
    unsigned char rows;                 /* 0x246 */
    char unk247[2];
    signed char segNum;                 /* 0x249 */
    char unk24A[2];
    unsigned char fadeLen;              /* 0x24C */
    unsigned char fadePos;              /* 0x24D */
    char unk24E[6];
    float lift;                         /* 0x254 moves the first point toward the camera */
    char unk258[0x64];
    cVec *pts;                          /* 0x2BC one point per segment */
    cVec *pts2;                         /* 0x2C0 second edge, with FXTRAIL_TWO_ROWS */
    char *segA;                         /* 0x2C4 first segment array, 0x40 apart */
    char *segB;                         /* 0x2C8 second segment array */
    char *wideA;                        /* 0x2CC first array of 0x60-byte records */
    char *wideB;                        /* 0x2D0 */
    float width;                        /* 0x2D4 */
    float vOfs;                         /* 0x2D8 */
    float vStep;                        /* 0x2DC added to vOfs each frame (0x2EC34C) */
    unsigned int flags2;                /* 0x2E0 */
    int life;                           /* 0x2E4 */
} cFxTrail;

/* A trail bound to a part of its owner. cFxPartTrail_setup (0x2F62F8) and
 * cFxPartTrail_setupWide (0x2F7240) fill it. */
typedef struct cFxPartTrail {
    cFxTrail base;                      /* 0x000 */
    char unk2E8[8];
    cVec offset;                        /* 0x2F0 from FxPartTrailParam.offset, in metres */
    float rate;                         /* 0x300 part of the way a point moves per frame (0x2F7A0C);
                                         * 1 - FxPartTrailParam.fadeIn */
    int part;                           /* 0x304 nonzero: follow a part of the owner */
    int partIdx;                        /* 0x308 */
} cFxPartTrail;
typedef char cFxPartTrail_chk_offset[((int)&((cFxPartTrail *)0)->offset == 0x2F0) ? 1 : -1];
typedef char cFxPartTrail_chk_partIdx[((int)&((cFxPartTrail *)0)->partIdx == 0x308) ? 1 : -1];

/* A trail whose points move by themselves. func_002F5788 fills it. The type and its names are our
 * guess. */
typedef struct cFxRibbon {
    cFxTrail base;                      /* 0x000 */
    char unk2E8[8];
    cVec *work;                         /* 0x2F0 one per segment (0x2F5804) */
    char unk2F4[0x300 - 0x2F4];
    float unk300[3];                    /* 0x300 espSpawn.unk144[1] to [3] (0x2F58AC) */
    char unk30C[4];
    float unk310;                       /* 0x310 espSpawn.ofsX (0x2F5890) */
    float unk314;                       /* 0x314 espSpawn.ofsY (0x2F5898) */
    float unk318;                       /* 0x318 1 - espSpawn.unk144[0] (0x2F58A4) */
    float twist;                        /* 0x31C (0x2F58F0) */
    float spread;                       /* 0x320 (0x2F5924) */
    float angle[2];                     /* 0x324 (0x2F59B0, 0x2F59B8) */
    unsigned char kind;                 /* 0x32C espSpawn's plus 2 (0x2F58C8) */
    char unk32D[3];
    float phase;                        /* 0x330 (0x2F5888) */
} cFxRibbon;
typedef char cFxRibbon_work_check[((int)&((cFxRibbon *)0)->work == 0x2F0) ? 1 : -1];
typedef char cFxRibbon_phase_check[((int)&((cFxRibbon *)0)->phase == 0x330) ? 1 : -1];

#define FXTRAIL_FAR_Z        65520.0f   /* z of a point not projected through the camera */

/* The record a child's link points into. */
typedef struct FxPartLink { char unk[0x220]; } FxPartLink;

/* The parameters of a trail bound to a part of its owner. */
typedef struct FxPartTrailParam {
    char unk00[0x13C];
    float offset[3];                    /* 0x13C in centimetres */
    float fadeIn;                       /* 0x148 */
    char unk14C[0x20];
    int part;                           /* 0x16C nonzero: follow a part of the owner */
    int partIdx;                        /* 0x170 */
} FxPartTrailParam;

typedef char cFxTrail_chk_pts[((int)&((cFxTrail *)0)->pts == 0x2BC) ? 1 : -1];
typedef char cFxTrail_chk_flags[((int)&((cFxTrail *)0)->flags == 0x11C) ? 1 : -1];
typedef char cFxTrail_chk_lod[((int)&((cFxTrail *)0)->lod == 0x101) ? 1 : -1];
typedef char cFxTrail_chk_color[((int)&((cFxTrail *)0)->color == 0x188) ? 1 : -1];
typedef char cFxTrail_chk_frame[((int)&((cFxTrail *)0)->frame == 0x244) ? 1 : -1];
typedef char cFxTrail_chk_lift[((int)&((cFxTrail *)0)->lift == 0x254) ? 1 : -1];
typedef char cFxTrail_chk_life[((int)&((cFxTrail *)0)->life == 0x2E4) ? 1 : -1];
typedef char cFxTrailOwner_chk_fadeC[((int)&((FxTrailOwner *)0)->fadeC == 0x2BC) ? 1 : -1];

/* Allocates a trail's buffers for num segments (001212d0.c): the point arrays, set to (0, 0, 0, 1),
 * and the two record arrays. Returns 0 when an allocation fails. arg is not used. */
int func_002EBD10(void *self, int arg, int num);
/* Sets a ribbon up from its spawn record. Returns 0 when an allocation fails. */
int func_002F5788(cFxRibbon *self, int arg);
/* Calls func_002FBED0, then advances vOfs by vStep, wrapped to 0..1 (0x2EC310). */
void ScrollObj_advanceScroll(cFxTrail *self);
/* *out = the node's world position with *add added to its local translation; returns out. Two
 * copies of the same function. */
void *func_002F6258(void *out, void *node, void *add);
void *func_002F71A0(void *out, void *node, void *add);
/* The per-frame updates of a part-bound trail (002f6740.cc, 002f7918.cc). */
void func_002F6740(cFxPartTrail *self);
void func_002F7918(cFxPartTrail *self);

#endif
