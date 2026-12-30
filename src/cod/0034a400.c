/* cygnus-2.96 matched TU. */
#include "godhand/adxPly.h"
#include "godhand/sftim.h"

/* Find where the ADX stream starts in data, discard what is before it and go on to
 * sfadxt_AdjustSync. */
__attribute__((section(".text.func_0034A400")))
void func_0034A400(SftimHn *hn, void *data, int size, int *done)
{
    SfdAdxt *ax;
    int hdrsize;
    int n;
    *done = 0;
    ax = (SfdAdxt *)hn->aud.adxt;
    if (size < 0x120)
        return;
    if (ADXT_IsHeader(data, size, &hdrsize) == 0) {
        if (SFHDS_GetMuxVerNum(hn) < 0x6C)
            n = sfadxt_SearchAlign(hn, data, size) - (char *)data;
        else
            n = 0;
    } else {
        n = hdrsize;
    }
    *done = n;
    ax->step = sfadxt_AdjustSync;
    hn->discarded += n;
}
