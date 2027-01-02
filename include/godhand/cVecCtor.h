/* include/godhand/cVecCtor.h - cVec with its constructors. SN C++ only.
 *
 * Retail builds these vectors with constructors: two sizes of x, y, 0, 1 on the stack
 * (0x2AAF64 to 0x2AAFD4) and an array of two set from $vf0 by a loop (0x1EC400 to 0x1EC424).
 * The binary names only cVec; a class derived from it is our choice, so that C can keep using
 * the plain record.
 */
#ifndef GODHAND_CVECCTOR_H
#define GODHAND_CVECCTOR_H

#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"

struct cVecCtor : public cVec {
    cVecCtor() { CVEC_ZERO(*this); }
    cVecCtor(float x_, float y_, float z_ = 0.0f, float w_ = 1.0f)
    {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
    /* A copy goes through $vf4 (0x29559C, 0x2955B0 in cEmSetParam_getSetDataPos). */
    cVecCtor(const cVec &v) { VU0_LQC2_SQC2_MEM(4, this, &v); }
    cVecCtor(const cVecCtor &v) { VU0_LQC2_SQC2_MEM(4, this, &v); }
    /* operator= copies x, y and z and skips a vector assigned to itself (0x26E894). */
    cVecCtor &operator=(const cVecCtor &v) { cVec_copy3(this, &v); return *this; }
};

#endif /* GODHAND_CVECCTOR_H */
