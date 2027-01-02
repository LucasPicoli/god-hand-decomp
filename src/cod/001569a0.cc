/* sn-2.95.3-136 matched TU. */
/* C++: the returned cVec is built at the address in $a0. As C, 81 for 72 instructions. */
extern "C" {
#include "godhand/lineGeom.h"
#include "godhand/cVec.h"

/* e1 x (e1 x e2), e1 = b - a, e2 = c - a: the in-plane direction across the edge a-b of triangle
 * a, b, c. out names the return value (a g++ extension): retail writes it straight to the address
 * in $a0 (0x156AAC to 0x156AB4). Retail copies the second subtraction's return slot into e2 without
 * operator='s self-check: CVEC_SET_SUB on e2 adds that branch (77 for 72 instructions). */
__attribute__((section(".text.Triangle_edgePerp")))
cVec Triangle_edgePerp(cVec *a, cVec *b, cVec *c) return out;
{
    cVec e1;
    cVec e2;
    CVEC_TEMPS;

    CVEC_ZERO(e1);
    CVEC_ZERO(e2);
    CVEC_SET_SUB(e1, b, a);
    CVEC_SUB(c, a);
    e2.x = ret_.x;
    e2.y = ret_.y;
    e2.z = ret_.z;
    cVec_cross(&ret_, &e1, &e2);
    cVec_cross(&out, &e1, &ret_);
}
}
