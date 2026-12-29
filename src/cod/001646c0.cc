/* sn-2.95.3-136 matched TU. */
/* SN C++. fp_hazard_rules "mtc1,fpfence": without mtc1 170, without fpfence 172 instructions for
 * 173. -fno-exceptions: no exception frame. */
extern "C" {

#include "godhand/cSpline.h"
#include "godhand/libm.h"

}

#include "godhand/cVecOps.h"

/* *ret = the curve c at t (segment int(t), Hermite blend of its two points and tangents);
 * D_003BD880 when t is past the last point. At t == num - 1 the segment is clamped after seg is
 * subtracted from t (0x16477C), so the result is point[num - 2]. Returns ret. */
extern "C" __attribute__((section(".text.func_001646C0")))
cVec *func_001646C0(cVec *ret, cHermiteCurve *c, float t)
{
    unsigned char seg;
    int last;

    if (c->num - 1 < t) {
        CVEC_COPY(*ret, &D_003BD880);
        return ret;
    }
    /* cast: truncates t to the segment number */
    seg = (int)t;
    t -= seg;
    /* last: with c->num written out in the test and the assignment, 174 for 173 instructions */
    last = c->num - 1;
    if (seg == last) {
        seg = last - 1;
    }
    cVecOp r = c->point[seg]
        * (2.0f * func_003A1F38(t, 3.0f) - func_003A1F38(t, 2.0f) * 3.0f + 1.0f);
    r += c->point[seg + 1] * (func_003A1F38(t, 3.0f) * -2.0f + func_003A1F38(t, 2.0f) * 3.0f);
    r += c->tangent[seg] * (func_003A1F38(t, 3.0f) - 2.0f * func_003A1F38(t, 2.0f) + t);
    r += c->tangent[seg + 1] * (func_003A1F38(t, 3.0f) - func_003A1F38(t, 2.0f));
    CVEC_COPY(*ret, &r);
    return ret;
}
