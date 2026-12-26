/* cygnus-2.96 matched TU. */
#include "godhand/criSj.h"

extern void Forward33B658_3389F8(void);
extern void Forward33B670_338A10(void);
extern void Forward33B658_3403C8(void);
extern void pl2enc_SetPos(void *a0, int a1, int a2);
extern void Forward33B670_3403E0(void);
extern void (*D_003E9D50)(void);
extern void ADXPD_Stop(void *a0);
extern void func_00345090(void);
extern int SFD_SetCond(void *a0, int a1, int a2);

__attribute__((section(".text.func_0033A6D0")))
void func_0033A6D0(SjUni *sj, int id, int len, SjChunk *ck) {
    Forward33B658_3389F8();
    sjuni_GetChunk(sj, id, len, ck);
    Forward33B670_338A10();
}

__attribute__((section(".text.SJUNI_PutChunk")))
void SJUNI_PutChunk(SjUni *sj, int id, SjChunk *ck) {
    Forward33B658_3389F8();
    sjuni_PutChunk(sj, id, ck);
    Forward33B670_338A10();
}

__attribute__((section(".text.SJUNI_UngetChunk")))
void SJUNI_UngetChunk(SjUni *sj, int id, SjChunk *ck) {
    Forward33B658_3389F8();
    sjuni_UngetChunk(sj, id, ck);
    Forward33B670_338A10();
}

__attribute__((section(".text.PL2ENC_SetPos")))
void PL2ENC_SetPos(void *a0, int a1, int a2) {
    Forward33B658_3403C8();
    pl2enc_SetPos(a0, a1, a2);
    Forward33B670_3403E0();
}

__attribute__((section(".text.ADXB_Stop")))
void ADXB_Stop(void *obj) {
    if (*(int *)((char*)obj + 0xE8) != 0) {
        D_003E9D50();
    }
    ADXPD_Stop(*(void **)((char*)obj + 0x8));
    *(int *)((char*)obj + 0x4) = 0;
}

__attribute__((section(".text.MWSFFRM_SetShfCbFn")))
void MWSFFRM_SetShfCbFn(void *obj) {
    int s1 = *(int *)((char*)obj + 0x3C);
    SFD_SetCond((void*)s1, 0x4B, (int)func_00345090);
    SFD_SetCond((void*)s1, 0x4C, (int)obj);
}
