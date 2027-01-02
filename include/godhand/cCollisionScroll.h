/* include/godhand/cCollisionScroll.h - the scrolling collision set.
 *
 * One cCollisionScroll (D_005CAE50) holds the collision data of the
 * current stage: a header, a table of named layers, a table of 16-byte
 * polygon groups and a table of collision entries. A layer is a run of
 * entries (first, count) under an 8-character name; turning a layer off
 * sets COLLSCROLL_ENTRY_OFF in each of its entries. A uniform grid over the
 * stage's box lists the entries of each cell for the segment search
 * (func_0012ED60), and the object also holds the list of collision bodies
 * (func_0012D3C8 at 0x12D3C8 draws one).
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CCOLLISIONSCROLL_H
#define GODHAND_CCOLLISIONSCROLL_H

#include "godhand/cOmBase.h"
#include "godhand/cVecType.h"

#define COLLSCROLL_NAME_LEN    8        /* layer names are packed into one 64-bit word */
#define COLLSCROLL_ENTRY_QUAD  1        /* bit of ScrollEntry.flags: four corners (0x12FA58) */
#define COLLSCROLL_ENTRY_OFF   2        /* bit of ScrollEntry.flags: entry is disabled */
#define COLLSCROLL_ENTRY_TESTED 4       /* bit of ScrollEntry.flags: this search has tested it
                                         * (set at 0x12F7AC, cleared by func_0012F600) */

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

/* A vertex or face normal of the mesh. */
typedef struct cCollVtx {
    float x, y, z;
} cCollVtx;
typedef char cCollVtx_size_check[(sizeof(cCollVtx) == 0xC) ? 1 : -1];

/* Copy a mesh vertex into x, y and z of d. An inline is our guess. */
static __inline__ void cVec_fromVtx(cVec *d, const cCollVtx *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* The stage's collision file. The eight tables are offsets from its start until func_0012E670
 * turns them into addresses. */
typedef struct ScrollData {
    struct ScrollLayer *layers;         /* 0x00 */
    cCollFace *groups;                  /* 0x04 */
    cCollVtx *verts;                    /* 0x08 */
    cCollVtx *normals;                  /* 0x0C */
    struct ScrollEntry *entries;        /* 0x10 */
    struct cGridCell *cells;            /* 0x14 */
    unsigned short *index;              /* 0x18 */
    struct ScrollKey *keys;             /* 0x1C */
    unsigned short numLayers;           /* 0x20 entries in cCollisionScroll.layers */
    char unk22[6];
    unsigned short numEntries;          /* 0x28 entries in cCollisionScroll.entries */
    unsigned short numKeys;             /* 0x2A entries in cCollisionScroll.keys (0x307A60) */
    char unk2C[4];
    float min[3];                       /* 0x30 */
    float max[3];                       /* 0x3C */
    float cell[3];                      /* 0x48 */
    char unk54[0x60 - 0x54];
    unsigned short num[3];              /* 0x60 grid cells per axis */
} ScrollData;
typedef char ScrollData_chk_num[(int)&((ScrollData *)0)->num == 0x60 ? 1 : -1];
typedef char ScrollData_chk_groups[(int)&((ScrollData *)0)->groups == 0x4 ? 1 : -1];
typedef char ScrollData_chk_verts[(int)&((ScrollData *)0)->verts == 0x8 ? 1 : -1];
typedef char ScrollData_chk_normals[(int)&((ScrollData *)0)->normals == 0xC ? 1 : -1];

/* A record of the table at cCollisionScroll.keys. */
typedef struct ScrollKey {
    int used;                           /* 0x0 */
    int key;                            /* 0x4 */
} ScrollKey;

typedef struct ScrollLayer {
    char unk00[8];
    unsigned short first;               /* 0x08 first entry of the layer */
    unsigned short count;               /* 0x0A entries in the layer */
    signed char name[COLLSCROLL_NAME_LEN]; /* 0x0C zero-padded, not terminated at 8 */
} ScrollLayer;                          /* 0x14 */

/* A triangle of the mesh, or a quad when COLLSCROLL_ENTRY_QUAD is set. */
typedef struct ScrollEntry {
    unsigned short v[4];                /* 0x00 indices into verts; v[3] only for a quad */
    unsigned short normal;              /* 0x08 index into normals (0x12F7CC) */
    unsigned short bounds;              /* 0x0A 2-bit picks of the corner with min x, max x,
                                         * min y, max y, min z, max z (0x12F8B8..0x12F980) */
    unsigned short group;               /* 0x0C index into cCollisionScroll.groups */
    char unk0E[2];
    unsigned int flags;                 /* 0x10 COLLSCROLL_ENTRY_* */
} ScrollEntry;                          /* 0x14 */

/* One grid cell: its triangles are index[first..] in three runs of count[0], count[1] and
 * count[2] entries, tested for the mask bits 1, 2 and 4 (func_0012ED60 at 0x12F01C..0x12F110). */
typedef struct cGridCell {
    unsigned int first;                 /* 0x0 0xFFFFFFFF when the cell is empty (0x12F01C) */
    unsigned char count[3];             /* 0x4 */
    char unk7;
} cGridCell;

typedef char cGridCell_size_check[(sizeof(cGridCell) == 8) ? 1 : -1];

/* The object. */
typedef struct cCollisionScroll {
    ScrollData *data;                   /* 0x00 0 until a stage is loaded */
    ScrollLayer *layers;                /* 0x04 */
    cCollFace *groups;                  /* 0x08 the faces' records, kind byte at +0xD */
    cCollVtx *verts;                    /* 0x0C (0x12F8D0) */
    cCollVtx *normals;                  /* 0x10 (0x12F7D4) */
    ScrollEntry *entries;               /* 0x14 */
    cGridCell *cells;                   /* 0x18 cell (y, z, x) is cells[(y * num[1] + z) * num[2]
                                         * + x] (0x12EFB0..0x12F014) */
    unsigned short *index;              /* 0x1C entries passed to func_0012F750 (0x12F024) */
    ScrollKey *keys;                    /* 0x20 */
    char unk24[0xC];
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
    cVec center;                        /* 0x100 of the ball searched for, as given (0x132240);
                                         * the tests take its y (0x13061C, 0x13170C) */
    float radius;                       /* 0x110 of the ball searched for (0x1322A4) */
    char unk114[0xC];
    cVec hitPos;                        /* 0x120 copied to hit (0x12F184) */
    cVec hitNormal;                     /* 0x130 its unit vector goes to normal (0x12F1A4) */
    int room;                           /* 0x140 entries hitFaces can still take, counted
                                         * down (0x12FB20); the caller passes its array's
                                         * size (00308da8.c:27, 33) */
    char unk144[0xC];
    cVec unk150;                        /* 0x150 */
    cVec unk160;                        /* 0x160 */
    char unk170[4];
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
    const void *vt;                     /* 0x198 vtable, D_0041D540 (0x12E5C8) */
} cCollisionScroll;

#define COLLSCROLL_OFS(f) ((int)&((cCollisionScroll *)0)->f)
typedef char cCollisionScroll_chk_groups[COLLSCROLL_OFS(groups) == 0x8 ? 1 : -1];
typedef char cCollisionScroll_chk_verts[COLLSCROLL_OFS(verts) == 0xC ? 1 : -1];
typedef char cCollisionScroll_chk_normals[COLLSCROLL_OFS(normals) == 0x10 ? 1 : -1];
typedef char cCollisionScroll_chk_cells[COLLSCROLL_OFS(cells) == 0x18 ? 1 : -1];
typedef char cCollisionScroll_chk_index[COLLSCROLL_OFS(index) == 0x1C ? 1 : -1];
typedef char cCollisionScroll_chk_min[COLLSCROLL_OFS(min) == 0x30 ? 1 : -1];
typedef char cCollisionScroll_chk_segFrom[COLLSCROLL_OFS(segFrom) == 0xB0 ? 1 : -1];
typedef char cCollisionScroll_chk_segTo[COLLSCROLL_OFS(segTo) == 0xC0 ? 1 : -1];
typedef char cCollisionScroll_chk_dir[COLLSCROLL_OFS(dir) == 0xD0 ? 1 : -1];
typedef char cCollisionScroll_chk_from[COLLSCROLL_OFS(from) == 0xE0 ? 1 : -1];
typedef char cCollisionScroll_chk_to[COLLSCROLL_OFS(to) == 0xF0 ? 1 : -1];
typedef char cCollisionScroll_chk_center[COLLSCROLL_OFS(center) == 0x100 ? 1 : -1];
typedef char cCollisionScroll_chk_radius[COLLSCROLL_OFS(radius) == 0x110 ? 1 : -1];
typedef char cCollisionScroll_chk_hitPos[COLLSCROLL_OFS(hitPos) == 0x120 ? 1 : -1];
typedef char cCollisionScroll_chk_hitNormal[COLLSCROLL_OFS(hitNormal) == 0x130 ? 1 : -1];
typedef char cCollisionScroll_chk_room[COLLSCROLL_OFS(room) == 0x140 ? 1 : -1];
typedef char cCollisionScroll_chk_mask[COLLSCROLL_OFS(mask) == 0x174 ? 1 : -1];
typedef char cCollisionScroll_chk_exclude[COLLSCROLL_OFS(exclude) == 0x178 ? 1 : -1];
typedef char cCollisionScroll_chk_hitCount[COLLSCROLL_OFS(hitCount) == 0x17C ? 1 : -1];
typedef char cCollisionScroll_chk_hit[COLLSCROLL_OFS(hit) == 0x180 ? 1 : -1];
typedef char cCollisionScroll_chk_single[COLLSCROLL_OFS(single) == 0x181 ? 1 : -1];
typedef char cCollisionScroll_chk_dist[COLLSCROLL_OFS(dist) == 0x184 ? 1 : -1];
typedef char cCollisionScroll_chk_best[COLLSCROLL_OFS(best) == 0x188 ? 1 : -1];
typedef char cCollisionScroll_chk_hitFaces[COLLSCROLL_OFS(hitFaces) == 0x18C ? 1 : -1];

typedef char cCollisionScroll_chk_firstBody[COLLSCROLL_OFS(firstBody) == 0x190 ? 1 : -1];

typedef char cCollisionScroll_chk_vt[COLLSCROLL_OFS(vt) == 0x198 ? 1 : -1];

/* Layer i as an integer sum, index first. &layers[i] gives the same address with
 * the addu operands the other way round (cCollisionScroll_SetCollEnableByName). */
#define COLLSCROLL_LAYER_AT(base, i)     ((ScrollLayer *)((i) * sizeof(ScrollLayer) + (unsigned int)(base)))

/* Entry i, and the polygon group an entry names, as integer sums with the
 * index first, for the same reason (cCollisionScroll_SetLayerCollEnable). */
#define COLLSCROLL_ENTRY_AT(base, i)     ((ScrollEntry *)((i) * sizeof(ScrollEntry) + (unsigned int)(base)))
#define COLLSCROLL_GROUP_AT(base, g)     ((char *)(((g) << 4) + (unsigned int)(base)))
#define COLLSCROLL_GROUP_KIND(grp)   (*(unsigned char *)((grp) + 0xD))

typedef char cCollisionScroll_chk_layer[sizeof(ScrollLayer) == 0x14 ? 1 : -1];
typedef char cCollisionScroll_chk_entry[sizeof(ScrollEntry) == 0x14 ? 1 : -1];
typedef char ScrollEntry_chk_normal[(int)&((ScrollEntry *)0)->normal == 0x8 ? 1 : -1];
typedef char ScrollEntry_chk_bounds[(int)&((ScrollEntry *)0)->bounds == 0xA ? 1 : -1];

/* The stage's collision set. */
extern cCollisionScroll D_005CAE50;

/* The constructor: sets the vtable, zeroes the vectors, the tables and the body list. */
cCollisionScroll *func_0012E5C8(cCollisionScroll *self);
/* Find the stage's collision file in its pack and take over its tables; nothing when one is
 * already loaded. */
void func_0012E670(cCollisionScroll *self);
/* Clear data and the eight tables and delete the bodies. */
void InitZeroAndSetup_12E800(cCollisionScroll *self);
/* Delete every body of the list. */
void ClearLinkedNodeList_12ECF0(cCollisionScroll *self);
/* Record i of the keys table (000000.c). */
ScrollKey *Obj0000_Get_Field_20_Plus_A1_Shifted3_1333B8(cCollisionScroll *self, unsigned short i);
/* Turn the layer of that packed name, or every entry whose group has that kind, on or off. */
void cCollisionScroll_SetCollEnableByName(cCollisionScroll *self, long name, int on);
void cCollisionScroll_SetLayerCollEnable(cCollisionScroll *self, unsigned char kind, int on);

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
    unsigned int flags;                 /* 0x08 bit 0 set while the body is active */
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
typedef char cCollisionScrollSolid_board_check[
    (sizeof(((cCollisionScrollSolid *)0)->u.board) == 0x100 - 0xA0) ? 1 : -1];

/* The unit square's corners, x and y at +-0.5 (CornerTables_init, 00103760.c). */
extern cVec D_00462F00[4];
/* The unit cube's corners, x, y and z at +-0.5 (CornerTables_init, 00103760.c). */
extern cVec D_00462F40[8];

/* 1 << n for n = 0..31; the board debug draw copies it to the stack. */
extern const int D_0041D2E0[32];

/* The order of a board body's four corners around its face, and of a box body's for each of its
 * six faces: indices into u.board.corner and u.box.corner (0x13131C; 0x12DF90, 0x131888). */
extern const int D_0041D630[4];
extern const int D_0041D640[6][4];

/* Recompute a box body's eight corners and its axis-aligned bounds. The box table D_0041D558
 * holds it (word 0x41D574). */
void cCollisionScrollSolid_updateBox(cCollisionScrollSolid *self);

/* Debug draw of a board's outline, and with fill set its face filled. */
void func_0012D3C8(cCollisionScrollSolid *self, int mode, int fill);

/* Debug draw of a box body's six faces; mode and fill as for func_0012D3C8. */
void func_0012DEF0(cCollisionScrollSolid *self, int mode, int fill);

/* Debug draw of pts[0..2], or pts[0..3] when quad is set, filled in one colour. */
void func_001334A8(cVec *pts, int quad, int color);

/* Unlinks body from the list, deletes it and counts it out; nothing when it is not listed. */
void func_0012EC58(cCollisionScroll *self, cCollisionScrollSolid *body);

/* Adds a box body for obj at the end of the collision list self (first body
 * at 0x190, count at 0x194) and returns it; 0 when obj is 0 or the body
 * can't be made. The body is cHitRec_constructSixBlob on func_0030F550(0x190). */
cCollisionScrollSolid *func_0012EAD8(cCollisionScroll *self, void *obj, void *mtx, void *v70,
                                     void *v90, void *extent, void *face0, void *face1,
                                     void *face2, void *face3, void *face4, void *face5);

/* Adds a board body for obj at the end of the list and returns it; 0 when obj is 0 or the body
 * can't be made. func_0012CF70 constructs it on func_0030F550(0x100). */
cCollisionScrollSolid *func_0012E990(cCollisionScroll *self, void *obj, float *mtx, cVec *v1,
                                     cVec *v2, const cCollFace *face, float f12, float f13);
cCollisionScrollSolid *func_0012CF70(cCollisionScrollSolid *self, struct cGameObj *obj, float *mtx,
                                     cVec *v1, cVec *v2, float f12, float f13,
                                     const cCollFace *face);

/* Run method 3 of every body; with the follow flag set, call func_001325A0 with the camera's
 * focus or the player's position, then method 2 of every body. */
void ListOwner_updateFollowFocus(cCollisionScroll *self);

/* Debug draw of the faces of the grid cell that holds pos (001325a0.cc). */
void func_001325A0(cCollisionScroll *self, cVec *pos);

extern void func_00133948(void *self, void *boxMin, void *boxMax);
/* Nonzero when the bounds amin..amax and bmin..bmax overlap; self isn't read. */
int func_00133408(cCollisionScroll *self, float *amin, float *amax, float *bmin, float *bmax);

/* Set the query box and find the range of cells it covers; 0 if none (src/cod/0012f288.c:6). */
int func_0012F288(cCollisionScroll *self, cVec *boxMin, cVec *boxMax);
/* Clear the tested bit of the entries of a box of cells (0012f4c8.c), and of one cell's runs that
 * mask picks (0012f600.c). */
void func_0012F600(cCollisionScroll *self, cGridCell *cell, int mask);
void func_0012F4C8(cCollisionScroll *self, unsigned int y0, unsigned int y1, unsigned int z0,
                   unsigned int z1, unsigned int x0, unsigned int x1, int arg);
/* The segment search's test of mesh triangle tri; func_0012ED60 passes each index entry of a
 * cell's run (0x12F054..0x12F068). */
void func_0012F750(cCollisionScroll *self, int tri);
/* The ball search's test of mesh triangle or quad tri; cCollisionScroll_searchBall passes each
 * index entry of a cell's run (0x1323D4..0x132494). */
void cCollisionScroll_testBallTri(cCollisionScroll *self, int tri);
/* Assembly; reads a0 and a1. Tests the ball against the collision bodies (from 0x1311E4) and
 * adds id to a body it touches (0x13180C). cCollisionScroll_searchBall calls it after the grid
 * (0x1324D8). */
void func_001311A0(cCollisionScroll *self, struct cGameObj *id);
/* Assembly; reads a0..a3. */
void func_00130700(cCollisionScroll *self, int *ids, unsigned int max, unsigned int *count);
/* Where radius stands among the arguments is our guess: retail only shows it before exclude
 * (ChkCollScrWall sets $f12 at 0x13315C, $t1 at 0x133160). With it second from last, 3 words of
 * ChkCollScrWall differ (of 261). */
int cCollisionScroll_searchBall(cCollisionScroll *self, struct cGameObj *id, cVec *pos,
                                float radius, cVec *outPos, int mask, int exclude, void *hitFaces,
                                int room, unsigned int *outCount);

/* The run that starts n entries after list. The 16-bit count is our guess. With unsigned int, or
 * unsigned char like the cells' counts, 7 words differ (of 241) in cCollisionScroll_searchBall,
 * all stack slots (0x132220 to 0x132540). With list + count[0] + count[1] written as a sum, 10
 * words differ there and 3 (of 329) in func_0012ED60. */
static __inline__ unsigned short *cGrid_runAt(unsigned short *list, unsigned short n)
{
    return list + n;
}

#endif /* GODHAND_CCOLLISIONSCROLL_H */
