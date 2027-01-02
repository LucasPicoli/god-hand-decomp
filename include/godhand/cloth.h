/* include/godhand/cloth.h - the cloth: its state, its joints and its collision volumes.
 *
 * A cloth's spheres keep it off the body: a sphere sits between boneA's point
 * (ofsA through boneA's matrix) and boneB's point (ofsB through boneB's), at
 * blend (1.0 is on boneB's point; penClothAtMake). The player's
 * costumes fill four tables of them (func_00100FB8). Offsets are exact.
 */
#ifndef GODHAND_CLOTH_H
#define GODHAND_CLOTH_H

#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/criStm.h"          /* memset (func_003A52F0) */
#include "godhand/newlibString.h"

typedef struct ClothSphere {
    unsigned short type;                /* 0x00 1: a cylinder from boneA's point to boneB's, else a
                                         * sphere at blend between them (0x1063DC) */
    unsigned char boneA;                /* 0x02 */
    unsigned char boneB;                /* 0x03 */
    float blend;                        /* 0x04 */
    float radius;                       /* 0x08 */
    int unk0C;
    cVec ofsA;                          /* 0x10 offset in boneA's frame (w is 1.0) */
    cVec ofsB;                          /* 0x20 offset in boneB's frame; every table entry repeats ofsA */
} ClothSphere;

typedef char ClothSphere_chk_size[sizeof(ClothSphere) == 0x30 ? 1 : -1];

/* The sphere tables of the four costume pairs (0/1, 2/3, 4/5, 6/7). */
extern ClothSphere D_00460E00[12];
extern ClothSphere D_00461040[11];
extern ClothSphere D_00461250[7];
extern ClothSphere D_004613A0[12];
/* Four spheres func_00283C70 fills in. */
extern ClothSphere D_00585660[4];

/* The record's constructor: cleared, then the two bones, the blend, the radius,
 * ofsA and ofsB. A macro because as an inline function the float constants
 * load in another order; s is evaluated more than once. */
#define CLOTH_SPHERE_SET(s, a, b, bl, r, fx, fy, fz, ux, uy, uz)  \
    {                                                           \
        func_003A52F0((s), 0, sizeof(ClothSphere));             \
        (s)->boneA = (a);                                       \
        (s)->boneB = (b);                                       \
        (s)->blend = (bl);                                      \
        (s)->radius = (r);                                      \
        CVEC_INIT_XYZ((s)->ofsA, fx, fy, fz)                    \
        CVEC_INIT_XYZ((s)->ofsB, ux, uy, uz)                    \
    }

/* One collision volume in world space, built each step from a ClothSphere
 * (penClothAtMake). */
typedef struct CLOTH_AT_DATA {
    int type;                           /* 0x00 0: sphere, 1: cylinder */
    char unk04[0x0C];
    float m[4][4];                      /* 0x10 cylinder: its frame, y along pos to pos2 */
    float im[4][4];                     /* 0x50 the inverse of m (0x106748) */
    cVec pos;                           /* 0x90 centre, or the cylinder's foot */
    cVec pos2;                          /* 0xA0 the cylinder's other end */
    float r;                            /* 0xB0 radius */
    float len;                          /* 0xB4 cylinder: pos to pos2 */
    char unkB8[0x08];
} CLOTH_AT_DATA;

typedef char CLOTH_AT_DATA_chk_size[sizeof(CLOTH_AT_DATA) == 0xC0 ? 1 : -1];
typedef char CLOTH_AT_DATA_chk_type[(int)&((CLOTH_AT_DATA *)0)->type == 0x00 ? 1 : -1];
typedef char CLOTH_AT_DATA_chk_m[(int)&((CLOTH_AT_DATA *)0)->m == 0x10 ? 1 : -1];
typedef char CLOTH_AT_DATA_chk_im[(int)&((CLOTH_AT_DATA *)0)->im == 0x50 ? 1 : -1];
typedef char CLOTH_AT_DATA_chk_pos[(int)&((CLOTH_AT_DATA *)0)->pos == 0x90 ? 1 : -1];
typedef char CLOTH_AT_DATA_chk_pos2[(int)&((CLOTH_AT_DATA *)0)->pos2 == 0xA0 ? 1 : -1];
typedef char CLOTH_AT_DATA_chk_r[(int)&((CLOTH_AT_DATA *)0)->r == 0xB0 ? 1 : -1];
typedef char CLOTH_AT_DATA_chk_len[(int)&((CLOTH_AT_DATA *)0)->len == 0xB4 ? 1 : -1];

/* The volumes of one step: a count, then the records. */
typedef struct CLOTH_AT_INFO {
    unsigned int num;                   /* 0x00 */
    CLOTH_AT_DATA *data;                /* 0x04 */
} CLOTH_AT_INFO;

typedef char CLOTH_AT_INFO_chk_size[sizeof(CLOTH_AT_INFO) == 0x08 ? 1 : -1];
typedef char CLOTH_AT_INFO_chk_data[(int)&((CLOTH_AT_INFO *)0)->data == 0x04 ? 1 : -1];

struct cObj;

/* One joint's pendulum record. Retail's name, from EmClothInit's and
 * EmClothMove's mangled names (0x40FE6E, 0x40FEA1). The cloth keeps an array of
 * them indexed by joint number (0x1039B4); cObjSimple's is at 0x13A0
 * (pendulumData). */
typedef struct PEN_INFO {
    cVec offset;                /* 0x00 to the child joint, or minLen down */
    cVec normal;                /* 0x10 offset's direction */
    float lengthL;              /* 0x20 half the distance to the left joint */
    float lengthR;              /* 0x24 to the right joint */
    float lengthLu;             /* 0x28 to the upper left joint */
    float lengthRu;             /* 0x2C to the upper right joint */
    cVec speed;                 /* 0x30 */
    cVec pos;                   /* 0x40 the link's end */
    cVec posOld;                /* 0x50 pos before the step, after the owner's
                                 * carry is added (0x10449C) */
    float length;               /* 0x60 offset's length */
    float unk64[5];             /* 0x64 only cleared, 0x1039CC to 0x1039DC */
    float floorOfs;             /* 0x78 kept this far above the floor, times scale.y (0x104868) */
    char unk7C[4];
    cVec fixPos;                /* 0x80 where a fixed joint stays (0x104930) */
    unsigned char atCk;         /* 0x90 1: penClothAtCk or penClothAtCkBorder moved it
                                 * this step (0x105950); the parallel push leaves it */
    unsigned char flag;         /* 0x91 1: fixed at fixPos (0x104924) */
    char unk92[0x0E];
} PEN_INFO;

typedef char PEN_INFO_chk_size[sizeof(PEN_INFO) == 0xA0 ? 1 : -1];
typedef char PEN_INFO_chk_offset[(int)&((PEN_INFO *)0)->offset == 0x00 ? 1 : -1];
typedef char PEN_INFO_chk_normal[(int)&((PEN_INFO *)0)->normal == 0x10 ? 1 : -1];
typedef char PEN_INFO_chk_lengthL[(int)&((PEN_INFO *)0)->lengthL == 0x20 ? 1 : -1];
typedef char PEN_INFO_chk_lengthR[(int)&((PEN_INFO *)0)->lengthR == 0x24 ? 1 : -1];
typedef char PEN_INFO_chk_lengthLu[(int)&((PEN_INFO *)0)->lengthLu == 0x28 ? 1 : -1];
typedef char PEN_INFO_chk_lengthRu[(int)&((PEN_INFO *)0)->lengthRu == 0x2C ? 1 : -1];
typedef char PEN_INFO_chk_speed[(int)&((PEN_INFO *)0)->speed == 0x30 ? 1 : -1];
typedef char PEN_INFO_chk_pos[(int)&((PEN_INFO *)0)->pos == 0x40 ? 1 : -1];
typedef char PEN_INFO_chk_posOld[(int)&((PEN_INFO *)0)->posOld == 0x50 ? 1 : -1];
typedef char PEN_INFO_chk_length[(int)&((PEN_INFO *)0)->length == 0x60 ? 1 : -1];
typedef char PEN_INFO_chk_floorOfs[(int)&((PEN_INFO *)0)->floorOfs == 0x78 ? 1 : -1];
typedef char PEN_INFO_chk_fixPos[(int)&((PEN_INFO *)0)->fixPos == 0x80 ? 1 : -1];
typedef char PEN_INFO_chk_atCk[(int)&((PEN_INFO *)0)->atCk == 0x90 ? 1 : -1];
typedef char PEN_INFO_chk_flag[(int)&((PEN_INFO *)0)->flag == 0x91 ? 1 : -1];

/* Bits of CLOTH_INFO.flag. */
#define CLOTH_F_NO_AT        0x001      /* build no volumes (0x1041CC) */
#define CLOTH_F_NO_BUNDLE    0x002      /* don't correct the lengths (0x104EC8) */
#define CLOTH_F_NO_SIDE      0x004      /* correct them to the parent only (0x104FA4) */
#define CLOTH_F_FREE_LENGTH  0x008      /* don't set each link back to its length (0x105BE0) */
#define CLOTH_F_NO_MAX       0x010      /* ignore pMax (0x10497C) */
#define CLOTH_F_NO_SWING     0x020      /* none of the swing: gravity, speed, wind (0x104310) */
#define CLOTH_F_NO_WIND      0x040      /* no wind from D_004615F0 (0x104200, 0x104518) */
#define CLOTH_F_AT_BORDER    0x080      /* penClothAtCkBorder, not penClothAtCk (0x1058FC) */
#define CLOTH_F_NO_FLOOR     0x100      /* don't keep it above the floor (0x1040C4, 0x10485C) */
#define CLOTH_F_DRIFT        0x400      /* blown by drift too (0x10423C, 0x104620) */

/* Per-enemy cloth state (0x80 bytes; retail's CLOTH_INFO). PenClothSet reads 0x00
 * to 0x1C; the step, PenClothMove, reads the rest except unk50 and unk74. */
typedef struct CLOTH_INFO {
    unsigned int numJoints;     /* 0x00 */
    unsigned char *joint;       /* 0x04 joint numbers; the tables below run beside it, 0xFF none */
    unsigned char *pLeft;       /* 0x08 the joint to the left, or no table */
    unsigned char *pRight;      /* 0x0C to the right */
    unsigned char *pUpLeft;     /* 0x10 upper left */
    unsigned char *pUpRight;    /* 0x14 upper right */
    unsigned char *parent;      /* 0x18 */
    unsigned char *child;       /* 0x1C */
    float *pGravity;            /* 0x20 per joint, instead of gravity (0x1044C8) */
    float *pRate;               /* 0x24 per joint, instead of rate (0x105EA0) */
    float *pMax;                /* 0x28 per joint, the angle it may make with its parent's
                                 * link, or with normal when it has no parent, before it is
                                 * eased back (0x104DC4, 0x104E14) */
    float *pWindSin;            /* 0x2C per joint, added to windSin */
    float *pWindRate;           /* 0x30 per joint, scales the wind */
    ClothSphere *spheres;       /* 0x34 */
    int atNum;                  /* 0x38 sphere count */
    float gravity;              /* 0x3C taken off speed.y each step */
    float rate;                 /* 0x40 the speed kept from one step to the next
                                 * (0x105EBC), times 0.3 when atCk is set (0x105EC0) */
    unsigned int bundleNum;     /* 0x44 times the lengths are corrected each step (0x105A7C) */
    float windSin;              /* 0x48 the wind's phase, radians */
    float stretchy;             /* 0x4C share of a length error corrected at once (0x105374) */
    float unk50;                /* 0x50 */
    struct cParts **pPtbl;      /* 0x54 parts by joint number, instead of the children of
                                 * the object being stepped (0x1049F8) */
    struct cObj *owner;         /* 0x58 */
    unsigned int flag;          /* 0x5C CLOTH_F_* */
    cVec drift;                 /* 0x60 sideways push, turned with the enemy */
    float unk70;                /* 0x70 with CLOTH_F_DRIFT, windSin steps up to this (0x104250) */
    char unk74[0x0C];           /* 0x74 */
} CLOTH_INFO;

typedef char CLOTH_INFO_chk_size[sizeof(CLOTH_INFO) == 0x80 ? 1 : -1];
typedef char CLOTH_INFO_chk_pLeft[(int)&((CLOTH_INFO *)0)->pLeft == 0x08 ? 1 : -1];
typedef char CLOTH_INFO_chk_pRight[(int)&((CLOTH_INFO *)0)->pRight == 0x0C ? 1 : -1];
typedef char CLOTH_INFO_chk_pUpLeft[(int)&((CLOTH_INFO *)0)->pUpLeft == 0x10 ? 1 : -1];
typedef char CLOTH_INFO_chk_pUpRight[(int)&((CLOTH_INFO *)0)->pUpRight == 0x14 ? 1 : -1];
typedef char CLOTH_INFO_chk_pGravity[(int)&((CLOTH_INFO *)0)->pGravity == 0x20 ? 1 : -1];
typedef char CLOTH_INFO_chk_pRate[(int)&((CLOTH_INFO *)0)->pRate == 0x24 ? 1 : -1];
typedef char CLOTH_INFO_chk_pMax[(int)&((CLOTH_INFO *)0)->pMax == 0x28 ? 1 : -1];
typedef char CLOTH_INFO_chk_pWindSin[(int)&((CLOTH_INFO *)0)->pWindSin == 0x2C ? 1 : -1];
typedef char CLOTH_INFO_chk_pWindRate[(int)&((CLOTH_INFO *)0)->pWindRate == 0x30 ? 1 : -1];
typedef char CLOTH_INFO_chk_atNum[(int)&((CLOTH_INFO *)0)->atNum == 0x38 ? 1 : -1];
typedef char CLOTH_INFO_chk_gravity[(int)&((CLOTH_INFO *)0)->gravity == 0x3C ? 1 : -1];
typedef char CLOTH_INFO_chk_rate[(int)&((CLOTH_INFO *)0)->rate == 0x40 ? 1 : -1];
typedef char CLOTH_INFO_chk_bundleNum[(int)&((CLOTH_INFO *)0)->bundleNum == 0x44 ? 1 : -1];
typedef char CLOTH_INFO_chk_windSin[(int)&((CLOTH_INFO *)0)->windSin == 0x48 ? 1 : -1];
typedef char CLOTH_INFO_chk_stretchy[(int)&((CLOTH_INFO *)0)->stretchy == 0x4C ? 1 : -1];
typedef char CLOTH_INFO_chk_pPtbl[(int)&((CLOTH_INFO *)0)->pPtbl == 0x54 ? 1 : -1];
typedef char CLOTH_INFO_chk_flag[(int)&((CLOTH_INFO *)0)->flag == 0x5C ? 1 : -1];

/* Set up pen from self's parts: links without a child or parent are minLen long, and floorOfs is
 * kept in each record (001038e0.cc). */
void PenClothSet(struct cObj *self, CLOTH_INFO *cloth, PEN_INFO *pen, float minLen,
                 float floorOfs);
/* The volumes penClothAtMake builds: the count and data pointer, then the records from 0x461608. */
extern CLOTH_AT_INFO D_00461600;
/* Build the n spheres at sph in world space from owner's parts, in D_00461600; 0 for a null sph,
 * a count of 0 or a null owner (00106218.cc). */
CLOTH_AT_INFO *penClothAtMake(struct cObj *owner, ClothSphere *sph, unsigned int n);
/* Push pos out of every sphere in list that it is inside: when the turn is between 0.01 and
 * pi - 0.01, put it at the same distance from center, turned by that angle from the line to the
 * sphere's centre; else put it on the line from center through the sphere's centre, radius + 1
 * past the sphere's centre. Returns 1 if pos moved, 0 if not or when there is no list
 * (001067b8.c). It doesn't check the type: a cylinder counts as a sphere at pos. */
int penClothAtCk(cVec *pos, cVec *center, CLOTH_AT_INFO *list);
/* Push pos out of the spheres in at that it or the line from up goes through. It keeps its distance
 * from up, except when the turn that would do that is out of range (0x107128): then it goes just
 * past the sphere. 1 if it moved (00106bf8.c). */
int penClothAtCkBorder(cVec *pos, cVec *up, CLOTH_AT_INFO *at);
/* Push the segment from up to pos out of every volume in at, both ends alike (00107360.cc). */
void penClothAtCkParallel(cVec *pos, cVec *up, CLOTH_AT_INFO *at);

/* The wind, for a cloth with pWindRate (0x104524) and without CLOTH_F_NO_WIND (0x104518).
 * Its static initializer, ResetGlobalStateFields_107DE0, sets it to (0, 0, 0, 1) (00107de0.c). */
extern cVec D_004615F0;

/* Step the cloth once and turn self's parts to follow (00104010.cc). */
void PenClothMove(struct cObj *self, CLOTH_INFO *cloth, PEN_INFO *pen);

/* The part of joint *no: from cloth's own table when it has one, else self's child. By pointer,
 * so the joint number is read in each arm (0x107CC8 and 0x107CCC, 0x1049D4 and 0x1049F4). The
 * helper is our guess. The child lookup that fits PenClothMove takes references, so C has the other
 * one. */
static __inline__ cParts *CLOTH_INFO_part(struct cObj *self, CLOTH_INFO *cloth, int *frame,
                                          const unsigned char *no)
{
    if (cloth->pPtbl != 0) {
        return cloth->pPtbl[*no];
    }
    /* (cOmBase *): the object's children are reached through cOmBase */
#ifdef __cplusplus
    /* (cOmBase *): as above */
    return cOmBase_childAtRangeFrame((cOmBase *)self, frame, *no, 0);
#else
    /* (cOmBase *): as above */
    return cOmBase_childAtIdx((cOmBase *)self, frame, *no);
#endif
}

/* Put the cloth back on its parts: each joint's pos and posOld become offset turned and moved by
 * its part's matrix (0x107D38 to 0x107D88), and speed is zeroed (0x107D8C). Nothing for a cloth
 * without joints (0x107CA8) (00107c68.c). */
void func_00107C68(struct cObj *self, CLOTH_INFO *cloth, PEN_INFO *pen);

/* Retail types emNo as eObjId (EmClothInit__F6eObjIdP4cObjP8PEN_INFOP10CLOTH_INFO);
 * main has no eObjId, so it is an int here. */

/* Fill cloth for enemy number emNo and set up pen's records with PenClothSet; nothing
 * for a null self, pen or cloth or an enemy number it doesn't handle. */
void EmClothInit(int emNo, struct cObj *self, PEN_INFO *pen, CLOTH_INFO *cloth);
/* Step the cloth on pen; enemies 0x270 to 0x274 first get a small push turned
 * to their heading. Nothing for a null self, pen or cloth. */
void EmClothMove(int emNo, struct cObj *self, PEN_INFO *pen, CLOTH_INFO *cloth);

/* One node of a Cloth grid. The names are our guess. */
typedef struct ClothNode {
    cVec pos;                           /* 0x00 */
    cVec push;                          /* 0x10 Cloth_AddWind adds to it (0x2AE354) */
    char unk20[0x48 - 0x20];
    unsigned char unk48;                /* 0x48 nonzero: Cloth_AddWind leaves the node (0x2AE2A8) */
    char unk49[0x50 - 0x49];
} ClothNode;

typedef char ClothNode_chk_size[sizeof(ClothNode) == 0x50 ? 1 : -1];

/* A grid of nodes, row by row: lastRow + 1 rows of lastCol + 1. */
typedef struct Cloth {
    int lastCol;                        /* 0x00 */
    int lastRow;                        /* 0x04 */
    char unk08[0x10 - 0x08];
    ClothNode *node;                    /* 0x10 */
} Cloth;

/* Add wind, scaled by power and by cos(distance / range), to the push of every node with unk48
 * clear that is nearer to center than range (physics/Cloth.c). */
void Cloth_AddWind(Cloth *self, cVec *center, cVec *wind, float range, float power);

#endif /* GODHAND_CLOTH_H */
