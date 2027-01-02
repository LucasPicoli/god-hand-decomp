/* include/godhand/cFxTrail.h - cFxTrail, an effect node that draws a ribbon behind a moving point (sn code at 0x2EBF98).
 *
 * A trail keeps one point per segment (up to 0x78, 16 by default) and two
 * packets with a record per segment that carry the ribbon's width and end
 * weights. The setup fills every segment with the start point and a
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
#include "godhand/mdlPkt.h"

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
#define FXTRAIL_EFF_LINKED   0x80         /* effFlags: follow the part that the owner's part
                                           * links to (0x2F7450); the name is ours */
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

/* What comes before the records of a trail's packet. func_002EC398 fills it each frame; the setups
 * write rgbaq (0x2F5A28, 0x2F7694). Each A+D quadword has the name of the register it writes. */
typedef struct FxTrailHead {
    PktQw dma;                          /* 0x00 */
    PktQw tag;                          /* 0x10 */
    PktQw test;                         /* 0x20 */
    PktQw alpha;                        /* 0x30 */
    PktQw clamp;                        /* 0x40 */
    PktQw tex0;                         /* 0x50 */
    PktQw rgbaq;                        /* 0x60 */
    PktQw zbuf;                         /* 0x70 */
    PktQw frame;                        /* 0x80 */
    PktQw listTag;                      /* 0x90 */
} FxTrailHead;                          /* 0xA0 */

/* A trail's packet, with one record of two vertices for each segment: num << 6, plus 0xF0, bytes
 * (0x2EBD8C, 0x2EBD94). st0 is at 0xA0 and st1 at 0xC0 of the first (0x2F5A8C, 0x2F5AD4). */
typedef struct FxTrailPkt {
    FxTrailHead head;
    EspTriRec rec[1];
} FxTrailPkt;

/* Two vertices, each ST, RGBAQ, then XYZ. */
typedef struct FxTrailWideRec {
    PktQw st0, rgbaq0, xyz0, st1, rgbaq1, xyz1;
} FxTrailWideRec;

/* The same packet with FXTRAIL_WIDE: num * 0x60, plus 0xF0, bytes (0x2EBD48, 0x2EBD5C). In the
 * first record st0 is at 0xA0, rgbaq0 0xB0, st1 0xD0 and rgbaq1 0xE0 (0x2F771C, 0x2F7814, 0x2F7778,
 * 0x2F7830). */
typedef struct FxTrailWidePkt {
    FxTrailHead head;
    FxTrailWideRec rec[1];
} FxTrailWidePkt;
typedef char FxTrailPkt_chk_rec[((int)&((FxTrailPkt *)0)->rec[1] == 0xE0) ? 1 : -1];
typedef char FxTrailWidePkt_chk_rec[((int)&((FxTrailWidePkt *)0)->rec[1] == 0x100) ? 1 : -1];

typedef struct cFxTrail {
    cNode base;                         /* 0x000 */
    char unkF4[0xD];
    signed char lod;                    /* 0x101 */
    char unk102[2];
    int effFlags;                       /* 0x104 as EspAnim's; FXTRAIL_EFF_LINKED */
    char unk108[8];
    espSpawn *param;                    /* 0x110 the record the trail was spawned from */
    FxTrailOwner *owner;                /* 0x114 */
    int texArg;                         /* 0x118 texture request passed to func_00151398 */
    unsigned int flags;                 /* 0x11C */
    cObjLink *link;                     /* 0x120 its factor scales the alpha when flags has bit 1 */
    char unk124[0x64];
    FxTrailColor color;                 /* 0x188 1.0 is full */
    char unk198[0xAC];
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
    FxTrailPkt *segA;                   /* 0x2C4 the packet of odd frames */
    FxTrailPkt *segB;                   /* 0x2C8 the packet of even frames */
    FxTrailWidePkt *wideA;              /* 0x2CC the same two with FXTRAIL_WIDE */
    FxTrailWidePkt *wideB;              /* 0x2D0 */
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

#define FXTRAIL_FAR_Z        65520.0f   /* z of a point not projected through the camera */

/* Packet words a trail segment is set up with: the RGBAQ value at 0x60 and the register numbers
 * of RGBAQ (0x68) and ST (0xA8). */
#define FXTRAIL_K60   0x3F80000080808080L
#define FXTRAIL_K68   1L
#define FXTRAIL_K0A8  2L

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
