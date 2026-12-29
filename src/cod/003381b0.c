/* cygnus-2.96 matched TU. */
#include "godhand/criDtr.h"
#include "godhand/sftim.h"

extern int D_003E0710;
extern int D_003E0708;
extern void func_00337398(int);
extern int DTX_CallUrpc(int, int *, int, int, int);
extern int D_00457308;
extern int D_00457340;
extern int Obj35C0_GetIndexed_1F30_C338(SftimHn *hn, int stage);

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
void sfsee_ExecFinAnaly(SftimHn *hn) {
    SfdSeekObj *obj;
    SfseeSub *sub = &hn->see.sub;
    SftimRec *rec = &hn->tim.rec[2];
    int updated;

    obj = hn->see.seekObj;
    if (SFCON_IsEndcodeSkip(hn) != 0) {
        return;
    }
    updated = 0;
    if (obj->headPos <= 0) {
        int pos = 0;
        if (sub->unk04 != -3) {
            pos = obj->seekPos;
        }
        if (pos >= 0) {
            int tot = sfsee_GetInSjReadTot(hn);
            if (tot != -1) {
                obj->headPos = pos + tot;
                updated = 1;
            }
        }
    }
    if (obj->time <= 0) {
        int time = rec->time;
        if (time > 0) {
            obj->time = time;
            updated = 1;
            obj->unit = rec->unit;
        }
    }
    if (updated == 0) {
        return;
    }
    sfsee_UpdateEByteRate(hn);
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
void sfxzmv_MakeCnvZTbl(int a0, int a1, int a2, char *a3) {
    char *s3 = a3 + 0x400;
    func_003A52F0(a3, 0, 0x400);
    func_00360280(a0, a1, a2, s3);
    if (*(int*)(a0 + 0x44) == 0) {
        if (*(int*)(a0 + 4) == 0x10) {
            sfxzmv_MakeZ16TblFromOrgZ32(a0, s3, a3);
        } else {
            sfxzmv_MakeZ32TblFromOrgZ32(a0, s3, a3);
        }
    } else {
        (*(void(**)(char *, char *, float, float))(a0 + 0x44))(
            s3, a3, *(float*)(a0 + 0x3C), *(float*)(a0 + 0x40));
    }
}

__attribute__((section(".text.sfmps_AdjustAvPlay")))
void sfmps_AdjustAvPlay(SftimHn *hn) {
    SfdSjTbl *mps = hn->ch.sjTbl;

    if (GetArrayElemA0C_35A1C8(hn, 6) && GetArrayElemA0C_35A1C8(hn, 0x50)
        && !SFBUF_GetWTot(hn, 2) && mps->f08 == 0
        && Obj35C0_GetIndexed_1F30_C338(hn, 6)) {
        SFSET_SetCond(hn, 6, 0);
    }
    if (GetArrayElemA0C_35A1C8(hn, 5) && GetArrayElemA0C_35A1C8(hn, 0x4F)
        && !SFBUF_GetWTot(hn, 1) && mps->f04 == 0
        && Obj35C0_GetIndexed_1F30_C338(hn, 7)) {
        SFSET_SetCond(hn, 5, 0);
    }
}

__attribute__((section(".text.sfmpv_IsSkip")))
int sfmpv_IsSkip(SftimHn *hn, SjChunk *ck) {
    SfdWork *w = hn->mpv.work;
    MpvPicAtr *pic = &w->pic;
    int picType, r;

    if (GetArrayElemA0C_35A1C8(hn, 0x2F) == 1) return 1;
    if (GetArrayElemA0C_35A1C8(hn, 0x27) == 1) return 0;
    /* (signed char *): retail tests only the low byte (0x353400) */
    if (*(signed char *)&pic->picStruct != 0) return w->f16C;
    picType = pic->picType;
    if (sfmpv_IsSeekSkip(hn) != 0) r = 1;
    else if (sfmpv_IsPtypeSkip(hn, picType) != 0) r = 1;
    else if (sfmpv_IsEmptyBpic(hn, picType, ck) != 0) r = 1;
    else if (sfmpv_IsDefect(hn, picType) != 0) r = 1;
    else r = (sfmpv_IsLate(hn, picType) != 0);
    sfmpv_UpdateDefect(hn, pic, r);
    return r;
}
