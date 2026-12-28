/* sn-2.95.3-136 matched TU. */
#include "godhand/lineGeom.h"
#include "godhand/cVec.h"

/* *out = e1 x (e1 x e2), e1 = b - a, e2 = c - a: the in-plane direction across the edge
 * a-b of triangle a, b, c. Returns out. Retail copies the second difference into e2 with no
 * self-check, so it is cVec_copy3 (its test folds away for two locals): CVEC_SET_SUB on e2
 * keeps the test (77 for 72 instructions). */
__attribute__((section(".text.func_001565A0")))
cVec *func_001565A0(cVec *out, const cVec *a, const cVec *b, const cVec *c)
{
    cVec e1;
    cVec e2;
    CVEC_TEMPS;

    CVEC_ZERO(e1);
    CVEC_ZERO(e2);
    /* (cVec *): the cVec.h macros hold their operands in non-const pointers. */
    CVEC_SET_SUB(e1, (cVec *)b, (cVec *)a);
    CVEC_SUB((cVec *)c, (cVec *)a);
    cVec_copy3(&e2, &ret_);
    cVec_cross(&ret_, &e1, &e2);
    cVec_cross(out, &e1, &ret_);
    return out;
}
