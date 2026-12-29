/* include/godhand/cGrid.h - a uniform grid over an axis-aligned box (sn code at 0x12F288..0x133948),
 * and the collision bodies it holds (func_0012D3C8 at 0x12D3C8 draws one).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_CGRID_H
#define GODHAND_CGRID_H

#include "godhand/cOmBase.h"

/* One grid cell: its triangles are index[first..] in three runs of count[0], count[1] and
 * count[2] entries, tested for the mask bits 1, 2 and 4 (func_0012ED60 at 0x12F01C..0x12F110). */
typedef struct cGridCell {
    unsigned int first;                 /* 0x0 0xFFFFFFFF when the cell is empty (0x12F01C) */
    unsigned char count[3];             /* 0x4 */
    char unk7;
} cGridCell;

typedef char cGridCell_size_check[(sizeof(cGridCell) == 8) ? 1 : -1];

typedef struct cGrid {
    char unk00[0x18];
    cGridCell *cells;                   /* 0x18 cell (y, z, x) is cells[(y * num[1] + z) * num[2]
                                         * + x] (0x12EFB0..0x12F014) */
    unsigned short *index;              /* 0x1C entries passed to func_0012F750 (0x12F024) */
    char unk20[0x10];
    cVec min;                           /* 0x30 */
    cVec max;                           /* 0x40 */
    cVec cell;                          /* 0x50 cell size */
    unsigned int num[3];                /* 0x60 cells per axis */
    int lo[3];                          /* 0x6C first cell the query box covers */
    int hi[3];                          /* 0x78 last cell */
    char unk84[0xC];
    cVec boxMin;                        /* 0x90 query box */
    cVec boxMax;                        /* 0xA0 */
    cVec segFrom;                       /* 0xB0 copies of from and to, func_0012F288's box
                                         * (0x12EF58) */
    cVec segTo;                         /* 0xC0 */
    cVec dir;                           /* 0xD0 unit vector from segFrom to segTo (0x12EEE0) */
    cVec from;                          /* 0xE0 segment start (0x12EDC8) */
    cVec to;                            /* 0xF0 segment end (0x12EE0C) */
    char unk100[0x20];
    cVec hitPos;                        /* 0x120 copied to hit (0x12F184) */
    cVec hitNormal;                     /* 0x130 its unit vector goes to normal (0x12F1A4) */
    int room;                           /* 0x140 entries hitFaces can still take, counted
                                         * down (0x12FB20); the caller passes its array's
                                         * size (00308da8.c:27, 33) */
    char unk144[0x30];
    int mask;                           /* 0x174 triangle runs tested (0x12F030..0x12F0C4) */
    int exclude;                        /* 0x178 */
    unsigned int hitCount;              /* 0x17C copied to *count (0x12F248) */
    unsigned char hit;                  /* 0x180 nonzero after a hit (0x12F168) */
    unsigned char single;               /* 0x181 */
    char unk182[2];
    float dist;                         /* 0x184 */
    float best;                         /* 0x188 */
    void *hitFaces;                     /* 0x18C */
    struct cCollisionScrollSolid *firstBody; /* 0x190 the list of collision bodies */
    int bodyNum;                        /* 0x194 */
} cGrid;

typedef char cGrid_chk_cells[((int)&((cGrid *)0)->cells == 0x18) ? 1 : -1];
typedef char cGrid_chk_index[((int)&((cGrid *)0)->index == 0x1C) ? 1 : -1];
typedef char cGrid_chk_min[((int)&((cGrid *)0)->min == 0x30) ? 1 : -1];
typedef char cGrid_chk_segFrom[((int)&((cGrid *)0)->segFrom == 0xB0) ? 1 : -1];
typedef char cGrid_chk_segTo[((int)&((cGrid *)0)->segTo == 0xC0) ? 1 : -1];
typedef char cGrid_chk_dir[((int)&((cGrid *)0)->dir == 0xD0) ? 1 : -1];
typedef char cGrid_chk_from[((int)&((cGrid *)0)->from == 0xE0) ? 1 : -1];
typedef char cGrid_chk_to[((int)&((cGrid *)0)->to == 0xF0) ? 1 : -1];
typedef char cGrid_chk_hitPos[((int)&((cGrid *)0)->hitPos == 0x120) ? 1 : -1];
typedef char cGrid_chk_hitNormal[((int)&((cGrid *)0)->hitNormal == 0x130) ? 1 : -1];
typedef char cGrid_chk_room[((int)&((cGrid *)0)->room == 0x140) ? 1 : -1];
typedef char cGrid_chk_mask[((int)&((cGrid *)0)->mask == 0x174) ? 1 : -1];
typedef char cGrid_chk_exclude[((int)&((cGrid *)0)->exclude == 0x178) ? 1 : -1];
typedef char cGrid_chk_hitCount[((int)&((cGrid *)0)->hitCount == 0x17C) ? 1 : -1];
typedef char cGrid_chk_hit[((int)&((cGrid *)0)->hit == 0x180) ? 1 : -1];
typedef char cGrid_chk_single[((int)&((cGrid *)0)->single == 0x181) ? 1 : -1];
typedef char cGrid_chk_dist[((int)&((cGrid *)0)->dist == 0x184) ? 1 : -1];
typedef char cGrid_chk_best[((int)&((cGrid *)0)->best == 0x188) ? 1 : -1];
typedef char cGrid_chk_hitFaces[((int)&((cGrid *)0)->hitFaces == 0x18C) ? 1 : -1];

typedef char cGrid_chk_firstBody[((int)&((cGrid *)0)->firstBody == 0x190) ? 1 : -1];

/* One face of a collision body. */
typedef struct cCollFace {
    unsigned short colorClass;          /* 0x0 picks the debug outline's and fill's colour */
    unsigned short kind;                /* 0x2 face kind bits */
    int attr;                           /* 0x4 face attribute bits */
    unsigned short unk8;                /* 0x8 */
    unsigned char unkA;                 /* 0xA */
    unsigned char unkB;                 /* 0xB */
    char unkC[4];
} cCollFace;

typedef char cCollFace_size_check[(sizeof(cCollFace) == 0x10) ? 1 : -1];

/* The six faces func_0012EAD8 copies into a box body (face[0..5] at 0xB0);
 * the box objects' setups copy them from a 0x60-byte table first. */
typedef struct cCollBoxFaces {
    cCollFace face[6];
} cCollBoxFaces;

/* A collision body in the grid's list. The ELF's type names call the base
 * cCollisionScrollSolid, with cCollisionScrollBoard and cCollisionScrollBox
 * derived from it. Retail allocates a board with 0x100 bytes
 * (func_0030F550(0x100) at 0x12EA1C and 0x12EA64, for func_0012CF70) and a
 * box with 0x190 (at 0x12EB64 and 0x12EBC8, for cHitRec_constructSixBlob):
 * the ends of u.board and u.box. */
typedef struct cCollisionScrollSolid {
    struct cCollisionScrollSolid *next; /* 0x00 */
    int type;                           /* 0x04 */
    unsigned int flags;                 /* 0x08 */
    char unk0C[4];
    cVec min;                           /* 0x10 bounds */
    cVec max;                           /* 0x20 */
    void *owner;                        /* 0x30 the object the body follows */
    struct cGameObj *ids[8];            /* 0x34 cleared; the objects that touched it:
                                         * func_001311A0 adds its argument once (0x13180C),
                                         * func_001BD430 reads them */
    unsigned int idNum;                 /* 0x54 cleared; entries in ids, added below 8 (0x1317B8) */
    float *mtx;                         /* 0x58 the owner's matrix */
    const void *vt;                     /* 0x5C vtable; D_0041D5A8 for the base */
    cVec pos;                           /* 0x60 */
    cVec unk70;                         /* 0x70 */
    cVec rot;                           /* 0x80 */
    cVec unk90;                         /* 0x90 */
    union {
        struct {
            float size[2];              /* 0xA0 the sides, set at 0x12D0FC and 0x12D104 */
            cCollFace face;             /* 0xA8 */
            char unkB8[8];
            cVec corner[4];             /* 0xC0 */
        } board;                        /* cCollisionScrollBoard (vt D_0041D580) */
        struct {
            cVec extent;                /* 0xA0 the size argument, each axis made positive */
            cCollFace face[6];          /* 0xB0 */
            cVec corner[8];             /* 0x110 */
        } box;                          /* cCollisionScrollBox (vt D_0041D558) */
    } u;                                /* 0xA0 */
} cCollisionScrollSolid;

typedef char cCollisionScrollSolid_size_check[(sizeof(cCollisionScrollSolid) == 0x190) ? 1 : -1];
typedef char cCollisionScrollSolid_board_size_check[(sizeof(((cCollisionScrollSolid *)0)->u.board) == 0x100 - 0xA0) ? 1 : -1];

/* The unit square's corners, x and y at +-0.5 (CornerTables_init, 00103760.c). */
extern cVec D_00462F00[4];

/* 1 << n for n = 0..31; the board debug draw copies it to the stack. */
extern const int D_0041D2E0[32];

/* Debug draw of a board's outline, and with fill set its face filled. */
void func_0012D3C8(cCollisionScrollSolid *self, int mode, int fill);

/* Debug draw of pts[0..2], or pts[0..3] when quad is set, filled in one colour. */
void func_001334A8(cVec *pts, int quad, int color);

/* Unlinks body from the list, deletes it and counts it out; nothing when it is not listed. */
void func_0012EC58(cGrid *self, cCollisionScrollSolid *body);

/* Adds a box body for obj at the end of the collision list self (first body
 * at 0x190, count at 0x194) and returns it; 0 when obj is 0 or the body
 * can't be made. The body is cHitRec_constructSixBlob on func_0030F550(0x190). */
cCollisionScrollSolid *func_0012EAD8(char *self, void *obj, void *mtx, void *v70,
                                     void *v90, void *extent, void *face0, void *face1,
                                     void *face2, void *face3, void *face4, void *face5);

extern void func_00133948(void *self, void *boxMin, void *boxMax);
/* Nonzero when the bounds amin..amax and bmin..bmax overlap; self isn't read. */
int func_00133408(cGrid *self, float *amin, float *amax, float *bmin, float *bmax);

/* Set the query box and find the range of cells it covers; 0 if none (src/cod/0012f288.c:6). */
int func_0012F288(cGrid *self, cVec *boxMin, cVec *boxMax);
/* Defined at src/cod/0012f4c8.c:125, which reads self through raw offsets. */
void func_0012F4C8(char *self, unsigned int y0, unsigned int y1, unsigned int z0,
                   unsigned int z1, unsigned int x0, unsigned int x1, int arg);
/* Assembly; reads a0 and a1. func_0012ED60 passes each index entry of a cell's run
 * (0x12F054..0x12F068). */
void func_0012F750(cGrid *self, unsigned short tri);
/* Assembly; reads a0..a3. */
void func_00130700(cGrid *self, int *ids, unsigned int max, unsigned int *count);

#endif /* GODHAND_CGRID_H */
