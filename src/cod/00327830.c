/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"
#include "godhand/adxPly.h"

extern void Obj3270_SetField_9C(int, int);
extern void AC3CNV_Stop(int);

__attribute__((section(".text.ADXSJD_GetLpStartOfst")))
int ADXSJD_GetLpStartOfst(void *sj) {
    AdxSjd *slot = sj;
    if (slot == 0) return 0;
    return Obj33C8_GetField_2C_OrZeroIfNull(slot->adxb);
}

__attribute__((section(".text.adxt_SetLnkSw")))
void adxt_SetLnkSw(int a0, int a1) {
    int v;
    *(unsigned char *)((char *)a0 + 0x98) = a1;
    v = *(int *)((char *)a0 + 0x4);
    if (v != 0) {
        Obj3270_SetField_9C(v, a1);
    }
}

__attribute__((section(".text.SFTIM_IsGetFrmTime")))
int SFTIM_IsGetFrmTime(int a0, int a1) {
    if (a1 == 0) return 0;
    return SFTIM_IsGetFrmTimeTunit(a0, *(int *)((char *)a1 + 0x14), *(int *)((char *)a1 + 0x18));
}

__attribute__((section(".text.AC3LINK_StopAc3")))
void AC3LINK_StopAc3(AdxPly *adxt) {
    int ac3;
    ac3 = adxt->sjd->adxb->ac3;
    if (ac3 != 0) {
        AC3CNV_Stop(ac3);
    }
}
