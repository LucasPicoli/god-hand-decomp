/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* Hand the ADX data waiting in the ring to the current step, and take out what it used. */
__attribute__((section(".text.sfadxt_SupplyData")))
int sfadxt_SupplyData(SftimHn *hn, int *size)
{
    Sint8 *data;
    Sint32 len;
    int used;
    SfdAdxt *ax;
    int r;
    *size = 0;
    ax = (SfdAdxt *)hn->aud.adxt;
    r = sfadxt_RingGetRead(hn, &data, &len);
    if (r != 0)
        return r;
    *size = len;
    ax->step(hn, data, len, &used);
    r = sfadxt_RingAddRead(hn, used);
    if (r != 0)
        return r;
    sfadxt_UpdateFlowCnt(hn);
    return 0;
}
