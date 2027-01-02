/* cygnus-2.96 matched TU. */
#include "godhand/sftrnHn.h"
#include "godhand/MpvHandle.h"
#include "godhand/criSj.h"
#include "godhand/eeKernel.h"
#include "godhand/sftim.h"
#include "godhand/newlibStdio.h"
#include "godhand/criAix.h"
#include "godhand/mwsfd.h"
#include "godhand/adxmThread.h"
#include "godhand/globals.h"
#include "godhand/sfmpvDec.h"

extern int sfset_IsCondValid();
extern int isEffectiveVer();
extern void sfxalp_ReleaseHn(int a0);
extern int D_003EE338;
extern void Forward33B658_3389F8(void);
extern void Forward33B670_338A10(void);
extern void Forward33BC48_33BD18(void);
extern void Forward33BC48_33BD30(void);
extern void Forward33BC48_33BD60(void);
extern void Forward33BC48_33BD90(void);
extern void Forward33BC48_33BDC0(void);
extern void SFBUF_GetFlowCnt(int, int *, int *);
extern long SFBUF_UpdateFlowCnt(long, int);
extern void MWSFD_Free(MwsfdHn *mw, void *buf);
extern int SuspendThread(int threadId);
extern int Obj34D8_SetGlobalEE0B8_IfField48();
extern void (*D_003E9D28)(int);
extern void func_0036C688(void *a0);
extern void func_0036C440(void *a0, int a1);
extern void *getElemInfPtr(int a0, int a1);
extern int isEnableVidFtr(int a0, void *a1);
extern int D_003D84B4;
extern char D_004541C0[];
extern void Forward33B658_325C60(void);
extern void PL2ENC_Destroy(void *);
extern void PL2ENC_Finish(void *);
extern void Forward33B670_325C78(void);
extern void SFTIM_GetTime(SftimHn *hn, int *time, int *unit);
extern void sfsee_UpdateEByteRate(SftimHn *hn);
extern int Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(int *a0);
extern void M2VERR_SetCode(int a0, unsigned int a1);

__attribute__((section(".text.sfsee_GetInSjReadTot")))
int sfsee_GetInSjReadTot(char *a0) {
    char *a1;
    int a2;
    int v1;
    int v0;

    a1 = a0 + 0x1F30;
    a2 = -1;
    v1 = *(int *)(a1 + 0x14);
    v0 = ((v1 * 8 - v1) * 4 + v1) * 4;
    a0 = a0 + v0;
    v1 = *(int *)(a0 + 0x1360);
    v0 = (v1 * 16 + v1) * 4;
    a1 = a1 + v0;
    v0 = *(int *)(a1 + 0x20);
    if (v0 < 0) {
        return a2;
    }
    return v0;
}

__attribute__((section(".text.sfset_SetUsrCond")))
void sfset_SetUsrCond(SftimHn *hn, int id, int val) {
    if (sfset_IsCondValid()) {
        hn->condSet[id] = val;
    }
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DCB0;

typedef struct {
    int field0;
    int field4;
    short field8;
    short fieldA;
    int fieldC;
} CVerData_t_0035DCB0;

__attribute__((section(".text.SFH_AnlyPketSizLen")))
int SFH_AnlyPketSizLen(CGObj_t_0035DCB0 *a0, int *a1)
{
    CVerData_t_0035DCB0 *s0;
    int v0;

    *a1 = 0;
    s0 = (CVerData_t_0035DCB0 *)((char *)a0->pVer + 0x80);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->field8;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DD00;

typedef struct {
    int field0;
    int field4;
    int field8;
    int fieldC;
} CVerData_t_0035DD00;

__attribute__((section(".text.SFH_AnlyPackSiz")))
int SFH_AnlyPackSiz(CGObj_t_0035DD00 *a0, int *a1)
{
    CVerData_t_0035DD00 *s0;
    int v0;

    *a1 = 0;
    s0 = (CVerData_t_0035DD00 *)((char *)a0->pVer + 0x80);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->fieldC;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035E080;

typedef struct {
    unsigned char byte0;
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
    int field4;
    int field8;
    int fieldC;
    int field10;
} CVerData_t_0035E080;

__attribute__((section(".text.SFH_AnlyMaxFrmNum")))
int SFH_AnlyMaxFrmNum(CGObj_t_0035E080 *a0, int *a1)
{
    CVerData_t_0035E080 *s0;
    int v0;

    *a1 = 0;
    s0 = (CVerData_t_0035E080 *)((char *)a0->pVer + 0xB0);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->field10;
    return 1;
}

__attribute__((section(".text.SFX_Destroy")))
void SFX_Destroy(int a0)
{
    int s0;
    int arg;
    if (!a0) return;
    arg = *(int *)(a0 + 0x24);
    s0 = *(int *)(a0 + 0x30);
    *(int *)a0 = 0;
    sfd_ReleaseHn(arg);
    sfxalp_ReleaseHn(s0);
    D_003EE338 = D_003EE338 - 1;
}

__attribute__((section(".text.func_0033A190")))
SjUni *func_0033A190(int mode, SjUniChunk *buf, int size) {
    SjUni *r;

    Forward33B658_3389F8();
    r = sjuni_Create(mode, buf, size);
    Forward33B670_338A10();
    return r;
}

__attribute__((section(".text.ADXM_ExecSvrAll")))
int ADXM_ExecSvrAll(void) {
    Forward33BC48_33BD18();
    Forward33BC48_33BD30();
    Forward33BC48_33BD48();
    Forward33BC48_33BD60();
    Forward33BC48_33BD78();
    Forward33BC48_33BD90();
    Forward33BC48_33BDA8();
    Forward33BC48_33BDC0();
    return 0;
}

__attribute__((section(".text.mwPlyCalcWorkCompo")))
int mwPlyCalcWorkCompo(MwsfdCrePrm *prm) {
    int size;
    int use;

    size = func_00346C10(prm->w, prm->h);
    use = MWSFTAG_IsUseAinfSj(prm);
    if (use == 1) {
        size = 0x20000 + size;
    }
    return size;
}

__attribute__((section(".text.sfmpv_UpdateFlowCnt")))
void sfmpv_UpdateFlowCnt(SftimHn *hn) {
    SjObj *sj;
    int cntA;
    int cntB;

    SFBUF_RingGetSj(hn, hn->mpv.ch, &sj);
    if (sj != 0) {
        /* (int): SFBUF_GetFlowCnt takes the joint as an int (00324040.c) */
        SFBUF_GetFlowCnt((int)sj, &cntA, &cntB);
        hn->flowCnt = SFBUF_UpdateFlowCnt(hn->flowCnt, cntA);
    }
}

__attribute__((section(".text.mwsfcre_AllFree")))
void mwsfcre_AllFree(MwsfdHn *mw) {
    int i;
    void **p;

    i = MWSFD_BUF_NUM - 1;
    p = &mw->buf[MWSFD_BUF_NUM - 1];
    do {
        void *buf;
        buf = *p;
        if (buf != 0) {
            MWSFD_Free(mw, buf);
            *p = 0;
        }
        i--;
        p--;
    } while (i >= 0);
}

__attribute__((section(".text.sfmpv_CalcVideoTotTime")))
int sfmpv_CalcVideoTotTime(SftimHn *hn) {
    /* held: with hn->tim.rec[0].time in the return, 22 for 23 instructions */
    SftimRec *first = &hn->tim.rec[0];
    SftimTc tc;
    int time;
    int unit;

    if (hn->tim.rec[1].valid == 0) {
        return 0;
    }
    sfmpv_NextTc(&hn->tim.rec[1].tc, &tc);
    tc.frameAdd = 0;
    SFTIM_Tc2Time(&tc, &time, &unit);
    return time - first->time;
}

__attribute__((section(".text.sftim_GetTimeVsync")))
int sftim_GetTimeVsync(SftimHn *hn, int *time, int *unit) {
    SftimWork *tim;
    int r;

    r = SFTIM_ChkRegularTime(hn, time, unit);
    tim = &hn->tim;
    if (r == 0) {
        return 0;
    }
    *time = tim->vsync;
    *unit = D_003EE278;
    return 0;
}

__attribute__((section(".text.MPV_GetBitRate")))
int MPV_GetBitRate(MpvHandle *hn, unsigned int *rate)
{
    int r;
    r = Obj0000_Set_D_00766D44_Check_Field_188_NE_2(hn);
    if (r != 0) {
        return MPVERR_SetCode(0, 0xFF03020Du);
    }
    *rate = hn->bitRate;
    return 0;
}

__attribute__((section(".text.sftst_ModifyHist")))
void sftst_ModifyHist(SftrnHn *hn, int adj)
{
    int i;

    for (i = 0; i < hn->cnt10; i++)
        hn->hist[i] -= adj;
    hn->unk190[6] = sftst_CalcMovAve(hn);
}

__attribute__((section(".text.adxm_SuspendThread")))
int adxm_SuspendThread(int a0) {
    struct ThreadParam info;
    int s0;
    int s1;
    int v1;
    s0 = a0;
    s1 = 0;
    if (s0 != 0) {
        ReferThreadStatus(s0, &info);
        v1 = info.status;
        if (v1 != 8) {
            if (v1 != 12) {
                s1 = SuspendThread(s0);
            }
        }
    }
    return s1;
}

__attribute__((section(".text.SFD_SetSeekPos")))
void SFD_SetSeekPos(SftimHn *hn, int pos) {
    SfdSeekObj *obj;

    if (Obj34D8_SetGlobalEE0B8_IfField48(hn, pos) != 0) {
        SFLIB_SetErr(0, (int)0xFF00015C);
        return;
    }
    obj = hn->see.seekObj;
    if (obj != 0) {
        obj->seekPos = pos;
    }
}

__attribute__((section(".text.ADXB_SetAhxDecSmpl")))
void ADXB_SetAhxDecSmpl(int a0, int a1) {
    int s0;
    int s1;
    int v0;

    s0 = a1;
    s1 = a0;
    v0 = *(int *)(s1 + 0xB4);
    if (v0 != 0) {
        D_003E9D28(v0);
    }
    *(int *)(s1 + 0xB8) = s0;
    *(int *)(s1 + 0xBC) = s0 / 0x60;
}

__attribute__((section(".text.SFH_AnlyByteRate")))
int SFH_AnlyByteRate(void *a0, int *a1)
{
    char *s0 = (char *)a0;
    int *s2 = a1;
    char *s1;
    int v0;
    int v1;
    *s2 = 0;
    s1 = *(char **)(s0 + 4) + 0xB0;
    v0 = isEffectiveVer();
    if (v0 == 0) return v0;
    v0 = *(int *)(s0 + 0xC);
    v1 = v0 < 0x6E;
    if (v1) return 0;
    *s2 = *(int *)(s1 + 4);
    return 1;
}

__attribute__((section(".text.MPV_Destroy")))
int MPV_Destroy(MpvHandle *hn)
{
    int r;
    r = Obj0000_Set_D_00766D44_Check_Field_188_NE_2(hn);
    if (r != 0) {
        return MPVERR_SetCode(0, 0xFF030201);
    }
    func_0036C688(hn);
    func_0036C440(hn, 0x40C);
    hn->stat = MPV_HN_FREE;
    return 0;
}

__attribute__((section(".text.sfply_IsEtime")))
int sfply_IsEtime(SftimHn *hn)
{
    int now;
    int nowUnit;
    int *cond;
    int time;
    int unit;
    int cmp;
    int t;

    cond = hn->cond;
    time = cond[0x14];
    unit = cond[0x15];
    if (time == -4)
        return 0;
    SFTIM_GetTime(hn, &now, &nowUnit);
    cmp = 0;
    t = now;
    if (t < 0)
        return 0;
    cmp = UTY_CmpTime(t, nowUnit, time, unit);
    return (unsigned)cmp < 1u;
}

__attribute__((section(".text.SFH_AnlyFtrExpand")))
int SFH_AnlyFtrExpand(int a0, int a1, int *a2) {
    void *s1;
    int s0;
    s0 = a1 & 0xFF;
    *a2 = 0;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x24);
    return 1;
}

__attribute__((section(".text.dtx_def_sndcbf")))
void dtx_def_sndcbf(int a0, char *a1, int a2) {
    int i;
    for (i = 0; i < a2; i++) {
        a1[i] = (char)-0x56;
    }
    func_003A6C58(a1, D_004541C0, D_003D84B4);
    D_003D84B4 = D_003D84B4 + 1;
}

__attribute__((section(".text.PL2LINK_DetachDolbyProLogicII")))
void PL2LINK_DetachDolbyProLogicII(void *a0) {
    void *v0;
    void *s1;
    void *s0;
    v0 = *(void **)((char *)a0 + 0x4);
    s1 = *(void **)((char *)v0 + 0x4);
    s0 = *(void **)((char *)s1 + 0xE8);
    if (s0 == 0) {
        return;
    }
    ADXT_Stop(a0);
    Forward33B658_325C60();
    PL2ENC_Destroy(s0);
    *(void **)((char *)s1 + 0xE8) = 0;
    PL2ENC_Finish(0);
    Forward33B670_325C78();
}

__attribute__((section(".text.SFBUF_RingGetDlm")))
void SFBUF_RingGetDlm(SftimHn *hn, int ch, Sint8 **a2, Sint8 **a3) {
    char guard[16];
    Sint8 **conti;

    conti = hn->track[ch].buf.conti;
    Thunk_func_0033B658(guard);
    *a2 = conti[0];
    *a3 = conti[1];
    Thunk_func_0033B670(guard);
}

__attribute__((section(".text.SFD_SetFileSize")))
int SFD_SetFileSize(SftimHn *hn, int size) {
    int ret;
    SfdSeekObj *obj;

    if (Obj34D8_SetGlobalEE0B8_IfField48(hn)) {
        return SFLIB_SetErr(0, 0xFF000159U);
    }
    ret = 0;
    obj = hn->see.seekObj;
    if (!obj) {
        return ret;
    }
    obj->fileSize = size;
    sfsee_UpdateEByteRate(hn);
    return ret;
}

__attribute__((section(".text.SFD_SetByteRate")))
int SFD_SetByteRate(SftimHn *hn, int rate) {
    int ret;
    SfdSeekObj *obj;

    if (Obj34D8_SetGlobalEE0B8_IfField48(hn)) {
        return SFLIB_SetErr(0, 0xFF00015BU);
    }
    ret = 0;
    obj = hn->see.seekObj;
    if (!obj) {
        return ret;
    }
    obj->byteRate = rate;
    sfsee_UpdateEByteRate(hn);
    return ret;
}

__attribute__((section(".text.SFH_AnlyFtrColType")))
int SFH_AnlyFtrColType(int a0, int a1, int *a2) {
    int s0;
    int s1;

    *a2 = -1;
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x21);
    return 1;
}

__attribute__((section(".text.SFH_AnlyFtrPicType")))
int SFH_AnlyFtrPicType(int a0, int a1, int *a2) {
    int s0;
    int s1;

    *a2 = -1;
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x22);
    return 1;
}

__attribute__((section(".text.SFH_AnlyFtrFixFlg")))
int SFH_AnlyFtrFixFlg(int a0, int a1, int *a2) {
    int s0;
    int s1;

    *a2 = 0;
    s0 = a1 & 0xFF;
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x23) & 1;
    return 1;
}

__attribute__((section(".text.aixp_destroy_track")))
void aixp_destroy_track(AixpHn *hn)
{
    int i;

    for (i = 0; i < hn->ntrk; i++) {
        AdxPly *adxt = hn->adxt[i];

        if (adxt != 0) {
            hn->adxt[i] = 0;
            ADXT_Destroy(adxt);
        }
    }
}

__attribute__((section(".text.SFD_GetFps")))
int SFD_GetFps(SftimHn *hn, int *fps) {
    int rate;

    *fps = -1;
    if (Obj34D8_SetGlobalEE0B8_IfField48(hn, fps)) {
        return SFLIB_SetErr(0, 0xFF00011Bu);
    }
    rate = hn->mv.rate;
    if (rate != 0) {
        *fps = D_00459920[rate];
    }
    return 0;
}

__attribute__((section(".text.MPV_GetLinkFlg")))
int MPV_GetLinkFlg(MpvHandle *hn, int *a1, int *a2) {
    if (Obj0000_Set_D_00766D44_Check_Field_188_NE_2(hn)) {
        return MPVERR_SetCode(0, 0xFF03020Eu);
    }
    *a1 = hn->d;
    *a2 = hn->e;
    return 0;
}

__attribute__((section(".text.m2v_GetLinkFlg")))
void m2v_GetLinkFlg(int *a0, int *a1, int *a2) {
    char *s0 = (char *)a0 + 0x160;
    if (Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(a0)) {
        M2VERR_SetCode(0, 0xFF03020Eu);
        return;
    }
    *a1 = *(int *)(s0 + 0xD0);
    *a2 = *(int *)(s0 + 0xD4);
}

/* How long the audio of the stream that has just ended played: its samples, added to those of the
 * streams before it (unk1F0), as time less f164. The next total and its rate come from the sample
 * total queue; when the audio stage isn't the ADXT one there are no samples, and the rate is 44100.
 * Returns the time, 0 when that is negative, or -1 when the queue is empty. */
__attribute__((section(".text.sfmpv_CalcAudioTotTime")))
int sfmpv_CalcAudioTotTime(SftimHn *hn)
{
    SftimWork *tim = &hn->tim;
    int smpl;
    int hz;
    int unit;
    int time;

    /* 3: the audio decoding stage */
    if (hn->prm.trif[3] != D_004593D8) {
        smpl = 0;
        hz = 44100;
    } else if (SFCON_ReadTotSmplQue(hn, &smpl, &hz) == 0) {
        return -1;
    }
    /* unit is read before the total is stored (0x351A70, 0x351A7C) */
    unit = hn->tim.rec[0].unit;
    tim->unk1F0 += smpl;
    time = UTY_MulDiv(tim->unk1F0, unit, hz) - tim->f164;
    return time < 0 ? 0 : time;
}
