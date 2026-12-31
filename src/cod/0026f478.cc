/* sn-2.95.3-136 matched TU. */
/* C++: compiled without exceptions (-fno-exceptions); as plain C, 833 for 825 instructions. */
extern "C" {

#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/vu0.h"

/* The helpers below are our guess; retail has their code once for each part pair. */

/* A point at part p's world position. */
static __inline__ void Em_partPos(cVec *out, const cParts *p)
{
    cVec_set4(out, p->mtx[12], p->mtx[13], p->mtx[14], 1.0f);
}

/* 0.03 times the sine of minus the pitch of d. FPU_SQRT_S keeps the root after the operand loads
 * (0x26F59C to 0x26F5C8); with __builtin_sqrtf, 853 for 825 instructions. */
static __inline__ float Em_swayPitch(const cVec *d)
{
    float s;

    FPU_SQRT_S(s, d->x * d->x + d->z * d->z);
    return capVu0Sin(-capVu0Atan2(d->y, s)) * 0.03f;
}

/* How far part p is from a kept position, in xz. */
static __inline__ float Em_partMovedXZ(const cParts *p, cVec *from)
{
    cVec a;

    Em_partPos(&a, p);
    return capVu0MagnitudeXZ(&a.x, &from->x);
}

/* 2 * (d . e - 0.5), clamped to -1..1. The doubling is a statement of its own: in one expression
 * with the - 0.5f, 60 words differ (of 825) (0x26F6E4 to 0x26F6F8). */
static __inline__ float Em_swayBend(const cVec *d, const cVec *e)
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
static __inline__ void Em_keepPos(cVec *kept, const cParts *p)
{
    cVec a;

    Em_partPos(&a, p);
    cVec_copy3(kept, &a);
}

/* The pair's two parts, children ilo and ihi. The count cGameObj_childAt stores is at 0x10($sp);
 * the block that holds it ends here, so the vectors of PAIR_SWAY can take the slot (d is at
 * 0x10($sp), 0x26F854). As an inline function returning one part, 92 words differ (of 825). */
#define FETCH_PAIR(lo, hi, ilo, ihi)                                                    \
    {                                                                                   \
        int frame[3];                                                                   \
                                                                                        \
        /* (cGameObj *): cEm00 starts with cGameObj's fields. */                        \
        lo = cGameObj_childAt((cGameObj *)self, frame, ilo);                            \
        hi = cGameObj_childAt((cGameObj *)self, frame, ihi);                            \
    }

/* rx and ry from parts lo and hi, when both exist, and their kept positions swayPos[k] and
 * [k + 1]. A macro: as an inline function that hands rx and ry back through pointers or
 * references, 831 for 825 instructions. e is declared mid-block so that it keeps 0x30($sp) to the
 * end and the last two copies of the first pair go to 0x40($sp) (0x26F750); with d, 823 for 825
 * instructions. The first difference is taken with CVEC_SET_SUB_BOUND_VIA_T: with
 * CVEC_SET_SUB_BOUND, 68 words differ (of 825). */
#define PAIR_SWAY(lo, hi, k, rx, ry)                                                    \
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
            Em_partPos(&a, hi);                                                         \
            Em_partPos(&b, lo);                                                         \
            CVEC_SET_SUB_BOUND_VIA_T(d, &a, &b);                                        \
        }                                                                               \
        rx = Em_swayPitch(&d);                                                          \
        mag[0] = Em_partMovedXZ(hi, &self->swayPos[k]);                                 \
        mag[1] = Em_partMovedXZ(lo, &self->swayPos[(k) + 1]);                           \
        cVec e;                                                                         \
                                                                                        \
        CVEC_ZERO(e);                                                                   \
        {                                                                               \
            CVEC_TEMPS;                                                                 \
                                                                                        \
            CVEC_SUB(&self->swayPos[k], &self->swayPos[(k) + 1]);                       \
            cVec_copy3(&d, &ret_);                                                      \
        }                                                                               \
        {                                                                               \
            cVec ret_;                                                                  \
            cVec a;                                                                     \
            cVec tmp_;                                                                  \
                                                                                        \
            Em_partPos(&a, hi);                                                         \
            CVEC_SUB(&a, &self->swayPos[k]);                                            \
            cVec_copy3(&e, &ret_);                                                      \
        }                                                                               \
        ry = -Em_swayBend(&d, &e) * (mag[0] * 0.1f);                                    \
        Em_keepPos(&self->swayPos[k], hi);                                              \
        Em_keepPos(&self->swayPos[(k) + 1], lo);                                        \
    }

/* The sway of enemies 0x250 and 0x251 (0x26F4B8); other enemies are left alone. For four pairs of
 * parts, children 8 and 10, 14 and 16, 7 and 8, 13 and 14, when both exist: rx is 0.03 times the
 * sine of minus the pitch of the second part from the first, atan2(dy, sqrt(dx * dx + dz * dz));
 * ry is 2 * (d . e - 0.5), clamped to -1..1, times -0.1 times how far the second part moved in xz,
 * where d is the second part's kept position less the first's and e is the second part's move.
 * Both kept positions are then updated. A pair with a missing part gets 0 and 0. func_00270160 gets
 * rx and ry for joints 0..2, 3..5, 6 and 7, and unk1940 is cleared. */
__attribute__((section(".text.func_0026F478")))
void func_0026F478(cEm00 *self)
{
    float mag[2];               /* mag[1] is stored (0x26F644) and never read */
    float rx;
    float ry;

    switch (self->emNo) {
    case 0x250:
    case 0x251:
        {
            cParts *lo;
            cParts *hi;

            rx = 0.0f;
            ry = 0.0f;
            FETCH_PAIR(lo, hi, 8, 10);
            PAIR_SWAY(lo, hi, 0, rx, ry);
            func_00270160(self, 0, rx, ry);
            func_00270160(self, 1, rx, ry);
            func_00270160(self, 2, rx, ry);
        }
        {
            cParts *lo;
            cParts *hi;

            rx = 0.0f;
            ry = 0.0f;
            FETCH_PAIR(lo, hi, 14, 16);
            PAIR_SWAY(lo, hi, 2, rx, ry);
            func_00270160(self, 3, rx, ry);
            func_00270160(self, 4, rx, ry);
            func_00270160(self, 5, rx, ry);
        }
        {
            cParts *lo;
            cParts *hi;

            rx = 0.0f;
            ry = 0.0f;
            FETCH_PAIR(lo, hi, 7, 8);
            PAIR_SWAY(lo, hi, 4, rx, ry);
            func_00270160(self, 6, rx, ry);
        }
        {
            cParts *lo;
            cParts *hi;

            rx = 0.0f;
            ry = 0.0f;
            FETCH_PAIR(lo, hi, 13, 14);
            PAIR_SWAY(lo, hi, 6, rx, ry);
            func_00270160(self, 7, rx, ry);
        }
        self->unk1940 = 0.0f;
        break;
    }
}

}
