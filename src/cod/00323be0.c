/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/adxPly.h"

extern void adxf_SetCmdHstry(int a, int b, void *c, void *d, int e);
extern void adxf_Stop(void *a0);
extern void ADXSTM_Stop(int a0);
extern void ADXSTM_SetSj_328E38(void *a0, int a1);
extern void ADXSTM_SetPause(void *a0, int a1);
extern void StoreArgAndUpdateChildA(void *obj, int a1);
/* The vsync counter, volatile in adxmThread.h. Not here: retail loads it with a plain %lo
 * (0x329BEC, 0x329C0C), where a volatile read builds the full address first. With the header's
 * declaration 31 words of adxt_start_sj differ (of 66). */
extern int D_003C7418;

__attribute__((section(".text.adxf_Seek")))
int adxf_Seek(void *a0, int a1, int a2) {
    adxf_SetCmdHstry(6, 0, a0, (void *)a1, a2);
    if (a0 == 0) {
        func_0033F130(D_004518B0);
        return -3;
    }
    if (*(signed char *)((char *)a0 + 1) == 2)
        adxf_Stop(a0);
    if (a2 == 0) {
        *(int *)((char *)a0 + 0x14) = a1;
    } else if (a2 == 1) {
        *(int *)((char *)a0 + 0x14) = *(int *)((char *)a0 + 0x14) + a1;
    } else if (a2 == 2) {
        *(int *)((char *)a0 + 0x14) = *(int *)((char *)a0 + 0xC) + a1;
    } else {
        func_0033F130(D_004518D8);
        return -3;
    }
    if (*(int *)((char *)a0 + 0x14) < 0)
        *(int *)((char *)a0 + 0x14) = 0;
    else if (*(int *)((char *)a0 + 0xC) < *(int *)((char *)a0 + 0x14))
        *(int *)((char *)a0 + 0x14) = *(int *)((char *)a0 + 0xC);
    adxf_SetCmdHstry(6, 1, a0, (void *)a1, a2);
    return *(int *)((char *)a0 + 0x14);
}

__attribute__((section(".text.adxf_read_sj32")))
int adxf_read_sj32(void *a0, int a1, int a2) {
    int diff, clamped, result;
    if (func_00328098(*(ADXStm **)((char *)a0 + 4)) != 1)
        ADXSTM_Stop(*(int *)((char *)a0 + 4));
    Forward33B658_33E678();
    diff = *(int *)((char *)a0 + 0xC) - *(int *)((char *)a0 + 0x14);
    *(int *)((char *)a0 + 0x20) = 0;
    clamped = (a1 < diff) ? a1 : diff;
    *(int *)((char *)a0 + 0x18) = *(int *)((char *)a0 + 0x30) + *(int *)((char *)a0 + 0x14);
    *(int *)((char *)a0 + 0x1C) = clamped;
    if (clamped == 0) {
        *(char *)((char *)a0 + 1) = 3;
        result = 0;
    } else {
        ADXSTM_SetEos(*(ADXStm **)((char *)a0 + 4), -1);
        ADXSTM_SetSj_328E38(*(int *)((char *)a0 + 4), a2);
        func_00328CE8(*(int *)((char *)a0 + 4), *(int *)((char *)a0 + 0x2C));
        *(char *)((char *)a0 + 1) = 2;
        *(char *)((char *)a0 + 3) = 0;
        ADXSTM_SetPause(*(int *)((char *)a0 + 4), 0);
        func_003280D8(*(ADXStm **)((char *)a0 + 4), *(int *)((char *)a0 + 0x14));
        func_00328240(*(int *)((char *)a0 + 4), *(int *)((char *)a0 + 0x1C));
        result = *(int *)((char *)a0 + 0x1C);
    }
    Forward33B670_33E690();
    return result;
}

__attribute__((section(".text.adxt_start_sj")))
void adxt_start_sj(AdxPly *adxt, SjObj *sj) {
    int i;

    for (i = 0; i < adxt->maxnch; i++)
        adxt->sjo[i]->vt->reset(adxt->sjo[i]);
    StoreArgAndUpdateChildA(adxt->sjd, (int)sj);    /* (int): AdxSjd.owner holds it as an int */
    adxt->sji = sj;
    ADXSJD_Start(adxt->sjd);
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->lpEndSct = 0x7FFFFFFF;
    adxt->trapSmpl = -1;
    adxt->unk4C = 0;
    adxt->unk71 = 0;
    adxt->baseCount = 0;
    adxt->base = 0;
    adxt->baseVsync = D_003C7418;
    adxt->lpPos = 0;
    if (adxt->pmode == 4)
        func_0032B188((int)adxt, 0);
    if (adxt->amp != 0)
        ADXAMP_Start(adxt->amp);
}
