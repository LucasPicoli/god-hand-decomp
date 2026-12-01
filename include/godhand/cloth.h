/* include/godhand/cloth.h - the cloth collision spheres.
 *
 * A cloth's spheres keep it off the body: a sphere sits between boneA's point
 * (ofsA through boneA's matrix) and boneB's point (ofsB through boneB's), at
 * blend (1.0 is on boneB's point; func_00106218). The player's
 * costumes fill four tables of them (func_00100FB8). Field names are ours;
 * offsets are exact.
 */
#ifndef GODHAND_CLOTH_H
#define GODHAND_CLOTH_H

#include "godhand/cVec.h"
#include "godhand/criStm.h"          /* memset (func_003A52F0) */

typedef struct ClothSphere {
    unsigned short unk00;               /* 0x00 1: boneA's point only, no blend */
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

struct cObj;

/* The pendulum record the cloth step moves. Retail's name, from EmClothInit's
 * and EmClothMove's mangled names (0x40FE6E, 0x40FEA1); its layout isn't named
 * here. cObjSimple keeps one at 0x13A0 (pendulumData). */
typedef struct PEN_INFO PEN_INFO;

/* Per-enemy cloth state (0x80 bytes; retail's CLOTH_INFO): the step work
 * func_001038E0 sets up, then the mode, the drift and the angle limit. */
typedef struct CLOTH_INFO {
    unsigned int numJoints;     /* 0x00 */
    unsigned char *joint;       /* 0x04 */
    unsigned char *unk08;       /* 0x08 */
    unsigned char *unk0C;       /* 0x0C */
    unsigned char *unk10;       /* 0x10 */
    unsigned char *unk14;       /* 0x14 */
    unsigned char *parent;      /* 0x18 */
    unsigned char *child;       /* 0x1C */
    void *unk20;                /* 0x20 */
    void *unk24;                /* 0x24 */
    float *unk28;               /* 0x28 */
    float *unk2C;               /* 0x2C */
    float *unk30;               /* 0x30 */
    ClothSphere *spheres;       /* 0x34 */
    int unk38;                  /* 0x38 sphere count */
    float unk3C;                /* 0x3C */
    float unk40;                /* 0x40 */
    int unk44;                  /* 0x44 */
    float unk48;                /* 0x48 */
    float unk4C;                /* 0x4C */
    float unk50;                /* 0x50 */
    void *unk54;                /* 0x54 */
    struct cObj *owner;         /* 0x58 */
    int unk5C;                  /* 0x5C EMLINK_MODE_* flags */
    cVec drift;                 /* 0x60 sideways push, turned with the enemy */
    float unk70;                /* 0x70 angle limit (1.0471976f = pi/3) */
    char unk74[0x0C];           /* 0x74 */
} CLOTH_INFO;

typedef char CLOTH_INFO_chk_size[sizeof(CLOTH_INFO) == 0x80 ? 1 : -1];

/* Retail types emNo as eObjId (EmClothInit__F6eObjIdP4cObjP8PEN_INFOP10CLOTH_INFO);
 * main has no eObjId, so it is an int here. */

/* Fill cloth for enemy number emNo and set up its push step on pen; nothing
 * for a null self, pen or cloth or an enemy number it doesn't handle. */
void EmClothInit(int emNo, struct cObj *self, PEN_INFO *pen, CLOTH_INFO *cloth);
/* Step the cloth on pen; enemies 0x270 to 0x274 first get a small push turned
 * to their heading. Nothing for a null self, pen or cloth. */
void EmClothMove(int emNo, struct cObj *self, PEN_INFO *pen, CLOTH_INFO *cloth);

#endif /* GODHAND_CLOTH_H */
