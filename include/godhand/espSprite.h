/* include/godhand/espSprite.h - the effect sprite node, a textured quad (0x2F34B0). */
#ifndef GODHAND_ESPSPRITE_H
#define GODHAND_ESPSPRITE_H

#include "godhand/espSys.h"

/* The node: EspAnim and its own field. The name is our guess. */
typedef struct EspSprtNode {
    EspAnim anim;                       /* 0x000 */
    char unk254[0x276 - 0x254];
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

/* Write the ALPHA_1 register and its value for the node's blend mode (its byte 0x247) into the
 * qword at packet (003002b0.c). */
void func_003002B0(EspAnim *self, void *packet);
/* Queue the node's packet at depth; end 0 means start alone (002ff748.c). */
void func_002FF748(EspAnim *self, int depth, void *start, void *end);

/* Draw the effect sprite node (002f34b0.cc). */
void func_002F34B0(EspSprtNode *self);

#endif
