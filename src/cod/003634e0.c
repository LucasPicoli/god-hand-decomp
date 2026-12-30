/* cygnus-2.96 matched TU. */

#include "godhand/cftRaw.h"

extern void *Obj0000_Get_D_003EEA98_365EB0(void);

/* MATCH via cygnus-2.96 +drop-freorder. */



__attribute__((section(".text.CFT_Ycc420mbToArgb8888mb")))
void CFT_Ycc420mbToArgb8888mb(CftSrc *src, CftDst *dst, SfdYuvTab **tab)
{
    SfdYuvTab *t = *tab;
    if (t == 0)
        t = Obj0000_Get_D_003EEA98_365EB0();
    func_00363528(src, dst, t);
}
