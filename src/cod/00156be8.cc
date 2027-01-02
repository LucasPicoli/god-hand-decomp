/* sn-2.95.3-136 matched TU. */
/* C++ for cVec's operators and the named return value. As C, with helpers for the operators, 87 for
 * 93 instructions. */
extern "C" {
#include "godhand/lineGeom.h"
}
#include "godhand/cVecOps.h"

extern "C" {

/* a3 moved towards a4 by func_00156AC0(a1, a2, a3). Retail builds the sum on the stack, then copies
 * it to the address in $a0 (0x156D2C to 0x156D34), as a class is returned. cVec is a plain struct,
 * for the C files, so ret names the return value (a g++ extension). */
__attribute__((section(".text.func_00156BE8")))
cVec func_00156BE8(cVec *a1, cVec *a2, cVec *a3, const cVec *a4) return ret;
{
    cVecOp dir;
    float k = func_00156AC0(a1, a2, a3);

    dir = cVec_diff(*a4, *a3);
    dir = cVec_unit(dir) * k;
    {
        cVecOp sum(dir);

        sum += *a3;
        CVEC_STORE(&ret, sum);
    }
}

}
