/* cygnus-2.96 matched TU. */

#include "godhand/adxPly.h"

/* Tells a started handle's decoder that no more data will come: at the end of the file when playing
 * from one, on every step when playing from memory. */
__attribute__((section(".text.ADXT_ExecRdCompChk")))
void ADXT_ExecRdCompChk(AdxPly *adxt)
{
    if (adxt->stm == 0) {
        return;
    }
    if (GuardedCall_00329FD0_329F98(adxt) == 0) {
        return;
    }
    switch (adxt->pmode) {
    case ADXT_PMODE_FNAME:
    case ADXT_PMODE_AFS:
        if (func_00328098(adxt->stm) == ADXSTM_STAT_EOF) {
            ADXSJD_TermSupply(adxt->sjd);
        }
        break;
    case ADXT_PMODE_MEM:
        ADXSJD_TermSupply(adxt->sjd);
        break;
    case ADXT_PMODE_SJ:
    case 4:
    default:
        break;
    }
}
