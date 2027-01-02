/* include/godhand/espGrid.h - the effect node that draws two point grids as textured quads
 * (0x2E4E70; set up at 0x2E35C0). */
#ifndef GODHAND_ESPGRID_H
#define GODHAND_ESPGRID_H

#include "godhand/espSprite.h"
#include "godhand/espSys.h"
#include "godhand/gsPacket.h"
#include "godhand/mdlPkt.h"

/* The node: EspAnim and its own fields. The names are ours. */
typedef struct EspGridNode {
    EspAnim anim;                       /* 0x000 */
    char unk2B0[0x2BC - 0x2B0];
    cVec *pts;                          /* 0x2BC first grid */
    cVec *pts2;                         /* 0x2C0 second grid */
    char unk2C4[0x2F8 - 0x2C4];
    unsigned int rowStep;               /* 0x2F8 points from a row of pts to the next */
    unsigned int vtxNum;                /* 0x2FC vertices of the first grid */
    char unk300[4];
    unsigned int cols1;                 /* 0x304 quads per row of the first grid */
    unsigned int rows1;                 /* 0x308 rows of the first grid */
    cVec *ring;                         /* 0x30C four closed rings of points, then the three points
                                         * the shells of pts2 are moved by (0x2E4920) */
    char unk310[0x314 - 0x310];
    unsigned int vtxNum2;               /* 0x314 vertices of the second grid */
    char unk318[4];
    unsigned int cols2;                 /* 0x31C quads per row of the second grid */
    unsigned int rows2;                 /* 0x320 rows of the second grid */
    cVec *band;                         /* 0x324 vertices of the three shells (0x2E4BD8) */
    char unk328[0x32C - 0x328];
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

/* Set bit in clip when the vertex xyz is behind the camera or QUAD_MARGIN past the drawing area.
 * xyz and clip are the caller's. A macro: as an inline function the result is materialised in a
 * register. */
#define SCREEN_CLIP(bit)                                                                    \
    if (xyz[2] < 0) {                                                                       \
        clip |= (bit);                                                                      \
    } else {                                                                                \
        int x = xyz[0] >> 4;                                                                \
        int y = xyz[1] >> 4;                                                                \
                                                                                            \
        if (x < GS_WINDOW_CENTER - D_003C1180 / 2 - QUAD_MARGIN                             \
            || GS_WINDOW_CENTER - D_003C1180 / 2 + D_003C1180 + QUAD_MARGIN < x)            \
            clip |= (bit);                                                                  \
        else if (y < D_00586B80 - QUAD_MARGIN || D_00586B80 + D_003C118C + QUAD_MARGIN < y) \
            clip |= (bit);                                                                  \
    }

/* {0, 1, 2}, the shell each row of pts2's quads takes its vertices from; func_002E4280 copies it to
 * its stack (0x2E4B60 to 0x2E4B7C). */
typedef struct EspBandOrder {
    int v[3];
} EspBandOrder;
extern const EspBandOrder D_0044E2F0;

#endif
