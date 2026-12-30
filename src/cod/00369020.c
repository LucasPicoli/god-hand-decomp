/* cygnus-2.96 matched TU. */

#include "godhand/MpsDec.h"

extern MPSLIB *D_003F1A98;

__attribute__((section(".text.mpslib_SearchFreeHn")))
MPS *mpslib_SearchFreeHn(void)
{
    MPSLIB *lib = D_003F1A98;
    MPS *p;
    MPS *q;
    Sint32 i = 0;
    Sint32 n;

    n = lib->num;
    q = lib->hn;
    if (n > 0) {
        p = q;
        do {
            if (p->f0 == 1) {
                return p;
            }
            p++;
            i++;
        } while (i < n);
    }
    return 0;
}
