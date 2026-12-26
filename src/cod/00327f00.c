/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfHn.h"

extern void func_0032E770(void *a0);
extern void Forward33B658_3389F8(void);
extern void sjmem_GetChunk(int a0, int a1, int a2, int a3);
extern void Forward33B670_338A10(void);
extern void Obj3290_Tramp_0033E6A8_9070(void);
extern void adxstm_BindFile(int a0, int a1, int a2, int a3, int t0);
extern void Obj3290_Tramp_0033E6B0_9088(void);
extern void Forward33B568_33B658(void);
extern void svm_SetCbSvrId(int a0, int a1, int a2, int a3, int t0);
extern int Forward33B5C8_33B670(void);

/* MATCH via cygnus-2.96. */




__attribute__((section(".text.AIXP_ExecHndl")))
void AIXP_ExecHndl(void *a0)
{
    if (SVM_TestAndSet(&D_003D147C)) {
        func_0032E770(a0);
        D_003D147C = 0;
    }
}

/* MATCH via cygnus-2.96. */


__attribute__((section(".text.mwsffrm_CheckAinf")))
void mwsffrm_CheckAinf(int *a0, int *a1)
{
    if (a0[0x64] < a1[0xC]) {
        /* a0 is the play handle, read as words here */
        MWSFTAG_UpdateTagInf((MwsfHn *)a0);
    }
    a0[0x64] = a1[0xC];
}

/* MATCH via cygnus-2.96. */




__attribute__((section(".text.SJMEM_GetChunk")))
void SJMEM_GetChunk(int a0, int a1, int a2, int a3)
{
    Forward33B658_3389F8();
    sjmem_GetChunk(a0, a1, a2, a3);
    Forward33B670_338A10();
}

/* MATCH via cygnus-2.96. */




__attribute__((section(".text.ADXSTM_BindFile")))
void ADXSTM_BindFile(int a0, int a1, int a2, int a3, int t0)
{
    Obj3290_Tramp_0033E6A8_9070();
    adxstm_BindFile(a0, a1, a2, a3, t0);
    Obj3290_Tramp_0033E6B0_9088();
}

/* MATCH via cygnus-2.96. */




__attribute__((section(".text.func_0033BA10")))
int func_0033BA10(int a0, int a1, int a2, int a3, int t0)
{
    Forward33B568_33B658();
    svm_SetCbSvrId(a0, a1, a2, a3, t0);
    return Forward33B5C8_33B670();
}
