/* sn-2.95.3-136 matched TU. */
#include "godhand/capVu0.h"
#include "godhand/vu0.h"

/* Angle of (x, y) from the x axis, in radians. Both near 0 gives 0; |x| near 0
 * gives +-pi/2 by the sign of y; |y| near 0 gives 0 or +-pi by the sign of x
 * and y. Otherwise VU0 evaluates an odd polynomial in (|y|-|x|)/(|x|+|y|) from
 * D_0042C350, and the signs of x and y place the result in the right quadrant. */
__attribute__((section(".text.capVu0Atan2")))
float capVu0Atan2(float y, float x)
{
    float ax;
    float ay;
    float r;
    float *tbl;

    ax = __builtin_fabsf(x);
    if (ax < 1.0e-5f) {
        ay = __builtin_fabsf(y);
        if (ay < 1.0e-5f) {
            return 0.0f;
        }
        if (y < 0.0f) {
            return -1.5707964f;
        }
        return 1.5707964f;
    }
    ay = __builtin_fabsf(y);
    if (ay < 1.0e-5f) {
        if (x < 0.0f) {
            if (y < 0.0f) {
                return -3.1415927f;
            }
            return 3.1415927f;
        }
        return 0.0f;
    }

    /* Address formed once (0x1F8200, 0x1F8248); our guess at a local.
     * Without tbl: 110 for 109 instructions. */
    tbl = D_0042C350;
    VU0_MFC1_T0(ax);
    VU0_MFC1_T1(ay);
    VU0_LQC2(4, tbl, 0);
    VU0_LQC2(5, tbl, 0x10);
    VU0_LQC2(6, tbl, 0x20);
    VU0_QMTC2_NI_T0(7);
    VU0_QMTC2_NI_T1(8);
    VU0_VADD_X(9, 7, 8);
    VU0_VSUB_X(8, 8, 7);
    VU0_VDIV_X_X(8, 9);
    VU0_VWAITQ();
    VU0_VADDQ_X(7, 0);
    VU0_VMUL_X(8, 7, 7);
    VU0_VMULAX_X(7, 4);
    VU0_VMUL_X(7, 7, 8);
    VU0_VMADDAY_X(7, 4);
    VU0_VMUL_X(7, 7, 8);
    VU0_VMADDAZ_X(7, 4);
    VU0_VMUL_X(7, 7, 8);
    VU0_VMADDAW_X(7, 4);
    VU0_VMUL_X(7, 7, 8);
    VU0_VMADDAX_X(7, 5);
    VU0_VMUL_X(7, 7, 8);
    VU0_VMADDAY_X(7, 5);
    VU0_VMUL_X(7, 7, 8);
    VU0_VMADDAZ_X(7, 5);
    VU0_VMUL_X(7, 7, 8);
    VU0_VMADDAW_X(7, 5);
    VU0_VMADDW_X(7, 6, 0);
    VU0_QMFC2_NI_T0(7);
    VU0_MTC1_T0(r);

    if (x < 0.0f) {
        if (y < 0.0f) {
            r = r - 3.1415927f;
        } else {
            r = 3.1415927f - r;
        }
    } else if (y < 0.0f) {
        r = -r;
    }
    return r;
}
