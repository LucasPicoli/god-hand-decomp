/* sn-2.95.3-136 matched TU. */
/* C++: compiled without exceptions (-fno-exceptions); as plain C, 445 for 443 instructions. */
extern "C" {

#include "godhand/cObjSimple.h"
#include "godhand/cGameObj.h"
#include "godhand/cModel.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/vu0.h"

/* The helpers below are our guess; retail has their code once for each part pair. */

/* A point at part p's world position. */
static __inline__ void Obj_partPos(cVec *out, const cParts *p)
{
    cVec_set4(out, p->mtx[12], p->mtx[13], p->mtx[14], 1.0f);
}

/* 0.03 times the sine of minus the pitch of d. FPU_SQRT_S keeps the root after the operand loads
 * (0x2B7B0C to 0x2B7B1C); with __builtin_sqrtf, 457 for 443 instructions. */
static __inline__ float Obj_swayPitch(const cVec *d)
{
    float s;

    FPU_SQRT_S(s, d->x * d->x + d->z * d->z);
    return capVu0Sin(-capVu0Atan2(d->y, s)) * 0.03f;
}

/* How far part p is from a kept position, in xz. */
static __inline__ float Obj_partMovedXZ(const cParts *p, cVec *from)
{
    cVec a;

    Obj_partPos(&a, p);
    return capVu0MagnitudeXZ(&a.x, &from->x);
}

/* 2 * (d . e - 0.5), clamped to -1..1. The doubling is a statement of its own: as
 * (d . e - 0.5f) * 2.0f, 30 words differ (of 443) (0x2B7C44 to 0x2B7C48). */
static __inline__ float Obj_swayBend(const cVec *d, const cVec *e)
{
    float c;

    c = d->x * e->x + d->y * e->y + d->z * e->z;
    c -= 0.5f;
    c *= 2.0f;
    if (c > 1.0f)
        c = 1.0f;
    if (c < -1.0f)
        c = -1.0f;
    return c;
}

/* Keep part p's position for the next call. */
static __inline__ void Obj_keepPos(cVec *kept, const cParts *p)
{
    cVec a;

    Obj_partPos(&a, p);
    cVec_copy3(kept, &a);
}

/* The pair's two parts, children ilo and ihi. The count cGameObj_childAt stores is at 0x10($sp)
 * (0x2B7A34); with a null count pointer, 441 for 443 instructions. As an inline function
 * returning one part, 91 words differ (of 443). */
#define FETCH_PAIR(lo, hi, ilo, ihi)                                                    \
    {                                                                                   \
        int frame[3];                                                                   \
                                                                                        \
        /* (cGameObj *): children and partNum sit at the cGameObj offsets. */           \
        lo = cGameObj_childAt((cGameObj *)self, frame, ilo);                            \
        hi = cGameObj_childAt((cGameObj *)self, frame, ihi);                            \
    }

/* lean and swing from parts lo and hi, when both exist, and their kept positions
 * ringPos[k] and [k + 1]. A macro: as an inline function that hands lean and swing back through
 * pointers, 445 for 443 instructions. e is declared after the two magnitudes so that it takes
 * 0x30($sp) (0x2B7B98); with e at the top of the block, 441 for 443 instructions. The first
 * difference uses CVEC_SET_SUB_BOUND_VIA_T: with CVEC_SET_SUB_BOUND, 34 words differ (of 443). */
#define PAIR_SWAY(lo, hi, k, lean, swing)                                               \
    if (lo != 0 && hi != 0) {                                                           \
        cVec d;                                                                         \
                                                                                        \
        CVEC_ZERO(d);                                                                   \
        {                                                                               \
            cVec ret_;                                                                  \
            cVec a;                                                                     \
            cVec b;                                                                     \
            cVec tmp_;                                                                  \
                                                                                        \
            Obj_partPos(&a, hi);                                                        \
            Obj_partPos(&b, lo);                                                        \
            CVEC_SET_SUB_BOUND_VIA_T(d, &a, &b);                                        \
        }                                                                               \
        lean = Obj_swayPitch(&d);                                                       \
        mag[0] = Obj_partMovedXZ(hi, &self->ringPos[k]);                                \
        mag[1] = Obj_partMovedXZ(lo, &self->ringPos[(k) + 1]);                          \
        cVec e;                                                                         \
                                                                                        \
        CVEC_ZERO(e);                                                                   \
        {                                                                               \
            CVEC_TEMPS;                                                                 \
                                                                                        \
            CVEC_SUB(&self->ringPos[k], &self->ringPos[(k) + 1]);                       \
            cVec_copy3(&d, &ret_);                                                      \
        }                                                                               \
        {                                                                               \
            cVec ret_;                                                                  \
            cVec a;                                                                     \
            cVec tmp_;                                                                  \
                                                                                        \
            Obj_partPos(&a, hi);                                                        \
            CVEC_SUB(&a, &self->ringPos[k]);                                            \
            cVec_copy3(&e, &ret_);                                                      \
        }                                                                               \
        swing = -Obj_swayBend(&d, &e) * (mag[0] * 0.1f);                                \
        Obj_keepPos(&self->ringPos[k], hi);                                             \
        Obj_keepPos(&self->ringPos[(k) + 1], lo);                                       \
    }

/* Two ring pairs: children 8 and 10 with ringPos[0..1] and limbs 0..2, then children 14 and 16
 * with ringPos[2..3] and limbs 3..5. A missing part skips the pair and the limbs get 0. lean
 * comes from the pair's slope; swing from how far the second part moved and the clamped bend.
 * The kept positions are then updated, lean and swing are halved, and swingAccum is cleared. */
__attribute__((section(".text.cObjSimple_MoveRing")))
void cObjSimple_MoveRing(cObjSimple *self)
{
    float mag[2];               /* mag[1] is stored (0x2B7B94) and never read */
    float lean;
    float swing;

    {
        cParts *lo;
        cParts *hi;

        lean = 0.0f;
        swing = 0.0f;
        FETCH_PAIR(lo, hi, 8, 10);
        PAIR_SWAY(lo, hi, 0, lean, swing);
        lean *= 0.5f;
        swing *= 0.5f;
        cObjSimple_SwingLimb(self, 0, lean, swing);
        cObjSimple_SwingLimb(self, 1, lean, swing);
        cObjSimple_SwingLimb(self, 2, lean, swing);
    }
    {
        cParts *lo;
        cParts *hi;

        lean = 0.0f;
        swing = 0.0f;
        FETCH_PAIR(lo, hi, 14, 16);
        PAIR_SWAY(lo, hi, 2, lean, swing);
        lean *= 0.5f;
        swing *= 0.5f;
        cObjSimple_SwingLimb(self, 3, lean, swing);
        cObjSimple_SwingLimb(self, 4, lean, swing);
        cObjSimple_SwingLimb(self, 5, lean, swing);
    }
    self->swingAccum = 0.0f;
}

}
