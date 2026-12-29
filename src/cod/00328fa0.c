/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/criAix.h"

extern void Obj3260_Tramp_00338788_D3E0(struct RnaObj *rna, int vol);
extern int Obj3290_Tramp_0033BF18_9058(void *a0);
extern void func_003288E0(void *a0);
extern int D_003D04C4;
extern int MWSFSVM_Error(void *a0);

/* MATCH via cygnus-2.96 +drop-freorder. */





__attribute__((section(".text.aixp_Pause")))
void aixp_Pause(AixpHn *hn, int sw)
{
    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452D10);
        return;
    }
    func_0032DC90(hn);
    hn->pause = sw;
    if (hn->stat == AIXP_STAT_PREP) {
        return;
    }
    aixp_pause_track(hn, sw);
}

/* MATCH via cygnus-2.96 +drop-freorder. */





__attribute__((section(".text.adxt_SetOutVol")))
void adxt_SetOutVol(AdxPly *adxt, int vol)
{
    int v;
    if (adxt == 0) {
        func_0033F130(D_004522B8);
        return;
    }
    adxt->outvol = vol;
    if (adxt->useDef == 1) {
        v = ADXSJD_GetDefOutVol(adxt->sjd);
    } else {
        v = 0;
    }
    Obj3260_Tramp_00338788_D3E0(adxt->rna, adxt->outvol + v);
}

/* MATCH via cygnus-2.96 +drop-freorder. */




__attribute__((section(".text.adxstm_OpenCvfs")))
void adxstm_OpenCvfs(int *a0)
{
    if (a0[0x14] == 0) {
        return;
    }
    if (a0[2] != 0) {
        return;
    }
    *((char *)a0 + 0x45) = 1;
    do {
        if (Obj3290_Tramp_0033BF18_9058(&D_003D04C4) == 1) {
            func_003288E0(a0);
            D_003D04C4 = 0;
        }
    } while (*((signed char *)a0 + 0x45) != 0);
}

/* MATCH via cygnus-2.96 +drop-freorder. */



__attribute__((section(".text.func_00344278")))
int func_00344278(int *a0)
{
    int r = 1;
    if (a0[0] == 2) {
        MWSFSVM_Error(&D_004575C8);
        r = 0;
    }
    if ((unsigned int)a0[9] >= 3) {
        MWSFSVM_Error(&D_004575F8);
        r = 0;
    }
    if (a0[4] >= 0xF) {
        MWSFSVM_Error(&D_00457620);
        r = 0;
    }
    return r;
}
