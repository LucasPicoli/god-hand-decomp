/* include/godhand/espSprite.h - the effect sprite node, a textured quad (0x2F34B0). */
#ifndef GODHAND_ESPSPRITE_H
#define GODHAND_ESPSPRITE_H

#include "godhand/espSys.h"

/* The node: EspAnim and its own field. The name is our guess. */
typedef struct EspSprtNode {
    EspAnim anim;                       /* 0x000 */
    float unk254;                       /* 0x254 not 0: func_002FDE60 works out a depth offset from
                                         * it (0x2EACE0, 0x2EAD0C) */
    char unk258[0x276 - 0x258];
    unsigned short farEnd;              /* 0x276 the depth fade ends here, in units of 2 */
} EspSprtNode;
typedef char EspSprtNode_farEnd_check[(int)&((EspSprtNode *)0)->farEnd == 0x276 ? 1 : -1];

/* Flags of a textured quad or grid node (func_002EAAA8, func_002EAF70). The names are ours. Of the
 * FXTRAIL_ flags, USE_CAMERA places it in the world, else on the screen, and FLIP_A and FLIP_B
 * mirror it in x and y. */
#define QUAD_FACE_CAMERA   0x80000000   /* with the next two: turned to the camera both ways */
#define QUAD_FACE_YAW      0x40000000   /* alone: turned to it, but stays upright */
#define QUAD_FACE_PITCH    0x20000000

#define QUAD_MARGIN        0x400        /* how far off the screen a point may be */

/* A sprite node that also has a colour factor per corner (0x2E1A08). The name is our guess. */
typedef struct EspShadeNode {
    EspSprtNode sprt;                   /* 0x000 */
    char unk278[0x2B0 - sizeof(EspSprtNode)];
    float shade[4];                     /* 0x2B0 one per corner (0x2E2028) */
    int shadeAlpha;                     /* 0x2C0 non-zero: shade scales alpha too (0x2E2030) */
} EspShadeNode;
typedef char EspShadeNode_shadeAlpha_check[(int)&((EspShadeNode *)0)->shadeAlpha == 0x2C0 ? 1 : -1];

/* A node drawn as a textured grid of points (0x2EAF70). The name is our guess. */
typedef struct EspTexGridNode {
    EspSprtNode sprt;                   /* 0x000 */
    char unk278[0x2B0 - sizeof(EspSprtNode)];
    float uScale;                       /* 0x2B0 (0x2EB9E0) */
    float vScale;                       /* 0x2B4 */
    float uOfs;                         /* 0x2B8 */
    float vOfs;                         /* 0x2BC */
    char unk2C0[8];
    unsigned int side;                  /* 0x2C8 grid points per side */
    int edgeFade;                       /* 0x2CC how faint the second ring of points is, 0: none */
} EspTexGridNode;
typedef char EspTexGridNode_side_check[(int)&((EspTexGridNode *)0)->side == 0x2C8 ? 1 : -1];

/* One projected corner, as func_002FE8A0 and func_002FE0D8 write it: x and y in GS 12.4, z times
 * 16. */
typedef struct EspQuadVtx {
    int x, y, z, w;
} EspQuadVtx;

/* One corner's Q, read as a float and as its bits (0x2F3C58, 0x2F3C68). */
typedef union EspQ {
    float f;
    unsigned int u;
} EspQ;

extern EspQuadVtx D_0061B500[4];       /* func_002E1A08's corners */
extern EspQuadVtx D_0061B6A0[4];       /* func_002F34B0's corners */
extern EspQuadVtx D_0061B760[4];       /* func_002FEC38's corners */
extern EspQ D_0061B7A8[4];
/* Null, or a GIF tag whose low bit is cleared before the next tag is written (0x2E2214). */
extern unsigned short *D_0061B7A0;

/* Assembly. Project the node's four corners into vtx; the depth to queue it at, negative to
 * skip it. func_002FE0D8 is for FXTRAIL_USE_CAMERA nodes. */
int func_002FE8A0(EspSprtNode *self, EspQuadVtx *vtx);
int func_002FE0D8(EspSprtNode *self, EspQuadVtx *vtx);

/* Project a point of the node's quad into vtx, and its Q into q (002eaaa8.cc). (sx, sy) says where
 * it is, 0 to 1 each way. Returns 0 when it is behind the camera or too far off the screen. */
int func_002EAAA8(EspSprtNode *self, float sx, float sy, EspQuadVtx *vtx, float *q);
/* Where the origin of mtx lands: its depth to *depth. 0, or -1 when it is off the screen
 * (002fdda8.c). */
int func_002FDDA8(void *mtx, int *depth);
/* Assembly. The same, with an offset for z to *zOfs, worked out from pos and dist. */
int func_002FDE60(void *mtx, cVec *pos, float dist, int *depth, float *zOfs);

/* Write the ALPHA_1 register and its value for the node's blend mode (its byte 0x247) into the
 * qword at packet (003002b0.c). */
void func_003002B0(EspAnim *self, void *packet);
/* Queue the node's packet at depth; end 0 means start alone (002ff748.c). */
void func_002FF748(EspAnim *self, int depth, void *start, void *end);

/* Draw the effect sprite node (002f34b0.cc). */
void func_002F34B0(EspSprtNode *self);

/* One flag bit. Retail tests the three face bits one at a time (0x2EABBC, 0x2EABC4, 0x2EABD0).
 * The helper is our guess; with the tests written out, func_002EAAA8 is 300 for 306
 * instructions and func_002EAF70 784 for 792. func_002EAF70 and func_002FEC38 also test
 * FXTRAIL_NO_ZTEST with it: written out, 7 and 8 words differ. */
static inline unsigned int quadFlag(const EspSprtNode *node, unsigned int bit)
{
    return node->anim.u.flags & bit;
}

#endif
