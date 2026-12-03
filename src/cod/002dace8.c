/* sn-2.95.3-136 matched TU. */
#include "godhand/capVu0.h"
#include "godhand/cVecType.h"
#include "godhand/fpu.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* 1 when pt lies in the box along the segment from -> to: between its ends,
 * within halfW + r of the axis sideways and within halfH + r of it vertically.
 * On a hit it writes the distance from the axis to *dist and the nearest axis
 * point to *onAxis when they are set; else 0. */
__attribute__((section(".text.func_002DACE8")))
int func_002DACE8(cVec *from, cVec *to, cVec *pt, float *dist, cVec *onAxis, float halfW, float halfH,
                  float r)
{
    cVec d;
    cVec tmp;
    float m[16];
    float inv[16];
    cVec p;
    cVec t;
    cVec q;
    float flat;
    float len;

    VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, to, from);
    VU0_LQC2_SQC2_MEM(4, &d, &tmp);
    /* FPU_SQRT_S here and below: __builtin_sqrtf is 144 words
     * off, and with -ffast-math 36. */
    FPU_SQRT_S(flat, d.x * d.x + d.z * d.z);
    FPU_SQRT_S(len, d.x * d.x + d.y * d.y + d.z * d.z);
    {
        float *pm = m; /* bound here: m at each use is 2 words off */
        VU0_VMOVE_XYZW(4, 0);
        VU0_VMR32_XYZW(5, 4);
        VU0_VMR32_XYZW(6, 5);
        VU0_VMR32_XYZW(7, 6);
        VU0_SQC2(4, pm, 0x30);
        VU0_SQC2(5, pm, 0x20);
        VU0_SQC2(6, pm, 0x10);
        VU0_SQC2(7, pm, 0x0);
    }
    func_0030A700(m, m, -capVu0Atan2(d.y, flat));
    sceVu0RotMatrixY(m, m, capVu0Atan2(d.x, d.z));
    sceVu0CopyVector(&m[12], from);
    sceVu0InversMatrix(inv, m);
    {
        cVec *pp = &p; /* bound here: &p at each use is 53 words off */
        VU0_LQC2_SQC2_MEM(4, &p, pt);
        cVec_applyMatrix(pp, inv);
        VU0_LQC2_SQC2_MEM(4, &tmp, pp);
    }
    if (!(0.0f < tmp.z) || !(tmp.z < len)) {
        return 0;
    }
    if (!(-(halfH + r) < tmp.y) || !(tmp.y < halfH + r)) {
        return 0;
    }
    if (-(halfW + r) < tmp.x && tmp.x < halfW + r) {
        if (dist != 0) {
            float dd;
            FPU_SQRT_S(dd, tmp.x * tmp.x + tmp.y * tmp.y);
            *dist = dd;
        }
        if (onAxis != 0) {
            cVec *pq = &q; /* bound here: &q at each use is 8 words off */
            cVec_set4(&p, 0.0f, 0.0f, tmp.z, 1.0f);
            VU0_LQC2_SQC2_MEM(4, &q, &p);
            cVec_applyMatrix(pq, m);
            VU0_LQC2_SQC2_MEM(4, &t, pq);
            cVec_copy3(onAxis, &t);
        }
        return 1;
    }
    return 0;
}
