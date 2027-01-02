/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/sftim.h"

__attribute__((section(".text.sfply_ChkCondDfl")))
void sfply_ChkCondDfl(void)
{
    if (D_004598E0 == 0x5A5A5A5A) return;
    SFLIB_SetErr(0, 0xFF000201);
}

__attribute__((section(".text.sftim_GetTimeNone")))
int sftim_GetTimeNone(SftimHn *hn, int *time, int *unit)
{
    if (SFTIM_ChkRegularTime(hn, time, unit) == 0) return 0;
    *time = -2;
    *unit = 1;
    return 0;
}
