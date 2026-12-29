/* cygnus-2.96 matched TU. */

#include "godhand/mwsfd.h"

__attribute__((section(".text.sfmps_IsEndOfRingBuf")))
int sfmps_IsEndOfRingBuf(SftimHn *hn, unsigned int p)
{
    SupInfo *sup = &sfmps_GetSupSj(hn)->sup;

    if (sup->f0 == 0 && (sup->extra != 0 || sup->f14 != 0))
        return 0;
    return p == sup->buf + sup->size;
}
