/* sn-2.95.3-136 matched TU. */
/* C++: the differences are built by cVec's constructors and operator- (cVecOps.h). */
extern "C" {
#include "godhand/cCollisionSolid.h"
#include "godhand/fpu.h"
#include "godhand/sceVu0.h"
}
#include "godhand/cVecOps.h"

/* n . (a x b), the cross product left in w. The name is ours. */
static __inline__ float cVec_turn(cVec *w, cVec *n, cVec *a, cVec *b)
{
    sceVu0OuterProduct(w, a, b);
    return sceVu0InnerProduct(n, w);
}

/* 1 when p is inside the quad q[0..3] seen along its normal, (q[1] - q[0]) x (q[3] - q[0]): for
 * each side, the turn from one corner to the next as seen from p agrees with the normal. At the
 * first turn that does not, 1 only when that turn's dot product is under 1e-6 in size. */
__attribute__((section(".text.func_001361A0")))
int func_001361A0(cVec *q, cVec *p)
{
    cVecOp e[2];
    cVecOp n;
    float d;

    {
        cVecOp r = q[1] - q[0];

        sceVu0Normalize(&e[0], &r);
    }
    {
        cVecOp r = q[3] - q[0];

        sceVu0Normalize(&e[1], &r);
    }
    sceVu0OuterProduct(&n, &e[0], &e[1]);

    cVecOp a;
    cVecOp b;
    cVecOp c;
    cVecOp dd;

    {
        cVecOp r = q[0] - *p;

        sceVu0Normalize(&a, &r);
    }
    {
        cVecOp r = q[1] - *p;

        sceVu0Normalize(&b, &r);
    }
    {
        cVecOp r = q[2] - *p;

        sceVu0Normalize(&c, &r);
    }
    {
        cVec r;
        cVec t;

        /* q[3] - *p with the zeroing as its own statement: retail loads &q[3] after the sqc2
         * (0x136324, 0x136328); as operator-, 2 words differ (of 173). */
        CVEC_ZERO(t);
        VU0_VSUB_XYZ_MEM(&t, 0, &q[3], p);
        CVEC_COPY(r, &t);
        sceVu0Normalize(&dd, &r);
    }

    if (!((d = cVec_turn(&e[0], &n, &a, &b)) < 0.0f ||
          (d = cVec_turn(&e[0], &n, &b, &c)) < 0.0f ||
          (d = cVec_turn(&e[0], &n, &c, &dd)) < 0.0f ||
          (d = cVec_turn(&e[0], &n, &dd, &a)) < 0.0f)) {
        return 1;
    }

    /* abs.s by hand: with __builtin_fabsf reorg pulls it into the branches' delay slots
     * (bc1t at 0x136378), 177 for 173 instructions. */
    float m;
    FPU_ABS_S_TO(m, d);
    return m < 1e-6f;
}
