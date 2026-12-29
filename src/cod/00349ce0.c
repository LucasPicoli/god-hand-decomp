/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"

/* p rounded up to 32; the casts are for the arithmetic on the address. */
#define SFD_ALIGN32(p) ((void *)(((int)(p) + 0x1F) & -0x20))

/* Copy the caller's ADXT parameters, rounding the two buffer addresses up to 32 bytes. */
__attribute__((section(".text.SFD_SetAdxtPara")))
void SFD_SetAdxtPara(SfdAdxtPara *para)
{
    D_00760D90.f00 = para->f00;
    D_00760D90.f04 = para->f04;
    D_00760D90.buf08 = SFD_ALIGN32(para->buf08);
    D_00760D90.f0C = para->f0C;
    D_00760D90.buf18 = SFD_ALIGN32(para->buf18);
    D_00760D90.f10 = para->f10;
    D_00760D90.f14 = para->f14;
}
