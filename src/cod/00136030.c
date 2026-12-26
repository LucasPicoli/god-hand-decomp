/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/fpu.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

#define TRI_EDGE_EPS  1e-6f

/* Whether pt, a point on the plane of the triangle tri[0..2], lies inside it. a, b and c are the
 * directions from pt to the corners; pt is inside when b x c points the same way as c x a and
 * a x b. Returns 1 then, or when the dot product that says otherwise is within TRI_EDGE_EPS of 0,
 * else 0. */
__attribute__((section(".text.func_00136030")))
int func_00136030(cVec *tri, cVec *pt)
{
    cVec a;
    cVec b;
    cVec c;
    cVec n1;
    cVec n2;
    cVec n3;
    float d;
    float mag;

    /* b, c and n1 each hold the previous difference first, as in retail's frame (0x13605C,
     * 0x136080, 0x1360A4). One more local for all three: 93 for 92 instructions; straight into a,
     * b and c: 86 for 92. */
    VU0_ZERO_VSUB_XYZ_MEM(&b, 0, &tri[0], pt);
    CVEC_COPY(a, &b);
    VU0_ZERO_VSUB_XYZ_MEM(&c, 0, &tri[1], pt);
    CVEC_COPY(b, &c);
    VU0_ZERO_VSUB_XYZ_MEM(&n1, 0, &tri[2], pt);
    CVEC_COPY(c, &n1);
    sceVu0Normalize(&a, &a);
    sceVu0Normalize(&b, &b);
    sceVu0Normalize(&c, &c);
    cVec_zero(&n1);
    cVec_zero(&n2);
    sceVu0OuterProduct(&n1, &b, &c);
    sceVu0OuterProduct(&n2, &c, &a);
    d = sceVu0InnerProduct(&n1, &n2);
    if (!(d < 0.0f)) { /* d >= 0.0f here and below: 4 words differ (of 92) */
        cVec_zero(&n3);
        sceVu0OuterProduct(&n3, &a, &b);
        d = sceVu0InnerProduct(&n1, &n3);
        if (!(d < 0.0f)) {
            return 1;
        }
    }
    /* __builtin_fabsf(d): 93 for 92 instructions; FPU_ABS_S(d): 94 for 92 */
    FPU_ABS_S_TO(mag, d);
    return mag < TRI_EDGE_EPS;
}
