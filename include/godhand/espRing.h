/* include/godhand/espRing.h - the effect node that draws bands of textured cells (0x2F8F30). */
#ifndef GODHAND_ESPRING_H
#define GODHAND_ESPRING_H

#include "godhand/espSys.h"
#include "godhand/mdlPkt.h"

/* The node: EspAnim and its own fields. The names are our guess. */
typedef struct EspRingNode {
    EspAnim anim;                       /* 0x000 */
    char unk2B0[0x2BC - 0x2B0];
    cVec *pts;                          /* 0x2BC (0x2F9648) */
    char unk2C0[0x300 - 0x2C0];
    unsigned int rowStep;               /* 0x300 points from a band of pts to the next (0x2F9604) */
    unsigned int vtxNum;                /* 0x304 sizes the packet (0x2F8FF0) */
    char unk308[4];
    unsigned int cols;                  /* 0x30C cells per band (0x2F9610) */
    unsigned int rows;                  /* 0x310 bands (0x2F95F4) */
    char unk314[0x364 - 0x314];
    PktQw *pktOdd;                      /* 0x364 packet buffer of odd frames (0x2F9014) */
    PktQw *pktEven;                     /* 0x368 packet buffer of even frames (0x2F9020) */
} EspRingNode;
typedef char EspRingNode_pts_check[(int)&((EspRingNode *)0)->pts == 0x2BC ? 1 : -1];
typedef char EspRingNode_pktEven_check[(int)&((EspRingNode *)0)->pktEven == 0x368 ? 1 : -1];

/* The draw method, in slot 5 of the table D_0044F7D0 (the word at 0x44F7FC). */
void func_002F8F30(EspRingNode *self);

#endif
