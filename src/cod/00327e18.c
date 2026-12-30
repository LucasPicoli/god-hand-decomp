/* cygnus-2.96 matched TU. */
#include "godhand/ADXStm.h"
#include "godhand/adxPly.h"
#include "godhand/globals.h"

extern void Obj3290_Tramp_0033E6A8_9070(void);
extern void Obj3290_Tramp_0033E6B0_9088(void);
extern void NoOp_33E6A8(void);
extern int NoOp_33E6B0(void);

__attribute__((section(".text.func_00332808")))
void func_00332808(void *a0, const char *a1) {
    if (D_003D90D4 != 0) {
        D_003D90D4(D_003D90D8, a1, a0);
    }
}

__attribute__((section(".text.ADXSTM_BindFileNw")))
void ADXSTM_BindFileNw(ADXStm *stm, char *fname, void *dir, int ofst, int nsct) {
    Obj3290_Tramp_0033E6A8_9070();
    adxstm_BindFileNw(stm, fname, dir, ofst, nsct);
    Obj3290_Tramp_0033E6B0_9088();
}

__attribute__((section(".text.ADXSTM_ReleaseFileNw")))
void ADXSTM_ReleaseFileNw(ADXStm *stm) {
    Obj3290_Tramp_0033E6A8_9070();
    adxstm_ReleaseFileNw(stm);
    Obj3290_Tramp_0033E6B0_9088();
}

__attribute__((section(".text.ADXSTM_StopNw")))
void ADXSTM_StopNw(ADXStm *stm) {
    Obj3290_Tramp_0033E6A8_9070();
    adxstm_StopNw(stm);
    Obj3290_Tramp_0033E6B0_9088();
}

__attribute__((section(".text.ADXSTM_EntryEosFunc")))
void ADXSTM_EntryEosFunc(ADXStm *stm, void (*fn)(void *obj), void *obj) {
    Obj3290_Tramp_0033E6A8_9070();
    func_00328438(stm, fn, obj);
    Obj3290_Tramp_0033E6B0_9088();
}

__attribute__((section(".text.ADXT_Destroy")))
void ADXT_Destroy(AdxPly *adxt) {
    NoOp_33E6A8();
    adxt_Destroy(adxt);
    NoOp_33E6B0();
}

__attribute__((section(".text.func_0032B188")))
void func_0032B188(int a0, int a1) {
    NoOp_33E6A8();
    adxt_SetLpFlg(a0, a1);
    NoOp_33E6B0();
}

__attribute__((section(".text.SFBUF_GetPrepFlg")))
int SFBUF_GetPrepFlg(int *a0, int a1) {
    int off;
    if (a1 == 8) return 0;
    off = a1 * 116;
    return *(int*)((char*)a0 + (off + 0x1318));
}

__attribute__((section(".text.SFBUF_GetTermFlg")))
int SFBUF_GetTermFlg(int *a0, int a1) {
    int off;
    if (a1 == 8) return 1;
    off = a1 * 116;
    return *(int*)((char*)a0 + (off + 0x131C));
}

__attribute__((section(".text.UTY_MemsetDword")))
void UTY_MemsetDword(void *a0, int a1, unsigned int a2) {
    int *p = (int *)a0 + a2; /* the cast: any record is cleared, a word at a time */
    unsigned int rem = a2 & 0xF;
    if (rem != 0) {
        do {
            *--p = a1;
        } while (--rem != 0);
    }
    a2 >>= 4;
    if (a2 != 0) {
        do {
            *--p = a1; *--p = a1; *--p = a1; *--p = a1;
            *--p = a1; *--p = a1; *--p = a1; *--p = a1;
            *--p = a1; *--p = a1; *--p = a1; *--p = a1;
            *--p = a1; *--p = a1; *--p = a1; *--p = a1;
        } while (--a2 != 0);
    }
}

__attribute__((section(".text.func_00373A58")))
int func_00373A58(void *node) {
    int v = *(int*)((char*)node + 0x4C) & 2;
    return v != 0;
}

__attribute__((section(".text.SdeVmngClose")))
void SdeVmngClose(void *a0) {
    void *p = *(void**)((char*)a0 + 0x8);
    if (p) {
        *(short*)((char*)p + 0x0) = 0;
        *(int*)((char*)p + 0x10) = 0;
        *(int*)((char*)p + 0x14) = 0;
        *(int*)((char*)p + 0x8) = 0;
    }
}

__attribute__((section(".text.SdeVregClose")))
void SdeVregClose(void *a0) {
    *(short*)((char*)a0 + 0x0) = 0;
    *(int*)((char*)a0 + 0x10) = 0;
    *(int*)((char*)a0 + 0x14) = 0;
    *(int*)((char*)a0 + 0x8) = 0;
}
