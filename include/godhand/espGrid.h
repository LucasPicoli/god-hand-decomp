/* include/godhand/espGrid.h - the effect node that draws two point grids as textured quads
 * (0x2E4E70; set up at 0x2E35C0). */
#ifndef GODHAND_ESPGRID_H
#define GODHAND_ESPGRID_H

#include "godhand/espSys.h"
#include "godhand/mdlPkt.h"

/* The node: EspAnim and its own fields. The names are ours. */
typedef struct EspGridNode {
    EspAnim anim;                       /* 0x000 */
    float lift;                         /* 0x254 moves the start point away from the camera */
    char unk258[0x2BC - 0x258];
    cVec *pts;                          /* 0x2BC first grid */
    cVec *pts2;                         /* 0x2C0 second grid */
    char unk2C4[0x2F8 - 0x2C4];
    unsigned int rowStep;               /* 0x2F8 points from a row of pts to the next */
    unsigned int vtxNum;                /* 0x2FC vertices of the first grid */
    char unk300[4];
    unsigned int cols1;                 /* 0x304 quads per row of the first grid */
    unsigned int rows1;                 /* 0x308 rows of the first grid */
    char unk30C[0x314 - 0x30C];
    unsigned int vtxNum2;               /* 0x314 vertices of the second grid */
    char unk318[4];
    unsigned int cols2;                 /* 0x31C quads per row of the second grid */
    unsigned int rows2;                 /* 0x320 rows of the second grid */
    char unk324[0x32C - 0x324];
    int partSel;                        /* 0x32C which part of the owner is the start point */
    PktQw *pktOdd;                      /* 0x330 packet buffer of odd frames */
    PktQw *pktEven;                     /* 0x334 packet buffer of even frames */
} EspGridNode;
typedef char EspGridNode_pts_check[(int)&((EspGridNode *)0)->pts == 0x2BC ? 1 : -1];
typedef char EspGridNode_pktEven_check[(int)&((EspGridNode *)0)->pktEven == 0x334 ? 1 : -1];

/* Two vertices of the triangle list, each ST then XYZ; three records make the two triangles of one
 * quad. The names are ours. */
typedef struct EspTriRec {
    PktQw st0, xyz0, st1, xyz1;
} EspTriRec;

/* The list's GIF tag and its records. */
typedef struct EspTriBody {
    PktQw tag;
    EspTriRec rec[1];
} EspTriBody;

#endif
