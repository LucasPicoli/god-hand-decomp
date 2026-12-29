/* cygnus-2.96 matched TU. */
#include "godhand/mwsfd.h"

/* 1 once channel 0's write total reaches the prepare size, else 0. The size is
 * hn->prm.prepSize, or the input channel's ring buffer size when that isn't positive, or
 * condition 0x16 when neither is; at most condition 0x16.
 * sfmps_ChkPrepFlg also passes the input channel, hn->ch.sj (0x34F754), which isn't read. */
__attribute__((section(".text.sfmps_IsPrepEnd")))
int sfmps_IsPrepEnd(SftimHn *hn, int ch)
{
    int *cond = hn->cond;       /* retail forms this address and reads 0x58 from it (0x34F8EC) */
    SfdBufCh *buf = sfmps_GetSupSj(hn);
    int n = hn->prm.prepSize;
    int max = cond[0x16];
    int lim;

    if (n <= 0) {
        n = buf->sup.size;
    }
    if (n <= 0) {
        n = max;
    }
    lim = (n < max) ? n : max;
    if (SFBUF_GetWTot(hn, 0) < lim)
        return 0;
    return 1;
}
