/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/newlibString.h"
#include "godhand/sftim.h"
#include "godhand/ADXStm.h"
#include "godhand/mwsfd.h"

extern void func_0033F590(void);
extern void func_00335950(void);

__attribute__((section(".text.adxf_LoadPtFmgLongNwEx")))
int adxf_LoadPtFmgLongNwEx(int a0, int a1, int a2, int a3, int t0, int t1) {
    return func_00322C68(a0, 0, 0, a1, a2, 0, 0xFFFFF, a3, t0, t1, 1);
}

__attribute__((section(".text.adxstm_Stop")))
void adxstm_Stop(void *a0) {
    ADXSTM_StopNw(a0);
    do {
        func_0033F590();
    } while (*(char *)((char *)a0 + 1) != 1 || *(int *)((char *)a0 + 0x24) != 0);
}

__attribute__((section(".text.LSC_Destroy")))
void LSC_Destroy(void *a0) {
    if (a0 != 0) {
        func_00335950();
        *(char *)a0 = 0;
        func_003A52F0(a0, 0, 0x238);
    }
}

__attribute__((section(".text.mwPlyReleaseSeamless")))
void mwPlyReleaseSeamless(MwsfdHn *mw) {
    if (GetField0OrZero_346828(mw) == 1) {
        mwPlyLinkStm(mw, 0);
        return;
    }
    MWSFSVM_Error(D_00459008, 0);
}

__attribute__((section(".text.SFMPS_Destroy")))
void SFMPS_Destroy(int a0) {
    if (Tramp_MPS_Destroy_34FEE0(**(int**)((char*)a0+0x1F7C))) {
        SFLIB_SetErr((SftimHn *)a0, 0xFF000D0A);
    }
}

__attribute__((section(".text.sftim_AddExtClock")))
void sftim_AddExtClock(SftimHn *hn, int time, int unit) {
    char local[0x10];
    SftimWork *tim = &hn->tim;
    int s1 = UTY_MulDiv(tim->lastTick, time, unit);
    Thunk_func_0033B658(local);
    tim->total = tim->total + s1;
    Thunk_func_0033B670(local);
}
