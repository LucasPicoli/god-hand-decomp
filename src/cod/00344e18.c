/* cygnus-2.96 matched TU. */

#include "godhand/mwPly.h"

extern void SFD_CalcYccPlane(int a, int b, int c, SfdYccPlane *out);

__attribute__((section(".text.mwPlyCalcYccPlane")))
void mwPlyCalcYccPlane(int a, int b, int c, YccPlane *out)
{
    SfdYccPlane tmp;

    SFD_CalcYccPlane(a, b, c, &tmp);
    mwl_convYccPlaneFromSFD(&tmp, out);
}
