/* cygnus-2.96 matched TU. */
#include "godhand/sfdSys.h"
#include "godhand/sftim.h"

typedef struct SfdWritePtr {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
} SfdWritePtr;

typedef struct SfdSeekObj {
    char unk000[0xDC4];
    int fileSize;                           /* 0xDC4 */
    int totTime0;                           /* 0xDC8 */
    int totTime1;                           /* 0xDCC */
    int byteRate;                           /* 0xDD0 */
    int seekPos;                            /* 0xDD4 */
} SfdSeekObj;

extern void (*D_003EE2F8)(SfdUsrCb *cb);

extern int SFD_GetWritePtr(SftimHn *hn, SfdWritePtr *wp);
extern int SFD_AddWritePtr(SftimHn *hn, int wlen, int cur);
extern int sfply_TrDestroy(SftimHn *hn);

extern int SFD_TermSupply(SftimHn *hn);
extern void SFHDS_FinishFhd(void *fhd);
extern void SFBUF_DestroySj(void *hn);
extern int SFMPV_SaveCond(SftimHn *hn, int *buf, int nbytes);
extern void SFMPV_RestoreCond(SftimHn *hn, int *buf, int nbytes);
extern SftimHn *func_00358368(SfdCrePrm *prm, int flag);
extern int SFD_SetErrFn(SftimHn *hn, void *cb, void *obj);
extern int SFD_SetUsrTimeFn(SftimHn *hn, void *fn);
extern int SFD_SetExtClockFn(SftimHn *hn, void *fn, int a2, int a3);
extern int SFD_SetUsrIsSkipFn(SftimHn *hn, void *fn);
extern int SFD_SetSpeed(SftimHn *hn, int speed);
extern int SFD_EntrySeek(SftimHn *hn, SfdSeekObj *seek);
extern int SFD_SetByteRate(SftimHn *hn, int v);
extern int SFD_SetFileSize(SftimHn *hn, int v);
extern int SFD_SetTotTime(SftimHn *hn, int v0, int v1);
extern void SFD_SetSeekPos(SftimHn *hn, int v);
extern int SFD_SetVideoPts(SftimHn *hn, void *vpts, int n);

/* Tears down and recreates a Sofdec playback handle while preserving its
 * callbacks, speed, seek state, memory-supply progress, and decoder condition. */
__attribute__((section(".text.sfply_ResetHn")))
int sfply_ResetHn(SftimHn *hn)
{
    SfdCrePrm prm;
    SfdWritePtr wp;
    char tmpBuf[SFDSYS_DEF_LEN];
    int condBuf[0x10];
    SfdUsrCb usrCb;
    int isMem;
    int wlen;
    void *errCb;
    void *errCbObj;
    void *usrTimeFn;
    void *extClockFn;
    int extArg1;
    int extArg2;
    void *usrIsSkipFn;
    int speed;
    SfdSeekObj *seek;
    int byteRate;
    int fileSize;
    int totTime0;
    int totTime1;
    int seekPos;
    void *vpts;
    int vptsLen;
    int condSize;
    int ret;

    wlen = 0;
    prm = hn->prm;

    isMem = hn->cond[8];
    if (isMem != 0) {
        SFD_GetWritePtr(hn, &wp);
        wlen = wp.f14;
    }

    SFHDS_FinishFhd(&hn->hdr);
    SFBUF_DestroySj(hn);

    errCb = hn->errSlot.fn;
    errCbObj = hn->errSlot.obj;
    usrCb = hn->usrCb;
    seek = hn->see.seekObj;
    usrTimeFn = hn->tim.usrTimeFn;
    extClockFn = hn->tim.extClockFn;
    extArg1 = hn->tim.extClockArg1;
    extArg2 = hn->tim.extClockArg2;
    usrIsSkipFn = hn->tim.usrIsSkipFn;
    speed = hn->tim.speed;

    if (seek != 0) {
        byteRate = seek->byteRate;
        fileSize = seek->fileSize;
        totTime0 = seek->totTime0;
        totTime1 = seek->totTime1;
        seekPos = seek->seekPos;
    } else {
        /* This zeroing order is retail's; the declaration order makes 4 instructions differ. */
        seekPos = 0;
        totTime1 = 0;
        totTime0 = 0;
        fileSize = 0;
        byteRate = 0;
    }

    {
        /* vi is bound before both reads; with hn->track[1].buf.ptsQue in place,
         * 61 instructions differ. */
        SfptsQue *vi = &hn->track[1].buf.ptsQue;
        vptsLen = vi->cap * 16;
        vpts = vi->buf;
    }
    condSize = SFMPV_SaveCond(hn, condBuf, sizeof(condBuf));

    ret = sfply_TrDestroy(hn);
    if (ret != 0) {
        return ret;
    }

    MEM_Copy(tmpBuf, hn->condSet, SFDSYS_DEF_LEN);
    hn = func_00358368(&prm, 0);
    if (hn == 0) {
        return SFLIB_SetErr(0, 0xFF000202);
    }

    MEM_Copy(hn->cond, tmpBuf, SFDSYS_DEF_LEN);
    MEM_Copy(hn->condSet, tmpBuf, SFDSYS_DEF_LEN);
    SFMPV_RestoreCond(hn, condBuf, condSize);

    if (isMem != 0) {
        ret = SFD_GetWritePtr(hn, &wp);
        if (ret != 0) {
            return ret;
        }
        ret = SFD_AddWritePtr(hn, wlen, wp.f14);
        if (ret != 0) {
            return ret;
        }
        SFD_TermSupply(hn);
    }

    if (errCb != 0) {
        SFD_SetErrFn(hn, errCb, errCbObj);
    }
    if (usrTimeFn != 0) {
        SFD_SetUsrTimeFn(hn, usrTimeFn);
    }
    if (extClockFn != 0) {
        SFD_SetExtClockFn(hn, extClockFn, extArg1, extArg2);
    }
    if (usrIsSkipFn != 0) {
        SFD_SetUsrIsSkipFn(hn, usrIsSkipFn);
    }
    if (speed != 1000) {
        SFD_SetSpeed(hn, speed);
    }
    if (usrCb.fn != 0) {
        hn->usrCb = usrCb;
        if (D_003EE2F8 != 0) {
            D_003EE2F8(&usrCb);
        }
    }
    if (seek != 0) {
        SFD_EntrySeek(hn, seek);
        SFD_SetByteRate(hn, byteRate);
        SFD_SetFileSize(hn, fileSize);
        SFD_SetTotTime(hn, totTime0, totTime1);
        SFD_SetSeekPos(hn, seekPos);
    }
    if (vpts != 0) {
        SFD_SetVideoPts(hn, vpts, vptsLen);
    }
    return 0;
}
