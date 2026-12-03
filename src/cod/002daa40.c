/* sn-2.95.3-136 matched TU. */
#include "godhand/capVu0.h"
#include "godhand/cVecType.h"
#include "godhand/drawPrim.h"
#include "godhand/fpu.h"
#include "godhand/gameWork.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* 1 when pt lies beside the segment from -> to (between its ends) within
 * r0 + r1 of it, writing that distance to *dist and the nearest point of the
 * segment to *onAxis when they are set; else 0. With bit 5 of
 * D_00747A2C.unk00 set it also draws the segment with drawCircleLine, radius
 * r0 + 1 on a hit and r0 otherwise. */
__attribute__((section(".text.func_002DAA40")))
int func_002DAA40(cVec *from, cVec *to, cVec *pt, float *dist, cVec *onAxis, float r0, float r1)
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
    /* FPU_SQRT_S here and below: __builtin_sqrtf is 119 words
     * off, and with -ffast-math 24. */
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
        cVec *pp = &p; /* bound here: &p at each use is 54 words off */
        VU0_LQC2_SQC2_MEM(4, &p, pt);
        cVec_applyMatrix(pp, inv);
        VU0_LQC2_SQC2_MEM(4, &tmp, pp);
    }
    if (0.0f < tmp.z && tmp.z < len) {
        float dd;

        FPU_SQRT_S(dd, tmp.x * tmp.x + tmp.y * tmp.y);
        if (dd < r0 + r1) {
            if (dist != 0) {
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
            /* The flag word read as 64 bits (lw, dsrl): the plain test is 8 words off. */
            {
                unsigned long fl = D_00747A2C.unk00;
                unsigned long bit = (fl >> 5) & 1;

                if (bit) {
                    drawCircleLine(from, to, r0 + 1.0f, 0xFFFF0000U);
                }
            }
            return 1;
        }
    }
    {
        unsigned long fl = D_00747A2C.unk00;
        unsigned long bit = (fl >> 5) & 1;

        if (bit) {
            drawCircleLine(from, to, r0, 0xFFFFFFFFU);
        }
    }
    return 0;
}
