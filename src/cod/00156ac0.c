/* sn-2.95.3-136 matched TU. */
#include "godhand/lineGeom.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"

__attribute__((section(".text.func_00156AC0")))
float func_00156AC0(cVec *a0, cVec *a1, cVec *a2)
{
    cVec perp;
    CVEC_TEMPS;

    perp = Triangle_edgePerp(a0, a1, a2);
    CVEC_SET_UNIT(perp, &perp);
    CVEC_SUB(a0, a2);
    return perp.x * ret_.x + perp.y * ret_.y + perp.z * ret_.z;
}
