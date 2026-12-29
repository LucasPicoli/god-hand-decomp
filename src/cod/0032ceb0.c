/* cygnus-2.96 matched TU. */

#include "godhand/lsc.h"
#include "godhand/adxPly.h"

/* Puts the handle in ADXT_STAT_ERROR when its stream or its LSC (rsv94) reports an error. */
__attribute__((section(".text.ADXT_ExecRdErrChk")))
void ADXT_ExecRdErrChk(AdxPly *adxt)
{
    if (adxt->stm != 0) {
        if (func_00328098(adxt->stm) == ADXSTM_STAT_ERR) {
            adxt->ercode = -1;
            adxt->stat = ADXT_STAT_ERROR;
        }
    }
    if (adxt->rsv94 != 0) {
        if (func_00335AA0(adxt->rsv94) == 3) {
            adxt->ercode = -1;
            adxt->stat = ADXT_STAT_ERROR;
        }
    }
}
