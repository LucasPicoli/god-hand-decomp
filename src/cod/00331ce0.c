/* cygnus-2.96 matched TU. */
#include "godhand/criStm.h"
#include "godhand/globals.h"
#include "godhand/IopXfer.h"
#include "godhand/eeKernelFn.h"

extern volatile int D_003D8454;
extern volatile int D_00766C9C;
extern int D_00766C90;
extern int *Obj35D0_GetStringPtr_D00459BF0(void);
extern void initLibWork(int a0, int a1);
extern void Obj35D0_SetFields_a1_Clear4_a2_D718(int *a0, int a1, int a2);
extern int *Obj0000_Get_D_0045A1B0_360790(void);
extern void Tramp_sceSifFreeSysMemory_3B5A50(int a0);
extern void ps2rna_finish_psj(void);
extern void PS2RNA_FinishIopSnd(void);
extern void DTX_Finish(void);
extern void SJX_Finish(void);
extern void SJRMT_Finish(void);

__attribute__((section(".text.SRD_SetLockHost")))
void SRD_SetLockHost(int a0) {
    D_003D8454 = (char)a0;
    D_003D8484 = D_003D8454;
    if (a0 == 1) {
        func_003B1F28(D_004540B8);
    }
}

__attribute__((section(".text.SFH_Init")))
void SFH_Init(int a0, int a1) {
    int t = D_00766C9C;
    if (t <= 0) {
        D_00766C9C = t + 1;
        D_00766C88 = Obj35D0_GetStringPtr_D00459BF0();
        initLibWork(a0, a1);
        Obj35D0_SetFields_a1_Clear4_a2_D718(&D_00766C90, a0, a1);
    }
}

__attribute__((section(".text.SUD_Init")))
void SUD_Init(void) {
    if (D_003EEA6C <= 0) {
        D_00766CA4 = Obj0000_Get_D_0045A1B0_360790();
        D_003EEA6C = D_003EEA6C + 1;
    }
}

__attribute__((section(".text.PS2RNA_Finish")))
void PS2RNA_Finish(void) {
    int n;
    if (D_003E0710 == 1) {
        if (D_003E0708 <= 0) {
            return;
        }
    }
    n = D_003E0754 - 1;
    D_003E0754 = n;
    if (n == 0) {
        Tramp_sceSifFreeSysMemory_3B5A50(D_003E0724);
        D_003E0724 = 0;
        DTX_Destroy(D_003E31A8);
        D_003E31A8 = 0;
        Tramp_sceSifFreeSysMemory_3B5A50(D_003E075C);
        D_003E075C = 0;
        ps2rna_finish_psj();
        PS2RNA_FinishIopSnd();
        DTX_Finish();
        SJX_Finish();
        SJRMT_Finish();
    }
}
