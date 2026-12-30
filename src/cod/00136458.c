/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"

/* Whether the segment p0 p1 crosses triangle tri against its normal (the two edges from tri[0],
 * crossed). The crossing point goes to out when given. */
__attribute__((section(".text.func_00136458")))
int func_00136458(cVec *p0, cVec *p1, cVec *tri, cVec *out)
{
    cVec n;
    cVec hit;
    CVEC_TEMPS;                 /* the two edges, then the segment's direction */
    cVec tmp2_;                 /* the second edge is built here (sp+0x40) */

    CVEC_ZERO(n);
    CVEC_ZERO(hit);
    CVEC_INIT_SUB_SPLIT_BOUND(ret_, tmp_, &tri[1], &tri[0]);
    CVEC_INIT_SUB_SPLIT_BOUND(tmp_, tmp2_, &tri[2], &tri[0]);
    sceVu0OuterProduct(&n, &ret_, &tmp_);
    CVEC_SUB(p1, p0);
    if (0.0f <= sceVu0InnerProduct(&n, &ret_)) {
        return 0;
    }
    if (func_00135EC8(p0, p1, &n, tri, &hit) == 0) {
        return 0;
    }
    if (func_00136030(tri, &hit) == 0) {
        return 0;
    }
    if (out != 0) {
        cVec_copy3(out, &hit);
    }
    return 1;
}
