/* cygnus-2.96: adxt_StopWithoutLsc, stops an ADXT handle: halts its output and decoder, destroys
 * the joint it plays from memory and clears the state. */
#include "godhand/adxPly.h"
#include "godhand/ps2rna.h"

__attribute__((section(".text.adxt_StopWithoutLsc")))
void adxt_StopWithoutLsc(AdxPly *adxt)
{
    SjObj *sj;

    Forward33B658_33E678();
    Obj3260_Tramp_003382A0_D320(adxt->rna, 0);
    Obj3260_Tramp_00338338_D338(adxt->rna, 0);
    PS2RNA_SetDiscardSw(adxt->rna, 1);
    ADXSJD_Stop(adxt->sjd);
    if (adxt->pmode == ADXT_PMODE_MEM) {
        sj = adxt->sji;
        if (sj != 0) {
            adxt->sji = 0;
            sj->vt->destroy(sj);
        }
    }
    if (adxt->amp != 0)
        func_0033C228(adxt->amp);
    adxt->sji = 0;
    adxt->stat = 0;
    adxt->startReq = 0;
    Forward33B670_33E690();
}
