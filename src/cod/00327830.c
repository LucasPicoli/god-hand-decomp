/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"
#include "godhand/adxPly.h"
#include "godhand/sftim.h"

extern void Obj3270_SetField_9C(AdxSjd *, int);
extern void AC3CNV_Stop(int);

__attribute__((section(".text.ADXSJD_GetLpStartOfst")))
int ADXSJD_GetLpStartOfst(void *sj) {
    AdxSjd *slot = sj;
    if (slot == 0) return 0;
    return Obj33C8_GetField_2C_OrZeroIfNull(slot->adxb);
}

__attribute__((section(".text.adxt_SetLnkSw")))
void adxt_SetLnkSw(AdxPly *adxt, int sw) {
    AdxSjd *sjd;
    adxt->lnksw = sw;
    sjd = adxt->sjd;
    if (sjd != 0) {
        Obj3270_SetField_9C(sjd, sw);
    }
}

__attribute__((section(".text.SFTIM_IsGetFrmTime")))
int SFTIM_IsGetFrmTime(SftimHn *hn, SfdFrmInf *inf) {
    if (inf == 0) return 0;
    return SFTIM_IsGetFrmTimeTunit(hn, inf->time, inf->unit);
}

__attribute__((section(".text.AC3LINK_StopAc3")))
void AC3LINK_StopAc3(AdxPly *adxt) {
    int ac3;
    ac3 = adxt->sjd->adxb->ac3;
    if (ac3 != 0) {
        AC3CNV_Stop(ac3);
    }
}
