/* include/godhand/cCollisionSolid.h - cCollisionSolid, one solid collision
 * body, and cCollisionSolidManage, the manager that keeps each owner's solids.
 *
 * The base constructor (cCollisionSolid) clears the state words, zeroes two
 * vectors, points the vtable word at the base table and sets flag bit 0. The
 * sphere constructor runs it, swaps in the sphere table, stores the body
 * matrix and fills the centre and the radius. The record is at least 0x74
 * bytes; its real size is not known.
 *
 * Retail's names, from its symbol table and type info strings: the classes
 * (cCollisionSolid, cCollisionSolidSphere, cCollisionSolidCapsule,
 * cCollisionSolidBox, cCollisionSolidManage, cCollisionSolidManageUnit), the
 * base constructor cCollisionSolid and its destructor cCollisionSolid__dtor,
 * and the manager's six methods (CreateUnit, CreateSphere, SetActive,
 * SetPriority, ReleaseUnit, ChkHit). The other names are ours: the unit's
 * cCollisionSolidManageUnit_clear, __dtor, _setActive and _setPriority, the
 * three body destructors, cCollisionSolid_constructSphere and
 * cCollisionSolid_updateBounds, like the field names, which come from the
 * methods that read and write them. Offsets are exact: every body that uses
 * this header builds byte-identical to retail. A field we can't name yet
 * stays as unkNN padding.
 */
#ifndef GODHAND_CCOLLISIONSOLID_H
#define GODHAND_CCOLLISIONSOLID_H

#include "godhand/cOmBase.h"

struct cGameObj;
/* Retail's matrix type (CreateSphere__21cCollisionSolidManageP8cGameObjRC7cMatrixRC4cVecf);
 * only pointers to it are used. */
struct cMatrix;

#define CSOLID_STATE_SPHERE  1          /* state: the sphere constructor ran */
#define CSOLID_STATE_BOX     3          /* state of a box body (cCollisionSolidBox) */

#define CSOLID_FLAG_ACTIVE   0x1        /* flags: the solid takes part in hit checks */
#define CSOLID_FLAG_HIT      0x2        /* flags: set on both solids of a touching pair */

/* The g++ 2.x method table of a solid body (0x28 bytes): five 8-byte
 * entries, each a this adjustment, an index and the function. */
typedef struct cCollisionSolidVt {
    short unk00[2];
    void *(*typeInfo)(void);            /* 0x04 the class's type info function */
    short dtorDelta;                    /* 0x08 */
    short dtorIndex;
    void (*dtor)(void *self, int flags); /* 0x0C destructor; flags bit 0 frees the body */
    short unk10[2];
    void (*unk14)(void *self);          /* 0x14 */
    short updateBoundsDelta;            /* 0x18 */
    short updateBoundsIndex;
    void (*updateBounds)(void *self);   /* 0x1C cCollisionSolid_updateBounds for a sphere */
    char unk20[8];                      /* 0x20 zero in every table */
} cCollisionSolidVt;

typedef char cCollisionSolidVt_size_check[(sizeof(cCollisionSolidVt) == 0x28) ? 1 : -1];

/* Method tables, named by the type info function each one holds at 0x04:
 * cCollisionSolid (D_0041D808), cCollisionSolidSphere (D_0041D7E0,
 * __tf21cCollisionSolidSphere), cCollisionSolidCapsule (D_0041D7B8,
 * __tf22cCollisionSolidCapsule) and cCollisionSolidBox (D_0041D790,
 * __tf18cCollisionSolidBox). */
extern const cCollisionSolidVt D_0041D808;
extern const cCollisionSolidVt D_0041D7E0;
extern const cCollisionSolidVt D_0041D7B8;
extern const cCollisionSolidVt D_0041D790;

/* The C function cCollisionSolid is the constructor, so the record type has
 * its own name. */
typedef struct cCollisionSolidObj {
    struct cCollisionSolidObj *next;    /* 0x00 next solid of the unit, cleared by the base constructor */
    int state;                          /* 0x04 CSOLID_STATE_* */
    unsigned int flags;                 /* 0x08 CSOLID_FLAG_*; the constructor sets CSOLID_FLAG_ACTIVE */
    char unk0C[4];
    cVec min;                           /* 0x10 bounds, (0, 0, 0, 1) from the constructor */
    cVec max;                           /* 0x20 */
    const cCollisionSolidVt *vt;        /* 0x30 table of the body kind */
    char unk34[0xC];
    const struct cMatrix *body;         /* 0x40 the body's matrix, as CreateSphere is given it */
    char unk44[0xC];
    cVec center;                        /* 0x50 sphere centre, w zeroed */
    cVec unk60;                         /* 0x60 the centre through the body matrix */
    float radius;                       /* 0x70 sphere radius */
} cCollisionSolidObj;

typedef char cCollisionSolid_min_check[((int)&((cCollisionSolidObj *)0)->min == 0x10) ? 1 : -1];
typedef char cCollisionSolid_body_check[((int)&((cCollisionSolidObj *)0)->body == 0x40) ? 1 : -1];
typedef char cCollisionSolid_radius_check[((int)&((cCollisionSolidObj *)0)->radius == 0x70) ? 1 : -1];

/* Base constructor: no next solid, state 0, both bounds (0, 0, 0, 1), base table, CSOLID_FLAG_ACTIVE. */
cCollisionSolidObj *cCollisionSolid(cCollisionSolidObj *self);
/* Base destructor: put the base table back, free the body when flags bit 0 is set. */
void cCollisionSolid__dtor(cCollisionSolidObj *self, int flags);
/* Destructors of the sphere, the capsule and the box: put the class's table
 * back, then run the base destructor. */
void cCollisionSolidSphere__dtor(cCollisionSolidObj *self, int flags);
void cCollisionSolidCapsule__dtor(cCollisionSolidObj *self, int flags);
void cCollisionSolidBox__dtor(cCollisionSolidObj *self, int flags);
/* Sphere constructor: base constructor, sphere table, body matrix, centre, radius. */
cCollisionSolidObj *cCollisionSolid_constructSphere(cCollisionSolidObj *self, const struct cMatrix *body,
                                                    const cVec *center, float radius);

/* A box in world space, as func_00136A88 tests it (0x60 bytes). The box's
 * bounds method (func_00133BC8, updateBounds in D_0041D790) fills one at
 * 0x180: the centre through the body matrix, a copy of the whole body
 * matrix, and x, y, z from the box's 0x60. */
typedef struct cCollisionSolidBoxWorld {
    cVec center;                        /* 0x00 the box's 0x50 through the body matrix */
    cVec axis[3];                       /* 0x10 rows 0..2 of the body matrix */
    cVec pos;                           /* 0x40 row 3 of the body matrix; func_00136A88 doesn't read it */
    cVec size;                          /* 0x50 x, y and z are read */
} cCollisionSolidBoxWorld;

typedef char cCollisionSolidBoxWorld_size_check[(sizeof(cCollisionSolidBoxWorld) == 0x60) ? 1 : -1];

/* A box collision body: the solid record, the eight corners, bottom face
 * first, then the box in world space. At least 0x1E0 bytes; its real size is
 * not known. */
typedef struct cCollisionSolidBox {
    cCollisionSolidObj base;
    char unk74[0xF0 - 0x74];
    cVec corner[8];                     /* 0xF0 0..3 bottom face, 4..7 top face, in order around */
    char unk170[0x10];
    cCollisionSolidBoxWorld world;      /* 0x180 */
} cCollisionSolidBox;

typedef char cCollisionSolidBox_corner_check[((int)&((cCollisionSolidBox *)0)->corner == 0xF0) ? 1 : -1];
typedef char cCollisionSolidBox_world_check[((int)&((cCollisionSolidBox *)0)->world == 0x180) ? 1 : -1];

/* Do boxes a and b overlap? 0 when they can't touch, else *reach is the
 * centre distance below which they overlap (assembly; the parameters as its
 * callers pass them). */
int func_00136A88(const cCollisionSolidBoxWorld *a, const cCollisionSolidBoxWorld *b, float *reach);
/* The point of box closest to p, into *out (assembly; the parameters as func_00134E18 passes them). */
void func_00137670(const cVec *p, const cCollisionSolidBoxWorld *box, cVec *out);
/* Segment vs sphere at center. 1 on a hit; hit, if given, gets first contact (0x2ADFD4). */
int cCollisionSolid_segmentHitsSphere(cVec *start, cVec *end, cVec *center, float radius,
                                      cVec *hit);
/* Nonzero when the boxes of full sizes sizeA and sizeB, standing on the origins of mtxA and
 * mtxB, overlap (func_00136A88). */
int cCollisionSolid_boxesOverlap(void *mtxA, cVec *sizeA, void *mtxB, cVec *sizeB);

#define CSOLID_HIT_MAX       32         /* cCollisionSolidManage.hits */

/* One owner's entry in the manager's list, with the owner's solids. Retail's
 * class name, from Q225cCollisionSolidManageUnit9ePRIORITY in CreateUnit's and
 * SetPriority's symbols. CreateUnit allocates it as 0x40 bytes and
 * func_00134430 builds it. */
typedef struct cCollisionSolidManageUnit {
    struct cGameObj *owner;             /* 0x00 */
    cCollisionSolidObj *first;          /* 0x04 its first solid */
    int priority;                       /* 0x08 cCollisionSolidManageUnit::ePRIORITY. 0: never pushed;
                                         * otherwise the higher of the two takes the whole push,
                                         * equal ones split it by share */
    float share;                        /* 0x0C how much of the push it hands a unit of the same priority */
    struct cCollisionSolidManageUnit *next; /* 0x10 */
    char unk14[0xC];
    cVec min;                           /* 0x20 bounds of all its solids, (0, 0, 0, 1) from func_00134430 */
    cVec max;                           /* 0x30 */
} cCollisionSolidManageUnit;

typedef char cCollisionSolidManageUnit_size_check[(sizeof(cCollisionSolidManageUnit) == 0x40) ? 1 : -1];

/* The solid collision manager: the list of units, one per owner, and the
 * owners the last check hit. Its constructor (func_00134650) clears first,
 * the 32 hits and hitNum; it doesn't write unitNum.
 *
 * 0x8C bytes: it holds only pointers and ints (nothing 16-byte aligned), and
 * no instruction reads or writes 0x8C or past it. Its .bss slot (D_00462FC0,
 * up to D_00463050) is 0x90, which fits either size: it only bounds the
 * record to 0x89..0x90. A 0x8C record lands there because the compilers emit
 * it as .comm sym,140,8, so the next object starts at 0x462FC0 + 0x8C rounded
 * up to 8; a 0x90 record would end at the same label. */
typedef struct cCollisionSolidManage {
    cCollisionSolidManageUnit *first;   /* 0x00 */
    int unitNum;                        /* 0x04 */
    struct cGameObj *hits[CSOLID_HIT_MAX]; /* 0x08 owners hit by the last check */
    unsigned int hitNum;                /* 0x88 */
} cCollisionSolidManage;

typedef char cCollisionSolidManage_size_check[(sizeof(cCollisionSolidManage) == 0x8C) ? 1 : -1];

/* The solid collision manager (g_CollSolidManage in the retail symbol table). */
extern cCollisionSolidManage D_00462FC0;

/* Empty the manager: no units, no live solids, no hits. */
void func_00134690(cCollisionSolidManage *self);

/* Unit constructor: owner, priority and share, no solids, no next unit, both bounds (0, 0, 0, 1). */
cCollisionSolidManageUnit *func_00134430(cCollisionSolidManageUnit *self, struct cGameObj *owner,
                                         int priority, float share);
/* Destroy every solid of the unit through its table's destructor. */
void cCollisionSolidManageUnit_clear(cCollisionSolidManageUnit *self);
/* Unit destructor: cCollisionSolidManageUnit_clear, then free the unit when flags bit 0 is set. */
void cCollisionSolidManageUnit__dtor(cCollisionSolidManageUnit *self, int flags);
/* Add a sphere around center, on the body matrix, at the end of the unit's solids. */
void func_00134520(cCollisionSolidManageUnit *self, const struct cMatrix *body, const cVec *center,
                   float radius);
/* Set CSOLID_FLAG_ACTIVE on every solid of the unit (active == 1), or clear it. */
void cCollisionSolidManageUnit_setActive(cCollisionSolidManageUnit *self, int active);
/* Set the unit's priority. */
void cCollisionSolidManageUnit_setPriority(cCollisionSolidManageUnit *self, int priority);
/* The unit of owner, or 0. */
cCollisionSolidManageUnit *func_001346C8(cCollisionSolidManage *self, struct cGameObj *owner);
/* Give owner a unit at the end of the list, unless it has one. */
void cCollisionSolidManage_CreateUnit(cCollisionSolidManage *self, struct cGameObj *owner, int priority,
                                      float share);
/* Unlink owner's unit, destroy its solids and free it. */
void cCollisionSolidManage_ReleaseUnit(cCollisionSolidManage *self, struct cGameObj *owner);
/* Add a sphere around center, on the body matrix, to owner's unit. */
void cCollisionSolidManage_CreateSphere(cCollisionSolidManage *self, struct cGameObj *owner,
                                        const struct cMatrix *body, const cVec *center, float radius);
/* Mark every solid of owner's unit active (active == 1) or inactive. */
void cCollisionSolidManage_SetActive(cCollisionSolidManage *self, struct cGameObj *owner, int active);
/* Set the priority of owner's unit (a cCollisionSolidManageUnit::ePRIORITY). */
void cCollisionSolidManage_SetPriority(cCollisionSolidManage *self, struct cGameObj *owner, int priority);

/* Push ua's owner out of box b in the ground plane; 0 when the boxes don't touch. */
int cCollisionSolidManage_pushBoxBox(cCollisionSolidManage *self, cCollisionSolidManageUnit *ua,
                                     cCollisionSolidBox *a, cCollisionSolidManageUnit *ub,
                                     cCollisionSolidBox *b);

/* Nonzero when the bounds amin..amax and bmin..bmax overlap; self isn't read. */
int func_00135250(cCollisionSolidManage *self, float *amin, float *amax, float *bmin, float *bmax);
/* Closest point on triangle a, b, c to center, written to *out (assembly). */
void func_00135348(cVec *out, cVec *center, cVec *a, cVec *b, cVec *c);
/* Nonzero when the sphere at center with radius touches triangle a, b, c; on a
 * hit, copies the closest point on the triangle into hit if hit is non-null. */
int SphereTriangle(cVec *center, float radius, cVec *a, cVec *b, cVec *c, cVec *hit);
/* The same for the quad a b c d, tested as the triangles a b d and b c d (00135d50.c). */
int SphereSquare(cVec *center, float radius, cVec *a, cVec *b, cVec *c, cVec *d, cVec *hit);
/* 1 when pt, a point on the plane of the triangle with corners tri[0], tri[1] and tri[2], lies
 * inside it, or when the test that fails is within 1e-6 of 0; else 0. */
int func_00136030(cVec *tri, cVec *pt);
/* 1 when the segment a0..a1 crosses the plane with normal a2 through point a3 (a2 need not be
 * unit length); the crossing point goes to a4 when given (00135ec8.c). */
int func_00135EC8(void *a0, void *a1, void *a2, void *a3, void *a4);
/* func_00136458: 1 when the segment p0..p1 crosses triangle tri against its normal; the crossing
 * point goes to out when given. */
int func_00136458(cVec *p0, cVec *p1, cVec *tri, cVec *out);
/* 1 when p is inside the quad q[0..3], seen along its normal (001361a0.cc). */
int func_001361A0(cVec *q, cVec *p);
/* func_00135EC8 then func_001361A0: 1 when the segment a0..a1 crosses the quad shape, whose
 * normal is a3; the crossing point goes to out when given (001365b8.c). */
int HitProbe_probeHitPoint(void *a0, void *a1, void *shape, void *a3, float *out);
/* 1 when the capsule a0..a1 (radius r0, length len0) and the capsule b0..b1
 * (radius r1, length len1) touch, else 0 (002bc0f8.c; void *: 002bbdb8.c:135 and
 * 002bc470.c:94 pass byte frames and float pointers). */
int func_002BC0F8(void *a0, void *a1, float r0, float len0, void *b0, void *b1, float r1, float len1);
/* func_002BC0F8 for two capsules that run from the origins of mtxA and mtxB
 * along their local y axes, highA and highB long, with radii rA and rB. */
int func_002BCF28(void *mtxA, float rA, float highA, void *mtxB, float rB, float highB);
/* 1 when pt lies at most margin outside each of the six face planes of the box whose eight
 * corners are at box, else 0 (assembly; margin compared at 0x2BBB40, the faces' corner indices
 * at D_003C2600). The loop at 001212d0.c:270 builds the corners. With margin last,
 * func_002BC950 sets $a1 before $f12: 4 words differ (of 140; 0x2BC99C, 0x2BC9A4, 0x2BCB34,
 * 0x2BCB3C). */
int func_002BB868(cVec *pt, float margin, cVec *box);
/* 1 when a, b or a point between them, at most r apart, passes func_002BB868 with box and r,
 * else 0 (002bc950.cc). len is the distance from a to b, as both callers pass it: it sets the
 * spacing, the function doesn't measure it. */
int func_002BC950(cVec *a, cVec *b, float r, float len, cVec *box);
/* The pair tests of the collision manager's shapes, called only from func_002B8F48 and each other.
 * 1 when the two shapes touch, else 0 (func_002B8F48 compares each result with 1, e.g. at
 * 0x2B9B30). The parameter order is the one its calls evaluate them in: each radius and height
 * right after its point or matrix. A capsule runs from its matrix's origin along the local y axis
 * for h; "inset" means its ends are pulled in by its radius first. A box is its eight corners in
 * the matrix's space, or its size: x and z centred on the origin, y up from it. */
/* Spheres a and b, tested on the squared distance (false when they only touch). */
int Sphere_overlapTest(cVec *a, float ra, cVec *b, float rb);
/* Sphere pt, r against an inset capsule. */
int func_002BB488(cVec *pt, float r, void *mtx, float rB, float h);
/* Sphere pt, r against a capsule. */
int Mtx_checkLineDistanceSum(cVec *pt, float r, void *mtx, float rB, float h);
/* Sphere pt, r against the box with eight corners. */
int func_002BB760(cVec *pt, float r, void *mtx, cVec *corner);
/* Sphere pt, r against the box of size. */
int func_002BBBA0(cVec *pt, float r, void *mtx, cVec *size);
/* Sphere pt, r against the segment from mtx's origin to offset. */
int LengthFromLineAtTurnedOffset(cVec *pt, float r, void *mtx, cVec *offset);
/* Two inset capsules. */
int HitCheck_capsulePairFromMtxInset(void *mtxA, float rA, float hA, void *mtxB, float rB,
                                     float hB);
/* Inset capsule A against capsule B. */
int HitCheck_capsulePairFromMtx(void *mtxA, float rA, float hA, void *mtxB, float rB, float hB);
/* Inset capsule A against the box with eight corners. */
int func_002BC6C8(void *mtxA, float rA, float hA, void *mtxB, cVec *corner);
/* Inset capsule A against the box of size. */
int func_002BCB80(void *mtxA, float rA, float hA, void *mtxB, cVec *size);
/* Inset capsule A against a capsule of radius 0 as long as offset, along mtxB's y axis. */
int func_002BCCC0(void *mtxA, float rA, float hA, void *mtxB, cVec *offset);
/* Inset capsule against the point pt. */
int func_002BCD58(void *mtx, float r, float h, cVec *pt);
/* func_002BC6C8 for a capsule that isn't inset. */
int func_002BD078(void *mtxA, float rA, float hA, void *mtxB, cVec *corner);
/* func_002BCB80 for a capsule that isn't inset. */
int func_002BD200(void *mtxA, float rA, float hA, void *mtxB, cVec *size);
/* func_002BCCC0 for a capsule that isn't inset. */
int func_002BD340(void *mtxA, float rA, float hA, void *mtxB, cVec *offset);
/* Capsule against the point pt. */
int Mtx_checkLineDistance(void *mtx, float r, float h, cVec *pt);
/* Two boxes with eight corners each: 1 when a corner of A lies in B or a corner of B lies in A
 * (func_002BB868, 0x2BD618 and 0x2BD648), else 0. */
int cCollisionSolid_boxCornersOverlap(void *mtxA, cVec *cornerA, void *mtxB, cVec *cornerB);
/* The box with eight corners against the box of size. */
int func_002BD6A8(void *mtxA, cVec *corner, void *mtxB, cVec *size);
/* A box with eight corners against a segment: always 0. */
int func_002BD7E8(void *mtxA, cVec *corner, void *mtxB, cVec *offset);
/* The box with eight corners against the point pt. */
int func_002BD7F8(void *mtx, cVec *corner, cVec *pt);
/* The box of size against a segment: always 0. */
int func_002BDA10(void *mtxA, cVec *size, void *mtxB, cVec *offset);
/* The box of size against the point pt. */
int cCollisionUtils_checkRectboxPoint(void *mtx, cVec *size, cVec *pt);
/* Nonzero when sphere a of unit ua touches sphere b of unit ub in the ground
 * plane, pushing ua's owner out by a share of the depth (ub's share at equal
 * priority, all of it below ub's, none above) unless ua's priority is 0. */
int cCollisionSolidManage_pushSphereSphere(cCollisionSolidManage *self, cCollisionSolidManageUnit *ua,
                                           cCollisionSolidObj *a, cCollisionSolidManageUnit *ub,
                                           cCollisionSolidObj *b);
/* Nonzero when sphere a of unit ua touches box b of unit ub, pushing ua's
 * owner out (ub's when swapped); swapped is 1 when the box is the solid being checked. */
int func_00134E18(cCollisionSolidManage *self, cCollisionSolidManageUnit *ua, cCollisionSolidObj *a,
                  cCollisionSolidManageUnit *ub, cCollisionSolidBox *b, int swapped);

/* Refresh the bounds of obj's unit, flag every touching pair of its active
 * solids with the active solids of the other units, list up to
 * CSOLID_HIT_MAX owners hit, and return 1 on any hit. */
int cCollisionSolidManage_ChkHit(cCollisionSolidManage *self, struct cGameObj *obj);

/* The record a line test (ChkCollScrWall, ChkLine) hands back for a hit (retail's name). */
struct AK_HIT_INFO {
    unsigned short kind;                    /* 0x00 of the ground hit; goes to cGameObj.groundKind
                                             * (0x109534, 0x102300). The name is our guess. */
    char unk02[2];
    unsigned int flags;                     /* 0x04 func_00271EB0 tests mask 2 (0x272114) */
};
typedef char AK_HIT_INFO_flags_check[((int)&((struct AK_HIT_INFO *)0)->flags == 0x4) ? 1 : -1];

/* The pair a ChkLine caller keeps: the hit point, then the record of the surface it hit. */
typedef struct LineHit {
    cVec point;                             /* 0x00 */
    struct AK_HIT_INFO *rec;                /* 0x10 */
    char unk14[0xC];
} LineHit;

struct cCollisionScroll;

/* The line test between two points (assembly); on a hit the unit surface normal goes to normal
 * when it is set, and the hit record to *info (callers that read it pass 1 as a7); the other
 * parameters as its callers pass them. */
int ChkLine(void *a0, void *a1, void *a2, cVec *normal, int a4, int a5, struct AK_HIT_INFO **info,
            int a7, int a8, int a9, int a10, int a11, int a12);
/* The height of the ground hit by a line from 0.5 above pos to 20 below it, else pos's own
 * height (0012bb38.c; jal at 0x1BA0CC). */
float Pos_getGroundY(cVec *pos);
/* The segment search from `from` to `to` in the collision set self (D_005CAE50): 0 when data
 * is 0 (0x12EDB0) or the segment's box covers no cell (0x12EF60). Otherwise func_0012F4C8
 * clears the covered triangles' tested bit (0x12EF88), each covered cell that isn't empty
 * (0x12F01C) has the triangle runs mask picks tested (0x12F030..0x12F110), and func_00130700
 * gets ids, idMax and idCount (0x12F160). On a hit, hit gets the hit point, normal the unit
 * surface normal and *count the number of hitFaces entries, each skipped when its pointer is 0
 * (0x12F174..0x12F24C). Returns the hit flag (0x12F250). */
int func_0012ED60(struct cCollisionScroll *self, cVec *from, cVec *to, cVec *hit, cVec *normal,
                  int mask, int exclude, void *hitFaces, int room, unsigned int *count, int *ids,
                  unsigned int idMax, unsigned int *idCount, unsigned char single);

/* Wall test of obj (its posA to pos) within radius; the hit point goes to hit
 * and the record of the wall hit to *info (typed from retail's
 * ChkCollScrWall__FR8cGameObjfP4cVecUiPP11AK_HIT_INFOUiPUi). exclude, room and count go on to
 * cCollisionScroll_searchBall. */
int ChkCollScrWall(struct cGameObj *obj, float radius, cVec *hit, unsigned int exclude,
                   struct AK_HIT_INFO **info, unsigned int room, unsigned int *count);
/* Vertical line test at self's position, from 1.0 above it to drop below it. When self moved 1.5
 * or more across the ground since posA, the line starts at another height: 1.0 above the last
 * floor found walking from posA in 1.5 steps (1.0 above posA when none). The hit point goes to
 * hit, the unit surface normal to normal when it is set, and the hit record to *out when out is
 * set. 1 on a hit, else 0. drop comes second, as in ChkCollScrWall: callers load $f12 ahead of
 * $a3 (0x253CE0, 0x253CE8). */
int func_001329C0(struct cGameObj *self, float drop, cVec *hit, cVec *normal,
                  struct AK_HIT_INFO **out);

#endif
