/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/adxPly.h"

__attribute__((section(".text.ADXT_ClearErrCode")))
void ADXT_ClearErrCode(AdxPly *adxt)
{
    if (adxt == 0) {
        func_0033F130(D_00452500);
        return;
    }
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
}

__attribute__((section(".text.ADXT_GetNumSctIbuf")))
int ADXT_GetNumSctIbuf(AdxPly *adxt)
{
    SjObj *sj;
    if (adxt == 0) {
        func_0033F130(D_004523D8);
        return -1;
    }
    sj = adxt->sji;
    if (sj != 0) return sj->vt->getNumData(sj, SJ_LANE_FULL) / 2048;
    return 0;
}
