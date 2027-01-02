/* cygnus-2.96 matched TU. */
#include "godhand/sfmpsDec.h"
#include "godhand/sftim.h"

extern int Forward349480_349468(int a0);
extern void SFBUF_GetFlowCnt(int, int *, int *);
extern long long SFBUF_UpdateFlowCnt(long long, int);

/* MATCH via cygnus-2.96. */


__attribute__((section(".text.func_003492A0")))
int func_003492A0(int a0) {
    int r = 0;
    if (MWSFSVR_GetDecSvrFromIprm(a0) != 1) {
        r = Forward349480_349468(a0);
    }
    return r;
}

/* MATCH via cygnus-2.96. */


__attribute__((section(".text.sfmps_UpdateFlowCnt")))
void sfmps_UpdateFlowCnt(SftimHn *hn) {
    int buf[2];
    int v0 = *(int *)((char *)hn + 0x1324);
    if (v0 != 0) {
        SFBUF_GetFlowCnt(v0, &buf[0], &buf[1]);
        *(long long *)((char *)hn + 0x988) =
            SFBUF_UpdateFlowCnt(*(long long *)((char *)hn + 0x988), buf[0]);
    }
}

/* MATCH via cygnus-2.96. */


__attribute__((section(".text.sfmps_SetOption")))
int sfmps_SetOption(void *a0) {
    int e = **(int **)((char *)a0 + 0x1F7C);
    int r55 = GetArrayElemA0C_35A1C8(a0, 0x55);
    int r56 = GetArrayElemA0C_35A1C8(a0, 0x56);
    return MPS_SetSystemFn(e, r55, r56);
}
