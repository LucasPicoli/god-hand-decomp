/* sn-2.95.3-136 matched TU. */
/* SN C++ (sn-2.95.3-136). The collision manager's pair test: every live kind-1 unit against every
 * live kind-0 unit of a group that its group's mask has, adding each hit and the squared distance
 * between the shapes' positions to both units' hit lists, unless the added unit has unk0D bit 0. */

extern "C" {

#include "godhand/capVu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cVec.h"

/* The shape's virtual methods. (char *): the table's deltas count bytes; the casts of pfn give each
 * slot its type. */
#define SHAPE_FN(s, slot, ret)                                              \
    /* (char *): delta counts bytes; pfn is a void *, cast to the slot */   \
    ((ret (*)(void *))(s)->vt[slot].pfn)((char *)(s) + (s)->vt[slot].delta)
#define SHAPE_CALL(s, m) SHAPE_CALL_##m(s)
#define SHAPE_CALL_getRadius(s) SHAPE_FN(s, CCOLLISION_SHAPE_GETRADIUS, float)
#define SHAPE_CALL_getHeight(s) SHAPE_FN(s, CCOLLISION_SHAPE_GETHEIGHT, float)
#define SHAPE_CALL_getSize(s)   SHAPE_FN(s, CCOLLISION_SHAPE_GETSIZE, cVec)
#define SHAPE_CALL_getCenter(s) SHAPE_FN(s, CCOLLISION_SHAPE_GETCENTER, cVec *)
/* (cCollisionShapeVec *): the shapes passed here carry a vector after the base. */
#define SHAPE_VEC(s) (&((cCollisionShapeVec *)(s))->unk110)

/* These pair tests are typed from retail's calls here (each result is compared with 1, e.g. at
 * 0x2B9B30; arguments go position, radius, matrix, radius). Main's definitions disagree, in
 * argument order, return type or parameter count. The other two are in cCollisionSolid.h. */
extern int Sphere_overlapTest(cVec *a, float ra, cVec *b, float rb);
extern int func_002BB488(cVec *, float, struct cMatrix *, float, float);
extern int Mtx_checkLineDistanceSum(cVec *, float, struct cMatrix *, float, float);
extern int func_002BB760(cVec *, float, struct cMatrix *, cVec *);
extern int func_002BBBA0(cVec *, float, struct cMatrix *, const cVec &);
extern int LengthFromLineAtTurnedOffset(cVec *, float, struct cMatrix *, cVec *);
extern int HitCheck_capsulePairFromMtxInset(struct cMatrix *, float, float,
                                            struct cMatrix *, float, float);
extern int HitCheck_capsulePairFromMtx(struct cMatrix *, float, float,
                                       struct cMatrix *, float, float);
extern int func_002BC6C8(struct cMatrix *, float, float, struct cMatrix *, cVec *);
extern int func_002BCB80(struct cMatrix *, float, float, struct cMatrix *, const cVec &);
extern int func_002BCCC0(struct cMatrix *, float, float, struct cMatrix *, cVec *);
extern int func_002BCD58(struct cMatrix *, float, float, cVec *);
extern int func_002BD078(struct cMatrix *, float, float, struct cMatrix *, cVec *);
extern int func_002BD200(struct cMatrix *, float, float, struct cMatrix *, const cVec &);
extern int func_002BD340(struct cMatrix *, float, float, struct cMatrix *, cVec *);
extern int Mtx_checkLineDistance(struct cMatrix *, float, float, cVec *);
extern int func_002BD4B0(struct cMatrix *, cVec *, struct cMatrix *, cVec *);
extern int func_002BD6A8(struct cMatrix *, cVec *, struct cMatrix *, const cVec &);
extern int func_002BD7E8(struct cMatrix *, cVec *, struct cMatrix *, cVec *);
extern int func_002BD7F8(struct cMatrix *, cVec *, cVec *);
extern int func_002BDA10(struct cMatrix *, const cVec &, struct cMatrix *, cVec *);
extern int cCollisionUtils_checkRectboxPoint(struct cMatrix *, const cVec &, cVec *);

/* The shape's fields, read through accessors: retail evaluates each call's arguments from left to
 * right, which gcc 2.95 does when an argument is an inline call. With direct member reads instead:
 * colMtx 870 for 900 instructions, colPos 894, colRadius 898. */
static inline cVec *colPos(const cCollisionShape *s) { return s->pos; }
static inline struct cMatrix *colMtx(const cCollisionShape *s) { return s->unk70; }
static inline float colRadius(const cCollisionShape *s) { return s->unkE4; }

static inline unsigned char colUnitLive(const cCollisionUnit *self)
{
    return (self->flags & COLL_UNIT_FLAGS_MASK) == COLL_UNIT_FLAGS_LIVE;
}

/* Steering: tested in place, 890 for 900 instructions; returning int or bool, 892. */
static inline unsigned char colHitsHasRoom(const cCollisionHits *self)
{
    if (self->num >= CCOLLISION_HIT_MAX)
        return 0;
    return 1;
}

/* Append the hit; when the list is full, put it over the first entry that is farther away. */
static inline void colHitsAdd(cCollisionHits *self, cCollisionUnit *unit, float dist)
{
    /* Steering: without the == 1, 8 words differ (of 900). */
    if (colHitsHasRoom(self) == 1) {
        self->unit[self->num] = unit;
        self->dist[self->num] = dist;
        self->num++;
    } else {
        for (unsigned int i = 0; i < CCOLLISION_HIT_MAX; i++) {
            if (dist < self->dist[i]) {
                self->unit[i] = unit;
                self->dist[i] = dist;
                break;
            }
        }
    }
}

/* d = a - b, the temporary zeroed in a statement of its own; with CVEC_SET_SUB 8 words differ (of
 * 900). */
#define EM_VEC_SUB(d, a, b)                                     \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

__attribute__((section(".text.func_002B8F48")))
void func_002B8F48(cCollisionManager *self)
{
    cCollisionUnit *a;
    cCollisionUnit *b;

    /* Steering: the == 1 on colUnitLive keeps retail's sltiu; without it 794 words differ (of
     * 900). */
    for (a = self->head; a != 0; a = a->next) {
        if (!(colUnitLive(a) == 1 && a->kind == 1))
            continue;
        for (b = self->head; b != 0; b = b->next) {
            if (!(colUnitLive(b) == 1 && b->kind == 0))
                continue;
            if (!(self->mask[a->group] & (1 << b->group)))
                continue;
            if (Sphere_overlapTest(SHAPE_CALL(a->shape, getCenter), colRadius(a->shape),
                                   SHAPE_CALL(b->shape, getCenter), colRadius(b->shape)) != 1)
                continue;

            int type = 0;
            int swap = 0;
            cCollisionShape *first;
            cCollisionShape *second;
            int hit;

            /* The test that fits the two shapes' kinds; swap is set when b goes first. */
            switch (a->shape->state) {
            case 0:
                switch (b->shape->state) {
                case 0:
                    type = 1;
                    break;
                case 1:
                    type = 2;
                    break;
                case 2:
                    type = 3;
                    break;
                case 3:
                    type = 4;
                    break;
                case 4:
                    type = 5;
                    break;
                case 5:
                    type = 6;
                    break;
                case 6:
                    type = 7;
                    break;
                }
                break;
            case 1:
                switch (b->shape->state) {
                case 0:
                    type = 2;
                    swap = 1;
                    break;
                case 1:
                    type = 8;
                    break;
                case 2:
                    type = 9;
                    break;
                case 3:
                    type = 10;
                    break;
                case 4:
                    type = 11;
                    break;
                case 5:
                    type = 12;
                    break;
                case 6:
                    type = 13;
                    break;
                }
                break;
            case 2:
                switch (b->shape->state) {
                case 0:
                    type = 3;
                    swap = 1;
                    break;
                case 1:
                    type = 9;
                    swap = 1;
                    break;
                case 2:
                    type = 14;
                    break;
                case 3:
                    type = 15;
                    break;
                case 4:
                    type = 16;
                    break;
                case 5:
                    type = 17;
                    break;
                case 6:
                    type = 18;
                    break;
                }
                break;
            case 3:
                switch (b->shape->state) {
                case 0:
                    type = 4;
                    swap = 1;
                    break;
                case 1:
                    type = 10;
                    swap = 1;
                    break;
                case 2:
                    type = 15;
                    swap = 1;
                    break;
                case 3:
                    type = 19;
                    break;
                case 4:
                    type = 20;
                    break;
                case 5:
                    type = 21;
                    break;
                case 6:
                    type = 22;
                    break;
                }
                break;
            case 4:
                switch (b->shape->state) {
                case 0:
                    type = 5;
                    swap = 1;
                    break;
                case 1:
                    type = 11;
                    swap = 1;
                    break;
                case 2:
                    type = 16;
                    swap = 1;
                    break;
                case 3:
                    type = 20;
                    swap = 1;
                    break;
                case 4:
                    type = 23;
                    break;
                case 5:
                    type = 24;
                    break;
                case 6:
                    type = 25;
                    break;
                }
                break;
            case 5:
                switch (b->shape->state) {
                case 0:
                    type = 6;
                    swap = 1;
                    break;
                case 1:
                    type = 12;
                    swap = 1;
                    break;
                case 2:
                    type = 17;
                    swap = 1;
                    break;
                case 3:
                    type = 21;
                    swap = 1;
                    break;
                case 4:
                    type = 24;
                    swap = 1;
                    break;
                case 5:
                case 6:
                    type = 0;
                    break;
                }
                break;
            case 6:
                switch (b->shape->state) {
                case 0:
                    type = 7;
                    swap = 1;
                    break;
                case 1:
                    type = 13;
                    swap = 1;
                    break;
                case 2:
                    type = 18;
                    swap = 1;
                    break;
                case 3:
                    type = 22;
                    swap = 1;
                    break;
                case 4:
                    type = 25;
                    swap = 1;
                    break;
                case 5:
                case 6:
                    type = 0;
                    break;
                }
                break;
            }

            if (swap == 1) {
                first = b->shape;
                second = a->shape;
            } else {
                first = a->shape;
                second = b->shape;
            }

            /* Retail clears hit on both paths, an out-of-range type and case 0; with either one
             * alone, 898 for 900 instructions. */
            hit = 0;
            switch (type) {
            case 2:
                hit = func_002BB488(colPos(first), SHAPE_CALL(first, getRadius), colMtx(second),
                                    SHAPE_CALL(second, getRadius), SHAPE_CALL(second, getHeight));
                break;
            case 3:
                hit = Mtx_checkLineDistanceSum(colPos(first), SHAPE_CALL(first, getRadius),
                                               colMtx(second), SHAPE_CALL(second, getRadius),
                                               SHAPE_CALL(second, getHeight));
                break;
            case 4:
                hit = func_002BB760(colPos(first), SHAPE_CALL(first, getRadius), colMtx(second),
                                    SHAPE_VEC(second));
                break;
            case 5:
                hit = func_002BBBA0(colPos(first), SHAPE_CALL(first, getRadius), colMtx(second),
                                    SHAPE_CALL(second, getSize));
                break;
            case 6:
                hit = LengthFromLineAtTurnedOffset(colPos(first), SHAPE_CALL(first, getRadius),
                                                   colMtx(second), SHAPE_VEC(second));
                break;
            case 1:
            case 7:
                hit = 1;
                break;
            case 8:
                hit = HitCheck_capsulePairFromMtxInset(colMtx(first), SHAPE_CALL(first, getRadius),
                                                       SHAPE_CALL(first, getHeight), colMtx(second),
                                                       SHAPE_CALL(second, getRadius),
                                                       SHAPE_CALL(second, getHeight));
                break;
            case 9:
                hit = HitCheck_capsulePairFromMtx(colMtx(first), SHAPE_CALL(first, getRadius),
                                                  SHAPE_CALL(first, getHeight), colMtx(second),
                                                  SHAPE_CALL(second, getRadius),
                                                  SHAPE_CALL(second, getHeight));
                break;
            case 10:
                hit = func_002BC6C8(colMtx(first), SHAPE_CALL(first, getRadius),
                                    SHAPE_CALL(first, getHeight), colMtx(second),
                                    SHAPE_VEC(second));
                break;
            case 11:
                hit = func_002BCB80(colMtx(first), SHAPE_CALL(first, getRadius),
                                    SHAPE_CALL(first, getHeight), colMtx(second),
                                    SHAPE_CALL(second, getSize));
                break;
            case 12:
                hit = func_002BCCC0(colMtx(first), SHAPE_CALL(first, getRadius),
                                    SHAPE_CALL(first, getHeight), colMtx(second),
                                    SHAPE_VEC(second));
                break;
            case 13:
                hit = func_002BCD58(colMtx(first), SHAPE_CALL(first, getRadius),
                                    SHAPE_CALL(first, getHeight), colPos(second));
                break;
            case 14:
                hit = func_002BCF28(colMtx(first), SHAPE_CALL(first, getRadius),
                                    SHAPE_CALL(first, getHeight), colMtx(second),
                                    SHAPE_CALL(second, getRadius), SHAPE_CALL(second, getHeight));
                break;
            case 15:
                hit = func_002BD078(colMtx(first), SHAPE_CALL(first, getRadius),
                                    SHAPE_CALL(first, getHeight), colMtx(second),
                                    SHAPE_VEC(second));
                break;
            case 16:
                hit = func_002BD200(colMtx(first), SHAPE_CALL(first, getRadius),
                                    SHAPE_CALL(first, getHeight), colMtx(second),
                                    SHAPE_CALL(second, getSize));
                break;
            case 17:
                hit = func_002BD340(colMtx(first), SHAPE_CALL(first, getRadius),
                                    SHAPE_CALL(first, getHeight), colMtx(second),
                                    SHAPE_VEC(second));
                break;
            case 18:
                hit = Mtx_checkLineDistance(colMtx(first), SHAPE_CALL(first, getRadius),
                                            SHAPE_CALL(first, getHeight), colPos(second));
                break;
            case 19:
                hit = func_002BD4B0(colMtx(first), SHAPE_VEC(first), colMtx(second),
                                    SHAPE_VEC(second));
                break;
            case 20:
                hit = func_002BD6A8(colMtx(first), SHAPE_VEC(first), colMtx(second),
                                    SHAPE_CALL(second, getSize));
                break;
            case 21:
                hit = func_002BD7E8(colMtx(first), SHAPE_VEC(first), colMtx(second),
                                    SHAPE_VEC(second));
                break;
            case 22:
                hit = func_002BD7F8(colMtx(first), SHAPE_VEC(first), colPos(second));
                break;
            case 23:
                hit = cCollisionSolid_boxesOverlap(colMtx(first), &SHAPE_CALL(first, getSize),
                                                   colMtx(second), &SHAPE_CALL(second, getSize));
                break;
            case 24:
                hit = func_002BDA10(colMtx(first), SHAPE_CALL(first, getSize), colMtx(second),
                                    SHAPE_VEC(second));
                break;
            case 25:
                hit = cCollisionUtils_checkRectboxPoint(colMtx(first), SHAPE_CALL(first, getSize),
                                                        colPos(second));
                break;
            case 0:
                hit = 0;
                break;
            }

            if (hit == 1) {
                cVec d;
                CVEC_TEMPS;
                float dist;

                CVEC_ZERO(d);
                EM_VEC_SUB(d, a->shape->pos, b->shape->pos);
                dist = capVu0LengthSq(&d);
                if ((b->unk0D & 1) == 0)
                    colHitsAdd(&a->hits, b, dist);
                if ((a->unk0D & 1) == 0)
                    colHitsAdd(&b->hits, a, dist);
            }
        }
    }
}

}
