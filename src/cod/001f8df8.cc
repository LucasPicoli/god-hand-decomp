/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C with the temporaries named, 155 instructions for 157. */
extern "C" {
#include "godhand/boxView.h"
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/mtx.h"
}
#include "godhand/cVecOps.h"

extern "C" {

/* 0 when every corner of box, placed by mtx, is deeper in the view than limit, else 1. A corner's
 * depth is taken to be its w after the camera's first matrix. */
__attribute__((section(".text.func_001F8DF8")))
int func_001F8DF8(cBox *box, float *mtx, float limit)
{
    cVecOp c(box->center[0], box->center[1], box->center[2]);

    c = cVec_applied(mtx, c);
    float m[4][4];
    float nearest;
    int i;

    MtxCopy(&m[0][0], mtx);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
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
    for (i = 0; i < 8; i++) {
        cVec_applyMatrix(&pts[i], m);
        pts[i] += c;
        cVec_applyMatrix(&pts[i], D_005CAFF0[0]->mtx[0]);
    }
    nearest = pts[0].w;
    if (pts[1].w < nearest) {
        nearest = pts[1].w;
    }
    if (pts[2].w < nearest) {
        nearest = pts[2].w;
    }
    if (pts[3].w < nearest) {
        nearest = pts[3].w;
    }
    if (pts[4].w < nearest) {
        nearest = pts[4].w;
    }
    if (pts[5].w < nearest) {
        nearest = pts[5].w;
    }
    if (pts[6].w < nearest) {
        nearest = pts[6].w;
    }
    if (pts[7].w < nearest) {
        nearest = pts[7].w;
    }
    if (limit < nearest) {
        return 0;
    }
    return 1;
}

}
