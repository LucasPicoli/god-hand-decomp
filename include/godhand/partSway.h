/* include/godhand/partSway.h - the sway of a pair of body parts, shared by cEm00_swayParts (enemies
 * 0x250 and 0x251, 0026f478.cc) and cObjSimple_MoveRing (002b79e0.cc).
 *
 * The helpers and macros are our guess: retail has their code once for each part pair. The figures
 * are for cEm00_swayParts (825 instructions) and cObjSimple_MoveRing (443), in that order. Both
 * units are C++ and include this header inside extern "C". */
#ifndef GODHAND_PARTSWAY_H
#define GODHAND_PARTSWAY_H

#include "godhand/cGameObj.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/vu0.h"

/* A point at part p's world position. */
static __inline__ void Sway_partPos(cVec *out, const cParts *p)
{
    cVec_set4(out, p->mtx[12], p->mtx[13], p->mtx[14], 1.0f);
}

/* 0.03 times the sine of minus the pitch of d. FPU_SQRT_S keeps the root after the operand loads
 * (0x26F59C to 0x26F5C8, 0x2B7B0C to 0x2B7B1C); with __builtin_sqrtf, 853 and 457
 * instructions. */
static __inline__ float Sway_pitch(const cVec *d)
{
    float s;

    FPU_SQRT_S(s, d->x * d->x + d->z * d->z);
    return capVu0Sin(-capVu0Atan2(d->y, s)) * 0.03f;
}

/* How far part p is from a kept position, in xz. */
static __inline__ float Sway_partMovedXZ(const cParts *p, cVec *from)
{
    cVec a;

    Sway_partPos(&a, p);
    return capVu0MagnitudeXZ(&a.x, &from->x);
}

/* 2 * (d . e - 0.5), clamped to -1..1. The doubling is a statement of its own (0x26F6E4 to
 * 0x26F6F8, 0x2B7C44 to 0x2B7C48): in one expression with the - 0.5f, 60 and 30 words differ. */
static __inline__ float Sway_bend(const cVec *d, const cVec *e)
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
static __inline__ void Sway_keepPos(cVec *kept, const cParts *p)
{
    cVec a;

    Sway_partPos(&a, p);
    cVec_copy3(kept, &a);
}

/* The pair's two parts, self's children ilo and ihi. The count cGameObj_childAt stores is at
 * 0x10($sp) (0x2B7A34); the block that holds it ends here, so the vectors of SWAY_PAIR can take
 * the slot (d is at 0x10($sp), 0x26F854). As an inline function returning one part, 92 and 91
 * words differ. With a null count pointer, cObjSimple_MoveRing has 441 instructions. */
#define SWAY_FETCH_PAIR(lo, hi, ilo, ihi)                                               \
    {                                                                                   \
        int frame[3];                                                                   \
                                                                                        \
        /* (cGameObj *): children and partNum sit at the cGameObj offsets. */           \
        lo = cGameObj_childAt((cGameObj *)self, frame, ilo);                            \
        hi = cGameObj_childAt((cGameObj *)self, frame, ihi);                            \
    }

/* rx and ry from parts lo and hi, when both exist, and their kept positions kept[k] and
 * kept[k + 1]; the caller's mag[2] gets how far each part moved. A macro: as an inline function
 * that hands rx and ry back through pointers, 831 and 445 instructions. e is declared after the
 * two magnitudes so that it takes 0x30($sp) (0x2B7B98) and the last two copies of
 * cEm00_swayParts's first pair go to 0x40($sp) (0x26F750); declared with d, 823 and 441
 * instructions. The first difference is taken with CVEC_SET_SUB_BOUND_VIA_T: with
 * CVEC_SET_SUB_BOUND, 68 and 34 words differ. */
#define SWAY_PAIR(lo, hi, kept, k, rx, ry)                                              \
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
            Sway_partPos(&a, hi);                                                       \
            Sway_partPos(&b, lo);                                                       \
            CVEC_SET_SUB_BOUND_VIA_T(d, &a, &b);                                        \
        }                                                                               \
        rx = Sway_pitch(&d);                                                            \
        mag[0] = Sway_partMovedXZ(hi, &kept[k]);                                        \
        mag[1] = Sway_partMovedXZ(lo, &kept[(k) + 1]);                                  \
        cVec e;                                                                         \
                                                                                        \
        CVEC_ZERO(e);                                                                   \
        {                                                                               \
            CVEC_TEMPS;                                                                 \
                                                                                        \
            CVEC_SUB(&kept[k], &kept[(k) + 1]);                                         \
            cVec_copy3(&d, &ret_);                                                      \
        }                                                                               \
        {                                                                               \
            cVec ret_;                                                                  \
            cVec a;                                                                     \
            cVec tmp_;                                                                  \
                                                                                        \
            Sway_partPos(&a, hi);                                                       \
            CVEC_SUB(&a, &kept[k]);                                                     \
            cVec_copy3(&e, &ret_);                                                      \
        }                                                                               \
        ry = -Sway_bend(&d, &e) * (mag[0] * 0.1f);                                      \
        Sway_keepPos(&kept[k], hi);                                                     \
        Sway_keepPos(&kept[(k) + 1], lo);                                               \
    }

#endif
