/* cygnus-2.96 */
#include "godhand/sftim.h"

extern long long D_00766C80;

__attribute__((section(".text.SFTMR_GetTmrUnit")))
long long SFTMR_GetTmrUnit(void)
{
    if (D_00766C80 == 0)
        func_0035BA58();
    return D_00766C80;
}
