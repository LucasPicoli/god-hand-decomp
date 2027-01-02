/* sn-2.95.3-136 matched TU. */
/* C++ for cVec's operators. As C, with helpers for them, 160 for 157 instructions. */
extern "C" {

#include "godhand/sceVu0.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/mtx.h"
#include "godhand/espSprite.h"

}
#include "godhand/cVecOps.h"

/* *dst = m * src, in one call. The helper is our guess: retail forms dst's address for this call
 * (0x2FDE94) and again for the next vector in that stack slot (0x2FDF48). With the call in place,
 * 59 words differ (of 157). */
static inline void cVec_setApplied(cVec *dst, void *m, float *src)
{
    sceVu0ApplyMatrix(dst, m, src);
}

extern "C" {

/* Projects the origin of m; returns -1 when that is behind the camera or outside the drawing
 * area. Otherwise projects pos moved by dist away from the camera's eye, writes that point's depth
 * to *depth (50 when it is behind the camera) and its z less the origin's to *zOfs, and returns
 * 0. */
__attribute__((section(".text.func_002FDE60")))
int func_002FDE60(void *m, cVec *pos, float dist, int *depth, float *zOfs)
{
    float z;

    {
        cVec v;
        sceVu0FVECTOR origin = { 0.0f, 0.0f, 0.0f, 1.0f };
        EspQuadVtx screen;
        int x, y;

        cVec_setApplied(&v, m, origin);
        sceVu0DivVector(&v, &v, v.w);
        sceVu0FTOI4Vector(&screen, &v);
        z = (float)screen.z;            /* (float): the depth is a whole number (cvt.s.w) */
        if (screen.z < 0)
            return -1;
        x = screen.x;
        y = screen.y;
        if (x < 0xA0 || x > 0xFF60)
            return -1;
        if (y < 0xA0 || y > 0xFF60)
            return -1;
    }

    cVecOp dir = cVec_diff(*pos, D_005CAFF0[0]->eye);
    cVecOp target = *pos + cVec_unit(dir) * dist;
    float mtx[16];
    cVec p;
    EspQuadVtx screen;
    float w;

    MtxMultiply(mtx, D_005CAFF0[0]->mtx[4], D_005CAFF0[0]->mtx[5]);
    sceVu0ApplyMatrix(&p, mtx, &target);
    w = p.w;
    sceVu0DivVector(&p, &p, w);
    sceVu0FTOI4Vector(&screen, &p);
    if (screen.z < 0) {
        screen.z = D_003C3BBC;
        *depth = 50;
    } else {
        *depth = (int)(w * 10.0f) + 50; /* (int): only whole steps (cvt.w.s) */
    }
    *zOfs = (float)screen.z - z;        /* (float): as above */
    return 0;
}

}
