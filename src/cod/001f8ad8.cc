/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C with the temporaries named, 201 instructions for 197. */
extern "C" {
#include "godhand/boxView.h"
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/mtx.h"
}
#include "godhand/cVecOps.h"

/* m = the three axes of src, and pos as its translation. Written in place, 76 words of 197 differ.
 * The helper is our guess. */
static __inline__ void setMatrix(float (*m)[4], float *src, const cVec &pos)
{
    sceVu0CopyVector(m[0], src);
    sceVu0CopyVector(m[1], src + 4);
    sceVu0CopyVector(m[2], src + 8);
    cVec_set4((cVec *)m[3], pos.x, pos.y, pos.z, 1.0f); /* cast: a row is a vector */
}

extern "C" {

/* 0 when the eight corners of box, placed by mtx, are all beyond one same side of the view, else
 * 1. The corners go through VU0's clip test in two groups of four; each group's last call returns
 * the flags of all four. One test of the six sides: as six ifs, 199 instructions for 197. */
__attribute__((section(".text.func_001F8AD8")))
int func_001F8AD8(cBox *box, float *mtx)
{
    cVecOp c(box->center[0], box->center[1], box->center[2]);

    c = cVec_applied(mtx, c);
    float m[4][4];
    int top;
    int bottom;

    setMatrix(m, mtx, c);
    cVecOp pts[8] = {
        cVecOp(-box->half[0], box->half[1], -box->half[2]),
        cVecOp(box->half[0], box->half[1], -box->half[2]),
        cVecOp(-box->half[0], box->half[1], box->half[2]),
        cVecOp(box->half[0], box->half[1], box->half[2]),
        cVecOp(-box->half[0], -box->half[1], -box->half[2]),
        cVecOp(box->half[0], -box->half[1], -box->half[2]),
        cVecOp(-box->half[0], -box->half[1], box->half[2]),
        cVecOp(box->half[0], -box->half[1], box->half[2])
    };
    cVec out;

    MtxMultiply(&m[0][0], D_005CAFF0[0]->mtx[2], &m[0][0]);
    katVu0ViewVolumeClip(&out, m, &pts[0]);
    func_002A3930(&out, &pts[1]);
    func_002A3930(&out, &pts[3]);
    top = func_002A3930(&out, &pts[2]);
    func_002A3930(&out, &pts[4]);
    func_002A3930(&out, &pts[5]);
    func_002A3930(&out, &pts[7]);
    bottom = func_002A3930(&out, &pts[6]);
    if (((top & CLIP4_NEG_Y) == CLIP4_NEG_Y && (bottom & CLIP4_NEG_Y) == CLIP4_NEG_Y) ||
        ((top & CLIP4_POS_Y) == CLIP4_POS_Y && (bottom & CLIP4_POS_Y) == CLIP4_POS_Y) ||
        ((top & CLIP4_NEG_X) == CLIP4_NEG_X && (bottom & CLIP4_NEG_X) == CLIP4_NEG_X) ||
        ((top & CLIP4_POS_X) == CLIP4_POS_X && (bottom & CLIP4_POS_X) == CLIP4_POS_X) ||
        ((top & CLIP4_NEG_Z) == CLIP4_NEG_Z && (bottom & CLIP4_NEG_Z) == CLIP4_NEG_Z) ||
        ((top & CLIP4_POS_Z) == CLIP4_POS_Z && (bottom & CLIP4_POS_Z) == CLIP4_POS_Z)) {
        return 0;
    }
    return 1;
}

}
