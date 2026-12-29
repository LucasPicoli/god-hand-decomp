/* include/godhand/springMesh.h - a grid of points joined by springs.
 *
 * Retail has no names for the record or its functions, so these names are ours.
 * func_002AD238 builds a mesh, func_002AD2B8 sets it up, func_002AD590 steps it
 * (through func_002AD748) and func_002AD288 releases it. Each of the four owners
 * has it as its last member (allocation sizes and offsets: 0x2B10 and 0x1AE0 at
 * 0x316DB4 and 0x1710BC, 0x1DB0 and 0xD80 at 0x317444 and 0x17B8BC, 0x1B40 and
 * 0xB10 at 0x317BB4 and 0x1828D4, 0x1E70 and 0xE40 at 0x315D84 and 0x1A88FC).
 */
#ifndef GODHAND_SPRINGMESH_H
#define GODHAND_SPRINGMESH_H

#include "godhand/cVecType.h"

/* One point of the mesh. */
typedef struct SpringNode {
    cVec pos;                           /* 0x00 */
    cVec vel;                           /* 0x10 the step adds accel * dt, then vel * dt to pos
                                         * (0x2AD6B8, 0x2AD6EC) */
    cVec accel;                         /* 0x20 force * invMass (0x2AD638 to 0x2AD680) */
    cVec force;                         /* 0x30 func_002AD748 zeroes it (0x2AD7C0), adds
                                         * gravity (0x2AD870), takes off a drag (0x2AD964 to
                                         * 0x2AD970), adds the springs (0x2ADB00 to 0x2ADB2C)
                                         * and limits it to D_003C23A0 (0x2ADB84 to 0x2ADC08) */
    float mass;                         /* 0x40 */
    float invMass;                      /* 0x44 */
    unsigned char pinned;               /* 0x48 1: the step leaves it where it is (0x2AD630) */
    char pad49[0x7];
} SpringNode;

typedef char SpringNode_size_check[sizeof(SpringNode) == 0x50 ? 1 : -1];
typedef char SpringNode_vel_check[(int)&((SpringNode *)0)->vel == 0x10 ? 1 : -1];
typedef char SpringNode_accel_check[(int)&((SpringNode *)0)->accel == 0x20 ? 1 : -1];
typedef char SpringNode_force_check[(int)&((SpringNode *)0)->force == 0x30 ? 1 : -1];
typedef char SpringNode_mass_check[(int)&((SpringNode *)0)->mass == 0x40 ? 1 : -1];
typedef char SpringNode_invMass_check[(int)&((SpringNode *)0)->invMass == 0x44 ? 1 : -1];
typedef char SpringNode_pinned_check[(int)&((SpringNode *)0)->pinned == 0x48 ? 1 : -1];

/* A spring between two points. */
typedef struct SpringLink {
    SpringNode *a;                      /* 0x00 */
    SpringNode *b;                      /* 0x04 */
    float stiffness;                    /* 0x08 times the length past rest (0x2ADA8C) */
    float damping;                      /* 0x0C times the rate the length grows (0x2ADA98) */
    float rest;                         /* 0x10 length */
    unsigned char unk14;                /* 0x14 1 when the definition's unk4 is 1 */
    char pad15[0x3];
} SpringLink;

typedef char SpringLink_size_check[sizeof(SpringLink) == 0x18 ? 1 : -1];
typedef char SpringLink_b_check[(int)&((SpringLink *)0)->b == 0x04 ? 1 : -1];
typedef char SpringLink_stiffness_check[(int)&((SpringLink *)0)->stiffness == 0x08 ? 1 : -1];
typedef char SpringLink_damping_check[(int)&((SpringLink *)0)->damping == 0x0C ? 1 : -1];
typedef char SpringLink_rest_check[(int)&((SpringLink *)0)->rest == 0x10 ? 1 : -1];
typedef char SpringLink_unk14_check[(int)&((SpringLink *)0)->unk14 == 0x14 ? 1 : -1];

/* The mesh: (cols + 1) by (rows + 1) points, row by row. */
typedef struct SpringMesh {
    int cols;                           /* 0x00 */
    int rows;                           /* 0x04 */
    int linkNum;                        /* 0x08 springs the step walks (0x2AD99C) */
    int unk0C;                          /* 0x0C cleared by func_002AD238 */
    SpringNode *nodes;                  /* 0x10 */
    SpringLink *links;                  /* 0x14 */
    char unk18[0x1018];                 /* 0x18 func_002AD238 zeroes 128 quadwords in it,
                                         * 0x20 apart from 0x30 (0x2AD250) */
} SpringMesh;

typedef char SpringMesh_size_check[sizeof(SpringMesh) == 0x1030 ? 1 : -1];
typedef char SpringMesh_rows_check[(int)&((SpringMesh *)0)->rows == 0x04 ? 1 : -1];
typedef char SpringMesh_unk0C_check[(int)&((SpringMesh *)0)->unk0C == 0x0C ? 1 : -1];
typedef char SpringMesh_unk18_check[(int)&((SpringMesh *)0)->unk18 == 0x18 ? 1 : -1];
typedef char SpringMesh_linkNum_check[(int)&((SpringMesh *)0)->linkNum == 0x08 ? 1 : -1];
typedef char SpringMesh_nodes_check[(int)&((SpringMesh *)0)->nodes == 0x10 ? 1 : -1];
typedef char SpringMesh_links_check[(int)&((SpringMesh *)0)->links == 0x14 ? 1 : -1];

/* A listed point: its column and row, its share of the mass, and whether it is pinned. */
typedef struct SpringNodeDef {
    unsigned char col;                  /* 0x00 */
    unsigned char row;                  /* 0x01 */
    unsigned char weight;               /* 0x02 */
    unsigned char pinned;               /* 0x03 */
} SpringNodeDef;

typedef char SpringNodeDef_size_check[sizeof(SpringNodeDef) == 0x4 ? 1 : -1];

/* A listed spring: the column and row of each end. */
typedef struct SpringLinkDef {
    unsigned char col0;                 /* 0x00 */
    unsigned char row0;                 /* 0x01 */
    unsigned char col1;                 /* 0x02 */
    unsigned char row1;                 /* 0x03 */
    unsigned char unk4;                 /* 0x04 */
} SpringLinkDef;

typedef char SpringLinkDef_size_check[sizeof(SpringLinkDef) == 0x5 ? 1 : -1];

/* The point and spring lists of the four meshes. */
extern SpringNodeDef D_004209F8[];      /* 0x23 points (0x1719C8) */
extern SpringLinkDef D_00420A88[];      /* 0x6A springs (0x1719D0) */
extern SpringNodeDef D_00422A20[];      /* 0xE points (0x183200) */
extern SpringLinkDef D_00422A58[];      /* 7 springs (0x183208) */
extern SpringNodeDef D_00421AE0[];      /* 0xF points (0x17C35C) */
extern SpringLinkDef D_00421B20[];      /* 0x1E springs (0x17C364) */
extern SpringNodeDef D_00427958[];      /* 0xF points (0x1A9544) */
extern SpringLinkDef D_00427998[];      /* 0x26 springs (0x1A954C) */

/* The stiffness and damping every spring starts with. Arrays, so that each is read after the
 * earlier stores, as in retail (0x2AD4DC, 0x2AD4EC): as plain floats 31 words differ. */
extern float D_003C2390[];
extern float D_003C2394[];

/* The mesh point at a column and row. */
static __inline__ SpringNode *SpringMesh_node(SpringMesh *self, int col, int row)
{
    return &self->nodes[row * (self->cols + 1) + col];
}

/* The helpers of the two rebuilds of a 3 by 5 mesh (0017c028.c, 001a9210.c). Retail keeps
 * their pointer arguments in memory; the figures are for func_0017C028 and func_001A9210 alike. */

/* What is left of c after whole steps. The divisor by pointer gives the one zero check for
 * both uses (0x17C238, 0x1A9420); by value, 28 words differ
 * (of 221). */
static __inline__ int stepOver(int c, const int *step)
{
    return c % *step;
}

/* 1 when *c < n. Used by the empty loop only, on its counter: with n < 5 there, 223 for 221
 * instructions. */
static __inline__ int inside(const int *c, int n)
{
    return *c < n;
}

/* The even column at or before *c. By value: 45 words differ (of 221). */
static __inline__ int floorCol(const int *c)
{
    return *c / 2 * 2;
}

/* Set up self's points and springs: each point in nodeDefs gets the mass
 * weight * totalMass / weightSum, every point of the grid its inverse mass and no velocity,
 * acceleration or force, and each spring in linkDefs its ends, D_003C2390 and D_003C2394 and
 * the length it has now. weightSum is the sum of the weights. */
void func_002AD2B8(SpringMesh *self, unsigned int weightSum, SpringNodeDef *nodeDefs,
                   int nodeCount, SpringLinkDef *linkDefs, int linkCount, float totalMass);

#endif /* GODHAND_SPRINGMESH_H */
