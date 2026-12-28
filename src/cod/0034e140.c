/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/sfpts.h"

extern void *getElemInfPtr();
extern int isEnableVidFtr();
extern int Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(void *);
extern int M2VERR_SetCode(int, unsigned int);
extern int Obj34D8_SetGlobalEE0B8_IfField48(void *);
extern void SFPLY_Stop(void *);

__attribute__((section(".text.SFMPV_RestoreCond")))
void SFMPV_RestoreCond(char *obj, int *arr, int count) {
    int *base;
    int s2;
    int i;
    base = *(int **)((char *)obj + 0x1FC0);
    s2 = *base;
    if (s2 == 0) return;
    for (i = 0; i < count; i++) {
        MPV_SetCond(s2, i, arr[i]);
    }
}

__attribute__((section(".text.SFH_AnlyFtrShcFixFlg")))
int SFH_AnlyFtrShcFixFlg(void *a0, int a1, int *out)
{
    void *p;
    unsigned char k;
    unsigned char b;

    k = a1 & 0xFF;
    *out = 0;
    p = getElemInfPtr(a0, k);
    if (p == 0)
        return 0;
    if (isEnableVidFtr(k, p) == 0)
        return 0;
    b = (*(unsigned char *)((char *)p + 0x23)) & 0x10;
    *out = b != 0;
    return 1;
}

__attribute__((section(".text.SFMPS_Init")))
int SFMPS_Init(void)
{
    int r;
    if (func_0034E1B0() != 0) {
        for (;;)
            ;
    }
    r = MPS_Init(8, &D_00762058);
    if (r != 0)
        return SFLIB_SetErr(0, 0xFF000D01);
    D_003EE2E8 = 0;
    return r;
}

__attribute__((section(".text.m2v_RequestStop")))
void m2v_RequestStop(void *a0)
{
    if (Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(a0)) {
        M2VERR_SetCode(0, 0xFF030210);
        return;
    }
    *(int *)((char *)a0 + 0x118) = 1;
}

__attribute__((section(".text.SFPTS_ReadPtsQue")))
int SFPTS_ReadPtsQue(char *p0, int index, unsigned int p2, long long *p3) {
    char *tracks;
    char *track;
    SfptsQue *que;
    int *fb;
    int size, base;
    unsigned int pos;
    tracks = p0 + 0x1310;
    track = tracks + index * 0x74;
    *p3 = -1;
    que = (SfptsQue *)(track + 0x38);   /* (SfptsQue *): the track's queue */
    fb = (int *)(track + 0x10);
    base = fb[2];
    size = fb[3];
    if (que->buf == 0) {
        return 0;
    }
    pos = p2 - size;
    if (p2 < (unsigned int)(base + size)) {   /* (unsigned int): sltu, 0x359570 */
        pos = p2;
    }
    /* (SfptsItem *): p3 is the pts that heads the caller's item */
    sfpts_ReadPtsQueSub(que, pos, (SfptsItem *)p3, base, size);
    return 0;
}

__attribute__((section(".text.SFD_Stop")))
int SFD_Stop(void *thisp) {
    if (Obj34D8_SetGlobalEE0B8_IfField48(thisp)) {
        return SFLIB_SetErr(0, 0xFF000133);
    }
    SFPLY_Stop(thisp);
    *(int *)((char *)thisp + 0x44) = 1;
}
