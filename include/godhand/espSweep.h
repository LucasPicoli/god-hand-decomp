/* include/godhand/espSweep.h - the effect node that sweeps round a ring or along a line, calling
 * its lock-on hook at every step (set up by func_002F2898, moved by func_002F2A00). */
#ifndef GODHAND_ESPSWEEP_H
#define GODHAND_ESPSWEEP_H

#include "godhand/espSys.h"

/* Field names are ours. */
typedef struct EspSweepNode {
    EspAnim anim;                       /* 0x000 */
    char unk254[0x2B0 - 0x254];
    int shape;                          /* 0x2B0 0: a ring, else a line */
    int axis;                           /* 0x2B4 a ring turns about y (0) or z (1) */
    unsigned int num;                   /* 0x2B8 steps */
    char unk2BC[4];
    cVec center;                        /* 0x2C0 */
    unsigned char random;               /* 0x2D0 1: a ring takes random start angle and steps */
    char unk2D1[3];
    unsigned int seed;                  /* 0x2D4 */
    float height;                       /* 0x2D8 a ring step moves up or down by up to this */
    char unk2DC[4];
    cVec extent;                        /* 0x2E0 half the line */
} EspSweepNode;

int func_002F2898(EspSweepNode *self);
void func_002F2A00(EspSweepNode *self);

#endif
