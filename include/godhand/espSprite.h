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

extern EspQuadVtx D_0061B6A0[4];
extern EspQ D_0061B7A8[4];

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

#endif
