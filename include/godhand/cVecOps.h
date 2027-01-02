/* include/godhand/cVecOps.h - cVec's operators for the C++ units. Each builds its result in a
 * temporary; copies move the whole quadword, the arithmetic works on x, y and z. The classes are
 * our guess; retail's temporaries and copies are at 0x1647CC..0x164870. */
#ifndef GODHAND_CVECOPS_H
#define GODHAND_CVECOPS_H

#include "godhand/cVec.h"
extern "C" {
#include "godhand/sceVu0.h"
}

struct cVecOp : cVec {
    cVecOp() { CVEC_ZERO(*this); }
    cVecOp(float fx, float fy, float fz) { x = fx; y = fy; z = fz; w = 1.0f; }
    /* The load and the store are one statement: in func_002F6740 and func_002F7918 retail forms
     * the copy's address first (0x2F67F8, 0x2F79D0). With CVEC_COPY, 2 words differ there and
     * 25 in func_002E7098. */
    cVecOp(const cVec &s) { VU0_LQC2_SQC2_MEM(4, this, &s); }
    cVecOp(const cVecOp &s) { VU0_LQC2_SQC2_MEM(4, this, &s); }
    /* a - b. The zero and the difference are one statement: with two, func_002E7098 is 386
     * instructions for 385. */
    cVecOp(const cVec &a, const cVec &b) { VU0_ZERO_VSUB_XYZ_TO(this, 0, &a, &b); }
    cVecOp &operator=(const cVecOp &s) { cVec_copy3(this, &s); return *this; }
    /* *= and += name this vector as an output operand too: with VU0_VSCALE_XYZ_MEM 25 words of
     * func_002E7098's 385 differ, with CVEC_ADD_TO 14 of func_002F7918's 220. */
    cVecOp &operator*=(float k) { VU0_VSCALE_XYZ_TO(this, 0, k); return *this; }
    /* By the matrix m. (void *): sceVu0.h's helper only reads it. */
    cVecOp &operator*=(const float *m) { cVec_applyMatrix(this, (void *)m); return *this; }
    cVecOp &operator+=(const cVec &b) { VU0_VADD_XYZ_IP_TO(this, 0, &b); return *this; }
};

/* Returns what *= returns: retail forms the temporary's address before it fills it (0x1647CC,
 * 0x16482C). With the temporary a named local that is returned, 23 words of 173 differ. */
static __inline__ cVecOp operator*(const cVec &v, float k)
{
    return cVecOp(v) *= k;
}

/* The matrix m times v, in the same form: retail forms the temporary's address before it fills it
 * and keeps it across the call (0x1F8AE4 to 0x1F8B50, 0x1F8E58 to 0x1F8E60). Our guess. A named
 * function, because 001addf8.cc includes this header in extern "C", which allows one operator*. */
static __inline__ cVecOp cVec_applied(const float *m, const cVec &v)
{
    return cVecOp(v) *= m;
}

static __inline__ cVecOp operator+(const cVec &a, const cVec &b)
{
    return cVecOp(a) += b;
}

static __inline__ cVecOp operator-(const cVec &a, const cVec &b)
{
    cVecOp r(a, b);

    return r;
}

/* a - b, zeroed and subtracted in two statements, where operator- has one, as cVec.h's
 * CVEC_SUB_SPLIT and CVEC_SUB. Retail zeroes, subtracts, then forms the local's address (0x1B51F0
 * to 0x1B5204, 0x2FDF48). The helper is our guess. With operator-, 8 words of func_001B51B0's 159,
 * 8 of func_002FDE60's 157 and 4 of func_001C5F48's 595 differ. */
static __inline__ cVecOp cVec_diff(const cVec &a, const cVec &b)
{
    cVecOp r;

    VU0_VSUB_XYZ_MEM(&r, 0, &a, &b);
    return r;
}

/* v scaled to length 1, from a local returned by value (0x301E40 to 0x301EA0, 0x2FDF58 to
 * 0x2FDFBC). The helper is our guess. */
static __inline__ cVecOp cVec_unit(const cVec &v)
{
    cVec t;

    cVec_unitOf(&t, (cVec *)&v); /* (cVec *): sceVu0.h's helper only reads it. */
    return t;
}

/* All four components equal. unsigned char: retail masks the result with 0xFF (0x2E2EF8,
 * 0x2E7190). */
static __inline__ unsigned char cVec_equal(const cVec &a, const cVec &b)
{
    if (a.x != b.x || a.y != b.y || a.z != b.z || a.w != b.w) {
        return 0;
    }
    return 1;
}

/* a . b over x, y and z. By value: retail copies both vectors first (0x2E3200, 0x2E7498). */
static __inline__ float cVec_dot(cVecOp a, cVecOp b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

#endif /* GODHAND_CVECOPS_H */
