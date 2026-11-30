/* cygnus-2.96 matched TU. */
#include "godhand/sfdSys.h"
#include "godhand/sfbufCnt.h"

typedef struct SfdCreatePrm {
    int words[0x11];                        /* 0x44 bytes */
} SfdCreatePrm;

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

typedef struct SfdVptsInfo {
    void *ptr;
    int cnt;
} SfdVptsInfo;

typedef struct SfdUsrCb {
    int fn;
    int a1;
    int a2;
} SfdUsrCb;

typedef struct SfdSeekObj {
    char unk000[0xDC4];
    int fileSize;                           /* 0xDC4 */
    int totTime0;                           /* 0xDC8 */
    int totTime1;                           /* 0xDCC */
    int byteRate;                           /* 0xDD0 */
    int seekPos;                            /* 0xDD4 */
} SfdSeekObj;

typedef struct SfdHnReset {
    SfdCreatePrm prm;                       /* 0x0000 */
    char unk0044[0x0078 - 0x0044];
    char fhd[0x09F8 - 0x0078];              /* 0x0078 */
    void *errCb;                            /* 0x09F8 */
    void *errCbObj;                         /* 0x09FC */
    char unk0A00[0x0A0C - 0x0A00];
    char fA0C[0x0A2C - 0x0A0C];             /* 0x0A0C */
    int isMemSupply;                        /* 0x0A2C */
    char unk0A30[0x0B9C - 0x0A30];
    char fB9C[0x0D40 - 0x0B9C];             /* 0x0B9C */
    void *usrTimeFn;                        /* 0x0D40 */
    int unk0D44;
    void *usrIsSkipFn;                      /* 0x0D48 */
    char unk0D4C[0x0FDC - 0x0D4C];
    int speed;                              /* 0x0FDC */
    char unk0FE0[0x1004 - 0x0FE0];
    void *extClockFn;                       /* 0x1004 */
    char unk1008[0x1014 - 0x1008];
    int extArg1;                            /* 0x1014 */
    int extArg2;                            /* 0x1018 */
    char unk101C[0x12E0 - 0x101C];
    SfdUsrCb usrCb;                         /* 0x12E0 */
    char unk12EC[0x13BC - 0x12EC];
    SfdVptsInfo vptsInfo;                   /* 0x13BC */
    char unk13C4[0x36B0 - 0x13C4];
    SfdSeekObj *seekObj;                    /* 0x36B0 */
} SfdHnReset;

extern void (*D_003EE2F8)(SfdUsrCb *cb);

extern int SFD_GetWritePtr(SfdHnReset *hn, SfdWritePtr *wp);
extern int SFD_AddWritePtr(SfdHnReset *hn, int wlen, int cur);
extern int sfply_TrDestroy(SfdHnReset *hn);

extern int SFD_TermSupply(SfdHnReset *hn);
extern void SFHDS_FinishFhd(void *fhd);
extern void SFBUF_DestroySj(void *hn);
extern int SFMPV_SaveCond(SfdHnReset *hn, int *buf, int nbytes);
extern void SFMPV_RestoreCond(SfdHnReset *hn, int *buf, int nbytes);
extern SfdHnReset *func_00358368(SfdCreatePrm *prm, int flag);
extern int func_0034DE20(SfdHnReset *hn, void *cb, void *obj);
extern int SFD_SetUsrTimeFn(SfdHnReset *hn, void *fn);
extern int SFD_SetExtClockFn(SfdHnReset *hn, void *fn, int a2, int a3);
extern int SFD_SetUsrIsSkipFn(SfdHnReset *hn, void *fn);
extern int SFD_SetSpeed(SfdHnReset *hn, int speed);
extern int SFD_EntrySeek(SfdHnReset *hn, SfdSeekObj *seek);
extern int SFD_SetByteRate(SfdHnReset *hn, int v);
extern int SFD_SetFileSize(SfdHnReset *hn, int v);
extern int SFD_SetTotTime(SfdHnReset *hn, int v0, int v1);
extern void SFD_SetSeekPos(SfdHnReset *hn, int v);
extern int SFD_SetVideoPts(SfdHnReset *hn, void *vpts, int n);

/* Tears down and recreates a Sofdec playback handle while preserving its
 * callbacks, speed, seek state, memory-supply progress, and decoder condition. */
__attribute__((section(".text.sfply_ResetHn")))
int sfply_ResetHn(SfdHnReset *hn)
{
    SfdCreatePrm prm;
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

    isMem = hn->isMemSupply;
    if (isMem != 0) {
        SFD_GetWritePtr(hn, &wp);
        wlen = wp.f14;
    }

    SFHDS_FinishFhd(hn->fhd);
    SFBUF_DestroySj(hn);

    errCb = hn->errCb;
    errCbObj = hn->errCbObj;
    usrCb = hn->usrCb;
    seek = hn->seekObj;
    usrTimeFn = hn->usrTimeFn;
    extClockFn = hn->extClockFn;
    extArg1 = hn->extArg1;
    extArg2 = hn->extArg2;
    usrIsSkipFn = hn->usrIsSkipFn;
    speed = hn->speed;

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
        /* vi is bound before both reads; reading hn->vptsInfo directly makes 61 instructions differ. */
        SfdVptsInfo *vi = &hn->vptsInfo;
        vptsLen = vi->cnt * 16;
        vpts = vi->ptr;
    }
    condSize = SFMPV_SaveCond(hn, condBuf, sizeof(condBuf));

    ret = sfply_TrDestroy(hn);
    if (ret != 0) {
        return ret;
    }

    MEM_Copy(tmpBuf, hn->fB9C, SFDSYS_DEF_LEN);
    hn = func_00358368(&prm, 0);
    if (hn == 0) {
        return func_0034DD70(0, 0xFF000202);
    }

    MEM_Copy(hn->fA0C, tmpBuf, SFDSYS_DEF_LEN);
    MEM_Copy(hn->fB9C, tmpBuf, SFDSYS_DEF_LEN);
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
        func_0034DE20(hn, errCb, errCbObj);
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
