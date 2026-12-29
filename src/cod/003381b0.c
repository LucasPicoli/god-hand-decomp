/* cygnus-2.96 matched TU. */
#include "godhand/criDtr.h"
#include "godhand/Sfd.h"

extern int D_003E0710;
extern int D_003E0708;
extern void func_00337398(int);
extern int DTX_CallUrpc(int, int *, int, int, int);
extern int D_00457308;
extern int D_00457340;
extern int GetArrayElemA0C_35A1C8(int, int);
extern int Obj35C0_GetIndexed_1F30_C338(int, int);

__attribute__((section(".text.PS2RNA_Destroy")))
void PS2RNA_Destroy(int a0) {
    int i;
    int local;
    if (D_003E0710 == 1) {
        if (D_003E0708 <= 0) {
            *(char *)(a0) = 0;
            return;
        }
    }
    for (i = 0; i < *(int *)(a0 + 4); i++) {
        /* (DtrObj **): what DTR_Create returned, stored at 0x10 by func_00337DE0. */
        DtrObj *x = ((DtrObj **)(a0 + 0x10))[i];
        if (x) DTR_Destroy(x);
    }
    local = *(int *)(a0 + 0x20);
    DTX_CallUrpc(9, &local, 1, 0, 0);
    for (i = 0; i < *(int *)(a0 + 4); i++) {
        int x = ((int *)(a0 + 8))[i];
        if (x) func_00337398(x);
    }
    *(char *)(a0) = 0;
}

__attribute__((section(".text.sfsee_ExecFinAnaly")))
void sfsee_ExecFinAnaly(int a) {
    int *obj;
    int *q = (int *)(a + 0x36B4);
    int *r = (int *)(a + 0xDC4);
    int updated;
    obj = *(int **)(a + 0x36B0);
    /* (void *): a is the handle's address */
    if (SFCON_IsEndcodeSkip((void *)a) != 0) {
        return;
    }
    updated = 0;
    if (*(int *)((char *)obj + 0xDAC) <= 0) {
        int idx = 0;
        if (q[1] != -3) {
            idx = *(int *)((char *)obj + 0xDD4);
        }
        if (idx >= 0) {
            int rr = sfsee_GetInSjReadTot(a);
            if (rr != -1) {
                *(int *)((char *)obj + 0xDAC) = idx + rr;
                updated = 1;
            }
        }
    }
    if (*(int *)((char *)obj + 0xDB0) <= 0) {
        int t = r[9];
        if (t > 0) {
            *(int *)((char *)obj + 0xDB0) = t;
            updated = 1;
            *(int *)((char *)obj + 0xDB4) = r[10];
        }
    }
    if (updated == 0) {
        return;
    }
    sfsee_UpdateEByteRate(a);
}

int MWSFSVM_Error(void *);
int MWSFD_GetUsePicUsr(void);

__attribute__((section(".text.mwsfcre_AttachPicUsrBuf")))
int mwsfcre_AttachPicUsrBuf(int a0) {
    int a1 = *(int *)(a0 + 0x178);
    int s1, s2, s3, r;
    if (a1 == 0)
        return MWSFSVM_Error(&D_00457308);
    s2 = *(int *)(a0 + 0x18) + 4;
    s3 = *(int *)(a1 + 0x8);
    s1 = *(int *)(a1 + 0x0);
    if (*(int *)(a1 + 0x4) < s2 * s3)
        return MWSFSVM_Error(&D_00457340);
    r = MWSFD_GetUsePicUsr();
    if (r == 1)
        /* (struct SftimHn *), (unsigned char *): the handle and the buffer are held as ints here */
        return SFD_SetPicUsrBuf((struct SftimHn *)*(int *)(a0 + 0x3C), (unsigned char *)s1, s2,
                                s3);
    return r;
}

__attribute__((section(".text.sfxzmv_MakeCnvZTbl")))
void sfxzmv_MakeCnvZTbl(int a0, int a1, int a2, int a3) {
    int s3 = a3 + 0x400;
    func_003A52F0(a3, 0, 0x400);
    func_00360280(a0, a1, a2, s3);
    if (*(int*)(a0 + 0x44) == 0) {
        if (*(int*)(a0 + 4) == 0x10) {
            sfxzmv_MakeZ16TblFromOrgZ32(a0, s3, a3);
        } else {
            sfxzmv_MakeZ32TblFromOrgZ32(a0, s3, a3);
        }
    } else {
        (*(void(**)(int, int, float, float))(a0 + 0x44))(s3, a3, *(float*)(a0 + 0x3C), *(float*)(a0 + 0x40));
    }
}

__attribute__((section(".text.sfmps_AdjustAvPlay")))
void sfmps_AdjustAvPlay(int a0) {
    int s1 = *(int*)(a0 + 0x1F7C);
    if (GetArrayElemA0C_35A1C8(a0, 6) && GetArrayElemA0C_35A1C8(a0, 0x50)
        && !SFBUF_GetWTot(a0, 2) && *(int*)(s1 + 8) == 0
        && Obj35C0_GetIndexed_1F30_C338(a0, 6)) {
        SFSET_SetCond(a0, 6, 0);
    }
    if (GetArrayElemA0C_35A1C8(a0, 5) && GetArrayElemA0C_35A1C8(a0, 0x4F)
        && !SFBUF_GetWTot(a0, 1) && *(int*)(s1 + 4) == 0
        && Obj35C0_GetIndexed_1F30_C338(a0, 7)) {
        SFSET_SetCond(a0, 5, 0);
    }
}

__attribute__((section(".text.sfmpv_IsSkip")))
int sfmpv_IsSkip(int a0, int a1) {
    int p = *(int*)(a0 + 0x1FC0);
    int q = p + 0x8C;
    int p2, r;
    if (GetArrayElemA0C_35A1C8(a0, 0x2F) == 1) return 1;
    if (GetArrayElemA0C_35A1C8(a0, 0x27) == 1) return 0;
    if (*(signed char*)(q + 0x58) != 0) return *(int*)(p + 0x16C);
    p2 = *(int*)(q + 0x18);
    if (sfmpv_IsSeekSkip(a0) != 0) r = 1;
    else if (sfmpv_IsPtypeSkip(a0, p2) != 0) r = 1;
    /* (struct SftimHn *), (SjChunk *): the handle and the chunk are ints here */
    else if (sfmpv_IsEmptyBpic((struct SftimHn *)a0, p2, (SjChunk *)a1) != 0) r = 1;
    else if (sfmpv_IsDefect(a0, p2) != 0) r = 1;
    else r = (sfmpv_IsLate(a0, p2) != 0);
    sfmpv_UpdateDefect(a0, q, r);
    return r;
}
