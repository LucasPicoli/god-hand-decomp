/* include/godhand/cVecOps.h - cVec's operators for the C++ units. Each builds its result in a
 * temporary; copies move the whole quadword, the arithmetic works on x, y and z. The classes are
 * our guess; retail's temporaries and copies are at 0x1647CC..0x164870. */
#ifndef GODHAND_CVECOPS_H
#define GODHAND_CVECOPS_H

#include "godhand/cVec.h"

struct cVecOp : cVec {
    cVecOp() { CVEC_ZERO(*this); }
    cVecOp(const cVec &s) { CVEC_COPY(*this, &s); }
    cVecOp(const cVecOp &s) { CVEC_COPY(*this, &s); }
    cVecOp &operator*=(float k) { CVEC_MUL_SCALAR(*this, k); return *this; }
    cVecOp &operator+=(const cVec &b) { CVEC_ADD_TO(*this, &b); return *this; }
};

/* Returns what *= returns: retail forms the temporary's address before it fills it (0x1647CC,
 * 0x16482C). With the temporary a named local that is returned, 23 words of 173 differ. */
static __inline__ cVecOp operator*(const cVec &v, float k)
{
    return cVecOp(v) *= k;
}

#endif /* GODHAND_CVECOPS_H */
