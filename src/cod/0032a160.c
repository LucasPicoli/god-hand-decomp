/* cygnus-2.96 matched TU. */
#include "godhand/adxPly.h"

extern void NoOp_33E6A8(void);
extern void NoOp_33E6B0(void);
extern void adxt_StartAfs(void *a0, int a1, int a2);
extern void adxt_StartMemIdx(void *a0, int a1, int a2);
extern void Obj33F8_NoOp_FCA0(void);
extern void AIXP_StartAfs(void *a0, int a1, int a2);
extern void Obj33F8_NoOp_FCA8(void);
extern void func_0032DFC0(void *a0, int a1, int a2);
extern void Forward33B658_3389F8(void);
extern void sjmem_EntryErrFunc(void *a0, int a1, int a2);
extern void Forward33B670_338A10(void);

__attribute__((section(".text.func_0032A160")))
void func_0032A160(void *a0, int *a1, int *a2) {
    NoOp_33E6A8();
    adxt_GetTime(a0, a1, a2);
    NoOp_33E6B0();
}

__attribute__((section(".text.func_0032BB48")))
void func_0032BB48(void *a0, int a1, int a2) {
    NoOp_33E6A8();
    adxt_StartAfs(a0, a1, a2);
    NoOp_33E6B0();
}

__attribute__((section(".text.func_0032BDC0")))
void func_0032BDC0(void *a0, int a1, int a2) {
    NoOp_33E6A8();
    adxt_StartMemIdx(a0, a1, a2);
    NoOp_33E6B0();
}

__attribute__((section(".text.func_0032DA28")))
void func_0032DA28(void *a0, int a1, int a2) {
    Obj33F8_NoOp_FCA0();
    AIXP_StartAfs(a0, a1, a2);
    Obj33F8_NoOp_FCA8();
}

__attribute__((section(".text.func_0032DF70")))
void func_0032DF70(void *a0, int a1, int a2) {
    Obj33F8_NoOp_FCA0();
    func_0032DFC0(a0, a1, a2);
    Obj33F8_NoOp_FCA8();
}

__attribute__((section(".text.SJMEM_EntryErrFunc")))
void SJMEM_EntryErrFunc(void *a0, int a1, int a2) {
    Forward33B658_3389F8();
    sjmem_EntryErrFunc(a0, a1, a2);
    Forward33B670_338A10();
}
