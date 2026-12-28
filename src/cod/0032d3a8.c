/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/sfpts.h"

extern void func_00329D38(int a0, int a1);
extern int Obj34D8_SetGlobalEE0B8_IfField48(int a0, int a1);
extern int GetArrayElemA0C_35A1C8(int a0, int a1);
extern void func_003A52F0(int a0, int a1, int a2);
extern int MPSLIB_CheckHn();
extern int MPSLIB_SetErr();
extern void Obj33F8_Tramp_0033B658_FC70(void);
extern void Obj33F8_Tramp_0033B670_FC88(void);
extern void sftim_GetVtimeTmr(void *, void *, int *, int *);
extern void viBufDelete(void *a0);
extern int ReturnK_003EE2BC_00358A38_358A38(void);
extern void func_0039A998(void *a0);
extern void sceMpegReset(void);
extern void sfmpvp_SaveMpvp(void *a0);
extern unsigned char D_003F1AC8[];
extern unsigned char *D_003F1ABC;
extern void UTY_MemsetDword(int a0, int a1, int a2);
extern void func_00368E68(int a0);
extern int D_003F1A98;
extern int Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(void *);
extern void M2VERR_SetCode(int, unsigned int);
extern void func_00368E80(void *a);
extern void mpslib_InitPack(void *a);
extern void mpslib_InitSys(void *a);
extern void mpslib_InitPket(void *a);
extern void MPSDEC_DecHdMpeg1(void);
extern void SFBUF_RingGetSj(char *a0, int a1, int *a2);
extern void SFBUF_GetFlowCnt(int a0, int *a1, int *a2);
extern long long SFBUF_UpdateFlowCnt(long long a0, int a1);
extern void MPS_GetSysHd(char *a0, char *a1, int a2);
extern void sfadxt_GetFreeChunk(void *a0, int a1, int *out);
extern void MEM_Copy(int a0, int a1, int a2);
extern void sfadxt_PutDataChunk(void *a0, int a1, int *out);

__attribute__((section(".text.aixp_start_track")))
void aixp_start_track(int *a0) {
    int s2, s3;
    int *s1, *s0;
    s0 = a0;
    s3 = 0;
    s2 = func_0032F4C8(*(int *)((char *)s0 + 4));
    if (s2 > 0) {
        s1 = (int *)((char *)s0 + 0xC);
        s0 = (int *)((char *)s0 + 0x94);
        do {
            func_00329D38(*s1, *s0);
            s1++;
            s0++;
            s3++;
        } while (s3 < s2);
    }
}

__attribute__((section(".text.SFD_SetOutVol")))
void SFD_SetOutVol(int a0, int a1) {
    int s0, s1;
    int v0, v1;
    s0 = a0;
    v0 = Obj34D8_SetGlobalEE0B8_IfField48(a0, a1);
    s1 = a1;
    if (v0) {
        SFLIB_SetErr(0, 0xFF0001A3);
        return;
    }
    v0 = GetArrayElemA0C_35A1C8(s0, 6);
    if (!v0) {
        return;
    }
    v0 = *(int *)(s0 + 0x2114);
    v1 = *(int *)(v0 + 0xC);
    ((void (*)(int, int))v1)(s0, s1);
}

__attribute__((section(".text.sfpts_SetupPtsQue")))
void sfpts_SetupPtsQue(SfptsQue *que, void *ptr, int n) {
    /* (int): the buffer's address, rounded up to 8 */
    int top = ((int)ptr + 7) & -8;
    int size = n - (top - (int)ptr);    /* (int): the bytes lost to that */

    func_003A52F0(top, 0, size);
    que->buf = (SfptsItem *)top;        /* (SfptsItem *): the rounded address */
    que->cap = size / (int)sizeof(SfptsItem);   /* (int): a signed divide */
    que->count = 0;
    que->tail = 0;
    que->head = 0;
}

__attribute__((section(".text.MPS_GetPketHd")))
int MPS_GetPketHd(int a0, int a1) {
    int s0 = a0;
    int s1 = a1;
    if (!MPSLIB_CheckHn(a0, a1)) {
        *(long long *)(s1 + 0x0) = *(long long *)(s0 + 0xA8);
        *(long long *)(s1 + 0x8) = *(long long *)(s0 + 0xB0);
        *(long long *)(s1 + 0x10) = *(long long *)(s0 + 0xB8);
        *(long long *)(s1 + 0x18) = *(long long *)(s0 + 0xC0);
        *(long long *)(s1 + 0x20) = *(long long *)(s0 + 0xC8);
        return 0;
    }
    return MPSLIB_SetErr(0, 0xFF020203);
}

__attribute__((section(".text.AIXP_Create")))
int AIXP_Create(int a0, int a1, int a2, int a3) {
    int s1;
    int s0;
    int s3;
    int s2;
    int sp_buf[3];
    int r;

    s1 = a0;
    s0 = a1;
    s3 = a2;
    s2 = a3;

    func_003A52F0(sp_buf, 0, 0xC);
    sp_buf[0] = s1;
    sp_buf[1] = s0;
    sp_buf[2] = 0;
    Obj33F8_Tramp_0033B658_FC70();
    r = func_0032D430(sp_buf, s3, s2);
    Obj33F8_Tramp_0033B670_FC88();
    return r;
}

__attribute__((section(".text.sfply_EnoughAiData")))
int sfply_EnoughAiData(int a0) {
    int *s0;
    int t;
    int v0;
    int v1;
    int a1;
    int *obj;
    int *vt;

    s0 = (int*)a0;
    t = *(int*)((char*)s0 + 0x200C);
    v0 = t << 3;
    v0 -= t;
    v0 <<= 2;
    v0 += t;
    v0 <<= 2;
    s0 = (int*)((char*)s0 + v0 + 0x1320);
    obj = *(int**)((char*)s0 + 4);
    vt = *(int**)obj;
    v0 = ((int(*)(int*, int))vt[9])(obj, 1);
    a1 = *(int*)((char*)s0 + 0xC);
    v1 = (a1 * 4 + a1) * 16 / 100;
    if (v0 < v1) {
        return 0;
    }
    return 1;
}

__attribute__((section(".text.sftim_IsAudioStagnant")))
int sftim_IsAudioStagnant(void *a0) {
    void *s0;
    int s1;
    int v0;
    int v1;
    int sp0;
    int sp4;
    s0 = a0;
    v0 = GetArrayElemA0C_35A1C8(s0, 6);
    if (!v0) {
        return 0;
    }
    s1 = GetArrayElemA0C_35A1C8(s0, 0x33);
    if (!s1) {
        return 0;
    }
    sftim_GetVtimeTmr(s0, (char *)s0 + 0xD30, &sp0, &sp4);
    v0 = sp0;
    v1 = sp4;
    v0 = v0 / v1;
    return s1 < v0;
}

__attribute__((section(".text.sfmpv_CheckViBufSiz")))
int sfmpv_CheckViBufSiz(void *a0) {
    void *s0;
    int s2;
    int s1;
    int v0;
    int v1;

    s0 = a0;
    s2 = *(int *)((char *)s0 + 0x1FC8);
    s1 = SFBUF_GetRingBufSiz(s0, s2);
    v0 = SFBUF_RingGetDataSiz(s0, s2);
    v1 = *(int *)((char *)s0 + 0x28);
    s1 -= v0;
    if (s1 < v1) {
        return SFLIB_SetErr(s0, 0xFF000F1C);
    }
    return 0;
}

__attribute__((section(".text.SFMPVP_Destroy")))
void SFMPVP_Destroy(void *a0) {
    void *s1;
    void *s0;
    int v0;

    s1 = a0;
    v0 = SFMPVP_IsSceMpegUsed(s1);
    if (v0 == 0) {
        return;
    }
    s0 = *(void **)((char *)s1 + 0x1FC0);
    viBufDelete((void *)((char *)s0 + 0x1198));
    v0 = ReturnK_003EE2BC_00358A38_358A38();
    if (v0 == 1) {
        sceMpegReset();
        sfmpvp_SaveMpvp(s1);
        return;
    }
    func_0039A998((void *)((char *)s0 + 0x1150));
}

__attribute__((section(".text.mpvlib_InitClip0255")))
void mpvlib_InitClip0255(void)
{
    unsigned char *p;
    int i;
    int fill;

    p = D_003F1AC8;
    i = 0x17F;
    do {
        *p++ = 0;
        i--;
    } while (i >= 0);

    i = 0;
    do {
        *p++ = (unsigned char)i;
        i++;
    } while (i < 0x100);

    fill = -1;
    i = 0x17F;
    do {
        *p++ = (unsigned char)fill;
        i--;
    } while (i >= 0);

    D_003F1ABC = D_003F1C48;
}

__attribute__((section(".text.mpslib_InitLibWork")))
int mpslib_InitLibWork(int a0, int a1) {
    int *s0;
    int s1;
    int v0;
    int i;

    v0 = a1;
    s0 = &D_003F1A98;
    s1 = a0;
    *s0 = v0;
    UTY_MemsetDword(v0, 0, (s1 << 6) + 4);
    func_00368E68(*s0);
    v0 = *s0;
    *(int *)(v0 + 0xC) = s1;
    v0 = v0 + 0x10;
    if (s1 > 0) {
        i = s1;
        do {
            *(int *)v0 = 1;
            i--;
            v0 = v0 + 0x100;
        } while (i != 0);
    }
    return 0;
}

typedef int (*vtfn)(void *);
typedef void (*vtfnv)(void *);

typedef struct Obj_s {
    vtfn *vtable;
} Obj;






__attribute__((section(".text.sfbuf_InitSjUuid")))
void sfbuf_InitSjUuid(void) {
    char buf[8];
    Obj *s0;

    s0 = func_003395A0(buf, 8, 0);
    D_00760DB0 = s0->vtable[4](s0);
    ((vtfnv)s0->vtable[3])(s0);
    s0 = func_00338B90(buf, 8);
    D_00760DB4 = s0->vtable[4](s0);
    ((vtfnv)s0->vtable[3])(s0);
}

__attribute__((section(".text.m2v_GetVbvBufSiz")))
void m2v_GetVbvBufSiz(void *a0, int *a1, int *a2, int *a3)
{
    char *s0 = (char *)a0 + 0x160;
    int r;
    r = Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(a0);
    if (r == 0) {
        *a1 = *(int *)(s0 + 0x2D8) << 11;
        *a2 = *(int *)(s0 + 0xE4);
        *a3 = -1;
        return;
    }
    M2VERR_SetCode(0, 0xFF03020F);
}

struct block32_00368BC8 { long long a, b, c, d; } __attribute__((packed));

__attribute__((section(".text.MPS_GetLastSysHd")))
int MPS_GetLastSysHd(int a0, int a1) {
    if (MPSLIB_CheckHn((void *)a0)) {
        return MPSLIB_SetErr(0, 0xFF020202u);
    }
    *(struct block32_00368BC8 *)a1 = *(struct block32_00368BC8 *)((char *)a0 + 0x28);
    return 0;
}

__attribute__((section(".text.mpslib_InitHn")))
void *mpslib_InitHn(void *a0) {
    void *s0;
    int s1;
    s0 = a0;
    s1 = 2;
    UTY_MemsetDword(a0, 0, 0x40);
    *(int *)((char *)s0 + 0x00) = s1;
    func_00368E80((char *)s0 + 4);
    *(int *)((char *)s0 + 0x10) = s1;
    mpslib_InitPack((char *)s0 + 0x18);
    mpslib_InitSys((char *)s0 + 0x28);
    mpslib_InitSys((char *)s0 + 0x48);
    mpslib_InitSys((char *)s0 + 0x68);
    mpslib_InitSys((char *)s0 + 0x88);
    mpslib_InitPket((char *)s0 + 0xA8);
    *(int *)((char *)s0 + 0xD0) = 0;
    *(int *)((char *)s0 + 0xD4) = (int)MPSDEC_DecHdMpeg1;
    *(int *)((char *)s0 + 0xD8) = 0;
    *(int *)((char *)s0 + 0xDC) = 0;
    *(int *)((char *)s0 + 0xE0) = 0;
    *(int *)((char *)s0 + 0xE4) = 0;
    *(int *)((char *)s0 + 0xE8) = 0;
    return s0;
}

__attribute__((section(".text.sfadxt_UpdateFlowCnt")))
void sfadxt_UpdateFlowCnt(char *a0) {
    int local;
    int buf1;
    int buf2;
    int *base;
    int s1;

    base = (int *)((int)a0 + 0x1FFC);
    s1 = base[2];
    SFBUF_RingGetSj(a0, base[4], &local);

    if (!local) return;

    SFBUF_GetFlowCnt(local, &buf1, &buf2);

    *(long long *)((char *)a0 + 0x9B8) = SFBUF_UpdateFlowCnt(*(long long *)((char *)a0 + 0x9B8), buf1);
    *(long long *)((char *)a0 + 0x9C0) = SFBUF_UpdateFlowCnt(*(long long *)((char *)a0 + 0x9C0), buf2);

    SFBUF_GetFlowCnt(*(int *)((int)s1 + 4), &buf1, &buf2);

    *(long long *)((char *)a0 + 0x9D0) = SFBUF_UpdateFlowCnt(*(long long *)((char *)a0 + 0x9D0), buf1);
    *(long long *)((char *)a0 + 0x9D8) = SFBUF_UpdateFlowCnt(*(long long *)((char *)a0 + 0x9D8), buf2);
}

__attribute__((section(".text.MPS_DecHd")))
void MPS_DecHd(int *a0, int a1, int *a2, int *a3, int *a4) {
    void (*fn)(int *, int);
    *a3 = 0;
    *a4 = 0;
    if (MPSLIB_CheckHn(a0)) {
        MPSLIB_SetErr(0, 0xFF020301, (int)a2, a3, a4);
        return;
    }
    fn = (void (*)(int *, int))(*(int *)((char *)a0 + 0xD4));
    fn(a0, a1);
}

__attribute__((section(".text.sfmps_GetStmNum")))
void sfmps_GetStmNum(char *a0, int *out0, int *out4)
{
    int lbuf[8];
    int *s3;
    char *s4;
    int s0;
    int s1;
    int s2;

    s0 = 0;
    s1 = 0;
    s2 = 0;
    s3 = *(int **)((char *)a0 + 0x1F7C);
    s4 = (char *)s3[0];
    do {
        MPS_GetSysHd(s4, (char *)lbuf, s0);
        s0++;
        if (lbuf[2] >= s1) s1 = lbuf[2];
        if (lbuf[3] >= s2) s2 = lbuf[3];
    } while (s0 < 3);
    s3[1] = s2;
    s3[2] = s1;
    *out0 = s1;
    *out4 = s3[1];
}

__attribute__((section(".text.sfadxt_CopyData")))
void sfadxt_CopyData(void *a0, int a1, int a2, int *a3)
{
    int local[2];
    int *s1;
    int s3;
    int s0;

    s1 = *(int **)((char *)a0 + 0x2004);
    s3 = *(int *)((char *)s1 + 4);
    sfadxt_GetFreeChunk((void *)s3, *(int *)((char *)s1 + 8), local);
    s0 = local[1];
    if (a2 < s0) s0 = a2;
    if (0x19000 < s0) s0 = 0x19000;
    MEM_Copy(local[0], a1, s0);
    sfadxt_PutDataChunk((void *)s3, s0, local);
    *(int *)((char *)s1 + 0x48) += s0;
    *a3 = s0;
}
