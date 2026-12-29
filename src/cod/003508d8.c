/* cygnus-2.96 matched TU. */
#include "godhand/mwsfd.h"

/* cygnus-2.96 matched TU. */

typedef struct SfMpv SfMpv;

typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
} SfPrep;

extern int sfmpv_IsPrepEnd(SfMpv *p);
extern void sfmpv_FixedStartTtu(SfMpv *p);

__attribute__((section(".text.sfmpv_ChkPrepFlg")))
void sfmpv_ChkPrepFlg(SfMpv *p)
{
    SfPrep *b = (SfPrep *) ((char *) p + 0x1FB8);
    int f14 = b->f14;
    int f10 = b->f10;

    if (SFBUF_GetPrepFlg((SftimHn *)p, f14) == 1)
        return;
    if (SFBUF_GetPrepFlg((SftimHn *)p, f10) != 1)
        return;
    if (sfmpv_IsPrepEnd(p) == 0)
        return;
    SFBUF_SetPrepFlg((SftimHn *)p, f14, 1);
    sfmpv_FixedStartTtu(p);
}
