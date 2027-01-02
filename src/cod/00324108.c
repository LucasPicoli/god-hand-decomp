/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/MpvHandle.h"
#include "godhand/sftim.h"
#include "godhand/ADXStm.h"
#include "godhand/adxfObj.h"

extern int D_00455920;
extern int D_00455950;
extern void SFCON_UpdateConcatTime(void *, int);
extern int func_0036C448;
extern int D_00766CE8;
extern void SFBUF_GetUoch(int a0, int a1, int a2, void *a3);
extern int sfmps_CopySj(int a0, int a1, int a2);

__attribute__((section(".text.mpvhdec_RecoverSj")))
int mpvhdec_RecoverSj(MpvHandle *hn, int mask, SjObj *sj) {
    MpvErr *err = &hn->err;
    int n = hn->cond[1];
    int s1;
    if (hn->unk384 != 0) {
        hn->unk384 = 0;
        hn->unk388 += 1;
        err->unk0C += 1;
        if (n == 0) {
            return -2;
        }
        err->unk10 += 1;
    }
    s1 = (n == 0) ? -2 : -3;
    for (;;) {
        int r = MPV_GoNextDelimSj(sj);
        if (r == 0) break;
        if ((r & mask) != 0) { s1 = 0; break; }
        if (func_0036BDA0(sj, 1, 4) != 4) break;
    }
    return s1;
}

__attribute__((section(".text.sjmem_IsGetChunk")))
int sjmem_IsGetChunk(int a0, int a1, int a2, int *a3) {
    int s0;
    if (a0 == 0) {
        func_00338A48(&D_00455A30, &D_00455920);
        return 0;
    }
    if (*(int *)(a0 + 4) == 0) {
        func_00338A48(&D_00455A40, &D_00455950);
        return 0;
    }
    if (a1 == 0) {
        s0 = 0;
    } else if (a1 == 1) {
        int c = *(int *)(a0 + 0xC);
        s0 = (c < a2) ? c : a2;
    } else {
        int (*fp)() = *(int (**)())(a0 + 0x1C);
        s0 = 0;
        if (fp != 0) {
            fp(*(int *)(a0 + 0x20), -3);
        }
    }
    *a3 = s0;
    return (s0 == a2) ? 1 : 0;
}

__attribute__((section(".text.sfmpv_ConcatSub")))
int sfmpv_ConcatSub(void *a0) {
    void *s0 = a0;
    SftimWork *s1 = &((SftimHn *)s0)->tim;  /* cast: the handle is a void * here */
    int *s2 = *(int **)((char *)s0 + 0x1FC0);
    int a1;
    if (GetArrayElemA0C_35A1C8(s0, 6) == 0) {
        a1 = sfmpv_CalcVideoTotTime(s0);
    } else {
        a1 = sfmpv_CalcAudioTotTime(s0);
        if (a1 < 0) return -1;
    }
    if (a1 > 0) {
        SFCON_UpdateConcatTime(s0, a1);
        *(int *)((char *)s2 + 0x88) = *(int *)((char *)s2 + 0x88) + 1;
        if (SFMPVP_IsSceMpegUsed(s0) != 0) {
            s1->f160 = func_00356C58(s0) + 1;
        }
    }
    SFTIM_InitTtu(&s1->rec[0], 0x7FFFFFFF);
    SFTIM_InitTtu(&s1->rec[1], -1);
    *(int *)((char *)s2 + 0x78) = 0xC0;
    return 0;
}

void mpvlib_SetCondAll(int, int);

__attribute__((section(".text.MPV_SetCond")))
int MPV_SetCond(MpvHandle *hn, int a1, int a2) {
    int *base;
    if (a1 == 8 && a2 == 0)
        a2 = (int)&func_0036C448;
    if (hn == 0) {
        mpvlib_SetCondAll(a1, a2);
        base = &D_00766CE8;
    } else {
        if (Obj0000_Set_D_00766D44_Check_Field_188_NE_2(hn))
            return MPVERR_SetCode(0, 0xFF030202);
        base = hn->cond;
    }
    base[a1] = a2;
    Obj0000_Get_Field_3B4_Via_func_0036CD98(hn, a1, a2);
    return 0;
}

int func_00328140(ADXStm *);
void adxf_CloseSjStm(void *);

__attribute__((section(".text.adxf_ExecOne")))
void adxf_ExecOne(AdxfObj *s) {
    signed char b3;
    if (s->kind == 2) {
        int r, d;
        s->kind = func_00328098(s->stm);
        r = func_00328140(s->stm);
        d = r - s->unk14;
        s->unk20 = d;
        if ((unsigned)((unsigned char)s->kind - 3) < 2u) {
            s->unk14 += d;
            adxf_CloseSjStm(s);
        }
    }
    b3 = s->flag03;
    if (b3 == 1) {
        int t = func_00328098(s->stm);
        if (t == b3) {
            int r = func_00328140(s->stm);
            s->unk20 = r - s->unk14;
            adxf_CloseSjStm(s);
            s->kind = t;
            s->flag03 = 0;
        }
    }
}

__attribute__((section(".text.SFCON_ReadTotSmplQue")))
int SFCON_ReadTotSmplQue(SftimHn *hn, int *smpl, int *hz)
{
    int local[4];
    SftimWork *tim = &hn->tim;
    int s4;

    Thunk_func_0033B658(local);
    if (tim->smplWr - tim->smplRd <= 0) {
        *smpl = -1;
        s4 = 0;
    } else {
        *hz = tim->smplHz;
        *smpl = hn->tim.totSmpl[tim->smplRd % SFTIM_SMPL_NUM];
        tim->smplRd = tim->smplRd + 1;
        s4 = 1;
    }
    Thunk_func_0033B670(local);
    return s4;
}

__attribute__((section(".text.sfmps_CopyUsrSj")))
int sfmps_CopyUsrSj(int a0, int a1, int a2, int a3) {
    int local[4];
    int v1 = *(int *)(a0 + 0x1F90);
    int x0, r, s4;
    int (*cb1)(int, int);
    int (*cb2)(int, int);
    if (v1 == 8) return 1;
    SFBUF_GetUoch(a0, v1, a1, local);
    x0 = local[0];
    cb1 = (int (*)(int, int))local[1];
    cb2 = (int (*)(int, int))local[2];
    s4 = local[3];
    if (x0 == 0) return 1;
    r = sfmps_CopySj(x0, a2, a3);
    if (r == 1) {
        if (cb1) cb1(a0, a1);
        if (cb2) cb2(s4, a1);
    }
    return r;
}
