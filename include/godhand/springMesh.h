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

#define SPRINGMESH_HIT_MAX 0x80         /* 0x2ADCBC, 0x2ADD94 */

/* A point to push, and by how much. Aligned to 16: retail adds the field offset in the
 * store (sw 0x20 at 0x2ADE7C and 0x2ADEC0), not to the array. */
typedef struct SpringHit {
    SpringNode *node;                   /* 0x00 (sw at 0x2ADE7C) */
    char unk04[0xC];
    cVec push;                          /* 0x10 (0x2ADE9C) */
} __attribute__((aligned(16))) SpringHit;

typedef char SpringHit_size_check[sizeof(SpringHit) == 0x20 ? 1 : -1];

/* The mesh: (cols + 1) by (rows + 1) points, row by row. */
typedef struct SpringMesh {
    int cols;                           /* 0x00 */
    int rows;                           /* 0x04 */
    int linkNum;                        /* 0x08 springs the step walks (0x2AD99C) */
    int hitNum;                         /* 0x0C entries of hits in use (0x2ADCB8); cleared by
                                         * func_002AD238 */
    SpringNode *nodes;                  /* 0x10 */
    SpringLink *links;                  /* 0x14 */
    char unk18[0x8];
    SpringHit hits[SPRINGMESH_HIT_MAX]; /* 0x20 func_002AD238 zeroes each push (0x2AD250) */
    char unk1020[0x10];
} SpringMesh;

typedef char SpringMesh_size_check[sizeof(SpringMesh) == 0x1030 ? 1 : -1];
typedef char SpringMesh_rows_check[(int)&((SpringMesh *)0)->rows == 0x04 ? 1 : -1];
typedef char SpringMesh_hitNum_check[(int)&((SpringMesh *)0)->hitNum == 0x0C ? 1 : -1];
typedef char SpringMesh_hits_check[(int)&((SpringMesh *)0)->hits == 0x20 ? 1 : -1];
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

/* The point and spring lists of two of the four meshes. */
extern SpringNodeDef D_00421AE0[];      /* 0xF points (0x17C35C) */
extern SpringLinkDef D_00421B20[];      /* 0x1E springs (0x17C364) */
extern SpringNodeDef D_00427958[];      /* 0xF points (0x1A9544) */
extern SpringLinkDef D_00427998[];      /* 0x26 springs (0x1A954C) */

/* The stiffness and damping every spring starts with. */
extern float D_003C2390;
extern float D_003C2394;

/* The mesh point at a column and row. */
static __inline__ SpringNode *SpringMesh_node(SpringMesh *self, int col, int row)
{
    return &self->nodes[row * (self->cols + 1) + col];
}

#ifdef __cplusplus
/* The helpers of the two rebuilds of a 3 by 5 mesh (0017c028.cc, 001a9210.cc), our guess. They take
 * const int & because retail has the divisor 2 in a register with a zero check (0x17C234,
 * 0x17C238), which a plain % 2 doesn't give. */
static __inline__ int SpringMesh_modOf(const int &a, const int &b)
{
    return a % b;
}

/* The even column at or before c. */
static __inline__ int SpringMesh_evenCol(const int &c)
{
    return c / 2 * 2;
}

/* The test of the empty loop only. Retail runs that loop and counts it upward (0x17C1B4 to
 * 0x17C1E8), so something took the counter; what did is a guess. */
static __inline__ int SpringMesh_isUnder(const int &c, int n)
{
    return c < n;
}
#endif

/* Set up self's points and springs: each point in nodeDefs gets the mass
 * weight * totalMass / weightSum, every point of the grid its inverse mass and no velocity,
 * acceleration or force, and each spring in linkDefs its ends, D_003C2390 and D_003C2394 and
 * the length it has now. weightSum is the sum of the weights. */
void func_002AD2B8(SpringMesh *self, unsigned int weightSum, SpringNodeDef *nodeDefs,
                   int nodeCount, SpringLinkDef *linkDefs, int linkCount, float totalMass);

/* Lists in self->hits the points of every spring with unk14 set that comes within radius of the
 * line from pos to height above it, each with the way out (002adc70.cc). */
void func_002ADC70(SpringMesh *self, cVec *pos, float radius, float height);

#endif /* GODHAND_SPRINGMESH_H */
