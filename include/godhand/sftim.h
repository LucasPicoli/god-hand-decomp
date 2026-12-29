/* include/godhand/sftim.h - Sofdec timing and picture-decode work areas.
 *
 * SftimHn is the Sofdec handle seen from the timing (0xD30) and picture
 * decode (0x1FC0) code. Offsets are exact; unnamed fields stay as unkNNN
 * padding. Field names are ours, taken from the functions that use them.
 */
#ifndef GODHAND_SFTIM_H
#define GODHAND_SFTIM_H

#include "godhand/criSj.h"
#include "godhand/Sfd.h"
#include "godhand/MpvPicAtr.h"
#include "godhand/sceMpeg.h"

struct MpvHandle;

typedef struct SfdErr {
    int nDec;                   /* 0x00 pictures decoded (SFPLY_AddDecPic) */
    int nSkip;                  /* 0x04 pictures skipped (SFPLY_AddSkipPic) */
    int f08;                    /* 0x08 */
    int f0C;                    /* 0x0C */
    char unk10[0x2C - 0x10];
    int err;                    /* 0x2C */
} SfdErr;
typedef char SfdErr_size_check[(sizeof(SfdErr) == 0x30) ? 1 : -1];

typedef struct SfdCnt {
    char unk00[0xC];
    int f0C;                    /* 0x0C */
    int f10;                    /* 0x10 */
} SfdCnt;

typedef struct SfdPrf {
    char unk00[0x20];
} SfdPrf;

/* A timecode: rate index, drop-frame flag, h:m:s:f and two half-field counts. */
typedef struct SftimTc {
    int rate;                   /* 0x00 index into D_004596C8 */
    int drop;                   /* 0x04 drop-frame */
    int hour;                   /* 0x08 */
    int min;                    /* 0x0C */
    int sec;                    /* 0x10 */
    int frame;                  /* 0x14 */
    int frameAdd;               /* 0x18 */
    short fieldA;               /* 0x1C */
    short fieldB;               /* 0x1E */
} SftimTc;

extern int D_004596C8[];        /* frames per second by rate index */

/* One timing record: valid flag, the timecode it was taken at, and that timecode as time/unit. */
typedef struct SftimRec {
    int valid;                  /* 0x00 */
    SftimTc tc;                 /* 0x04 */
    int time;                   /* 0x24 */
    int unit;                   /* 0x28 */
} SftimRec;

typedef struct SftimFld {
    short unk0;
    short fieldB;
} SftimFld;

struct SftimHn;

/* The timing work area of the Sofdec handle, at +0xD30. */
typedef struct SftimWork {
    char unk000[0x18];
    /* 0x18 the user's skip test, set by SFD_SetUsrIsSkipFn (hn+0xD48, 0x35AEB0); sfmpv_IsLate
     * returns its answer when it is set (0x353688) */
    int (*usrIsSkipFn)(struct SftimHn *hn, int picType, int time, int unit);
    SftimTc tc;                 /* 0x1C current timecode */
    SftimRec rec[6];            /* 0x3C start, 0x68 longest, 0x94, 0xC0 last, 0xEC, 0x118 */
    char unk144[0x158 - 0x144];
    long audioPts;              /* 0x158 audio start PTS in 90 kHz ticks, < 0 until set */
    int f160;                   /* 0x160 */
    int f164;                   /* 0x164 */
    char unk168[0x284 - 0x168];
    int f284;                   /* 0x284 latest frame time */
    int f288;                   /* 0x288 its unit */
    char unk28C[0x4B0 - 0x28C];
    SftimFld fld[1];            /* 0x4B0, indexed by channel */
    char unk4B4[0x4B8 - 0x4B4]; /* audioPts makes the record 8-aligned */
} SftimWork;
typedef char SftimWork_size_check[(sizeof(SftimWork) == 0x4B8) ? 1 : -1];

/* The movie info: picture size and rates from the first picture header. */
typedef struct SfdMvInf {
    int width;                  /* 0x00 */
    int height;                 /* 0x04 */
    int f08;                    /* 0x08 */
    int f0C;                    /* 0x0C */
    int bitRate;                /* 0x10 */
    int rate;                   /* 0x14 */
    char unk18[0x20 - 0x18];
    int vbv;                    /* 0x20 */
} SfdMvInf;
typedef char SfdMvInf_size_check[(sizeof(SfdMvInf) == 0x24) ? 1 : -1];

/* The stream header info (SFHDS_ProcessHdr): the raw header sfhds_SetHdrRaw copies, and what is read from it. */
typedef struct SfdHdInf {
    int valid;                  /* 0x00 nonzero once the header is read */
    char unk04[0x7C - 0x04];
    int f7C;                    /* 0x7C */
    char unk80[0x90 - 0x80];
    int len;                    /* 0x90 bytes in raw */
    char raw[0x800];            /* 0x94 */
} SfdHdInf;
typedef char SfdHdInf_size_check[(sizeof(SfdHdInf) == 0x894) ? 1 : -1];

/* Stream joints by channel id 0xBC..0xFF. */
typedef struct SfdSjTbl {
    char unk000[0x40];
    void *sj[0x44];             /* 0x040 */
    int unk150;                 /* 0x150 */
    int unk154;                 /* 0x154 */
} SfdSjTbl;

/* Channel ids of the SFD ring buffer; SFD_CH_NONE when absent. */
#define SFD_CH_NONE 8

typedef struct SfdChIds {
    char unk00[8];
    SfdSjTbl *sjTbl;            /* 0x08 */
    int unk0C;
    int sj;                     /* 0x10 the input channel, read at 0x34E3D0 */
    int video;                  /* 0x14 sfmps_CopyVideo writes to it (0x34EE64) */
    int audio;                  /* 0x18 sfmps_CopyAudio writes to it (0x34EC94) */
    int other;                  /* 0x1C */
} SfdChIds;
typedef char SfdChIds_size_check[(sizeof(SfdChIds) == 0x20) ? 1 : -1];

typedef struct SftimHn {
    char unk000[0x38];
    int mode;                   /* 0x38 */
    char unk03C[0x78 - 0x3C];
    SfdHdInf hdr;              /* 0x78 */
    SfdMvInf mv;                /* 0x90C */
    char unk930[0x950 - 0x930];
    struct SfdErr errInf;       /* 0x950 */
    char unk980[0x9A8 - 0x980];
    long rtotSj;                /* 0x9A8 bytes read from the stream joint */
    char unk9B0[0x9F8 - 0x9B0];
    struct SfdCnt cnt;          /* 0x9F8 */
    int cond[0xC9];             /* 0xA0C GetArrayElemA0C_35A1C8 reads it by index */
    SftimWork tim;              /* 0xD30 */
    char unk11E8[0x12E0 - 0x11E8];
    SfdUsrCb usrCb;             /* 0x12E0 */
    char unk12EC[0x1310 - 0x12EC];
    SfdTrack track[8];          /* 0x1310 one per track (ring buffer channel) */
    char unk16B0[0x1F74 - 0x16B0];
    SfdChIds ch;                /* 0x1F74 */
    char unk1F94[0x1FC0 - 0x1F94];
    struct SfdWork *work;       /* 0x1FC0 */
    char unk1FC4[4];
    int vidCh;                  /* 0x1FC8 track of the video stream */
    char unk1FCC[0x36B0 - 0x1FCC];
    int f36B0;                  /* 0x36B0 */
    char unk36B4[0x36C0 - 0x36B4];
    struct SfdPrf prf[4];       /* 0x36C0 decode time by picture type */
} SftimHn;
typedef char SftimHn_cond_check[((int)&((SftimHn *)0)->cond == 0xA0C) ? 1 : -1];
typedef char SftimHn_tim_check[((int)&((SftimHn *)0)->tim == 0xD30) ? 1 : -1];
typedef char SftimHn_usrCb_check[((int)&((SftimHn *)0)->usrCb == 0x12E0) ? 1 : -1];
typedef char SftimHn_ch_check[((int)&((SftimHn *)0)->ch == 0x1F74) ? 1 : -1];
typedef char SftimHn_work_check[((int)&((SftimHn *)0)->work == 0x1FC0) ? 1 : -1];
typedef char SftimHn_size_check[(sizeof(SftimHn) == 0x3740) ? 1 : -1];

/* User data buffer: pointer and length. */
typedef struct SfdUsrBuf {
    unsigned char *buf;         /* 0x00 */
    int len;                    /* 0x04 */
} SfdUsrBuf;

/* The picture user data area: buffer size, then buffer and stored length. */
typedef struct SfdUsrRec {
    char unk00[0x8];
    int size;                   /* 0x08 */
    SfdUsrBuf buf;              /* 0x0C */
} SfdUsrRec;
typedef char SfdUsrRec_size_check[(sizeof(SfdUsrRec) == 0x14) ? 1 : -1];

typedef struct SfdFrm {
    union {
        int state;              /* 0 free, 1 busy, 2/4 decoded */
        long word;
    } h;                        /* 0x00 */
    unsigned char *buf;         /* 0x08 */
    SftimRec rec;               /* 0x0C */
    int time;                   /* 0x38 */
    int unit;                   /* 0x3C */
    int x;                      /* 0x40 */
    int y;                      /* 0x44 */
    int f48;                    /* 0x48 */
    int ptsTime;                /* 0x4C */
    int dispTime;               /* 0x50 */
    SfdUsrBuf *usr;             /* 0x54 */
    int f58;                    /* 0x58 */
    MpvPicAtr pic;              /* 0x5C */
    char unkDC[0xE0 - 0xDC];
    long long decTime;          /* 0xE0 */
    int count;                  /* 0xE8 */
} SfdFrm;

/* One output plane pair: luma, chroma, buffer base and both strides. */
typedef struct SfdPlane {
    unsigned char *y;           /* 0x00 */
    unsigned char *c;           /* 0x04 */
    unsigned char *base;        /* 0x08 */
    short cPitch;               /* 0x0C */
    short yPitch;               /* 0x0E */
} SfdPlane;

typedef struct SfdOut {
    SfdPlane cur;               /* 0x00 */
    SfdPlane ref;               /* 0x10 */
    unsigned char *buf;         /* 0x20 */
    MpvPicAtr *pic;             /* 0x24 */
    int f28;                    /* 0x28 */
    int f2C;                    /* 0x2C */
} SfdOut;

/* The picture frame buffer setup in SfdWork. */
typedef struct SfdFrmCfg {
    int unk00;
    int unk04;
    int maxW;                   /* 0x08 largest picture the buffers fit */
    int maxH;                   /* 0x0C */
    int unk10;
    int bufW;                   /* 0x14 */
    int bufH;                   /* 0x18 */
    int nbuf;                   /* 0x1C */
    char *buf;                  /* 0x20 frame buffer area, or 0 */
} SfdFrmCfg;

/* The video input ring buffer (viBuf*), SfdWork.vi. */
typedef struct ViBuf {
    /* 0x00 */ unsigned int base;
    /* 0x04 */ unsigned int tagp;
    /* 0x08 */ int nblk;
    /* 0x0C */ int rd;
    /* 0x10 */ int rdofs;
    /* 0x14 */ int wr;
    /* 0x18 */ int size;
    /* 0x1C */ unsigned int f1C;
    /* 0x20 */ unsigned int f20;
    /* 0x24 */ unsigned int f24;
    /* 0x28 */ unsigned int f28;
    /* 0x2C */ unsigned int f2C;
    /* 0x30 */ unsigned int f30;
    /* 0x34 */ unsigned int f34;
    /* 0x38 */ unsigned int f38;
    /* 0x3C */ unsigned int f3C;
    /* 0x40 */ int sema;
    /* 0x44 */ int active;
    /* 0x48 */ long total;
    /* 0x50 */ void *ent;
    /* 0x54 */ int nent;
    /* 0x58 */ int f58;
    /* 0x5C */ int f5C;
} ViBuf;
typedef char ViBuf_size_check[(sizeof(ViBuf) == 0x60) ? 1 : -1];

typedef struct SfdWork {
    struct MpvHandle *dec;      /* 0x000 */
    SfdFrmCfg cfg;              /* 0x004 */
    char unk028[0x30 - 0x28];
    char *frmBuf[16];           /* 0x030 each frame's buffer */
    char unk070[0x78 - 0x70];
    unsigned int f78;           /* 0x078 picture types to time */
    int f7C;                    /* 0x07C */
    char unk080[0x84 - 0x80];
    int f84;                    /* 0x084 */
    int f88;                    /* 0x088 */
    MpvPicAtr pic;              /* 0x08C */
    int f10C;                   /* 0x10C */
    int f110;                   /* 0x110 set when f10C changed */
    int f114;                   /* 0x114 */
    char unk118[0x138 - 0x118];
    int curIdx;                 /* 0x138 */
    int refIdx;                 /* 0x13C */
    SfdPlane plane[2];          /* 0x140 */
    SfdFrm *cur;                /* 0x160 */
    SfdFrm *ref;                /* 0x164 */
    SfdFrm *hold;               /* 0x168 */
    int f16C;                   /* 0x16C */
    int f170;                   /* 0x170 */
    int xOfs;                   /* 0x174 */
    int nfrm;                   /* 0x178 */
    int unk17C;
    SfdFrm frm[16];             /* 0x180 frame pool */
    SfdUsrRec usrRec;           /* 0x1080 */
    SfdUsrBuf usr;              /* 0x1094 */
    char unk109C[0x1120 - 0x109C];
    long time;                  /* 0x1120 */
    char unk1128[0x1150 - 0x1128];
    sceMpeg mpeg;               /* 0x1150 what SFMPVP_Destroy resets (0x35681C, 0x356838) */
    ViBuf vi;                   /* 0x1198 the video input ring buffer */
    /* 0x11F8 what mpegError was last called with (0x356628): the callback's number, which is 0 for
     * an error (0x3564CC), or -1 after setup (0x35657C) */
    int cbType;
    char *errMsg;               /* 0x11FC the error message, which func_003565D0 returns */
} SfdWork;
/* The handle has it at 0x23A8 (0x354670, 0x354684), and its next member at 0x35A8 (0x34AC88). */
typedef char SfdWork_size_check[(sizeof(SfdWork) == 0x1200) ? 1 : -1];
typedef char SfdWork_vi_check[((int)&((SfdWork *)0)->vi == 0x1198) ? 1 : -1];
typedef char SfdWork_mpeg_check[((int)&((SfdWork *)0)->mpeg == 0x1150) ? 1 : -1];
typedef char SfdWork_cbType_check[((int)&((SfdWork *)0)->cbType == 0x11F8) ? 1 : -1];

/* Frame-pool lock guard enter/leave (16-byte guard on the caller stack). */
extern void Thunk_func_0033B658(char *guard);
extern void Thunk_func_0033B670(char *guard);
extern SfdFrm *SFMPVF_AllocFrm(SftimHn *hn);

extern int D_00459730[];        /* picture/extension type by 3-bit code */
extern int D_003EE2F0;          /* delimiter search error count */

/* Drop-frame layout for one frame rate, in frames. */
typedef struct SftimDf {
    int perHour;                /* 0x00 */
    int perTenMin;              /* 0x04 */
    int firstMin;               /* 0x08 first minute of each ten (no drop) */
    int perMin;                 /* 0x0C other minutes */
    int firstSec;               /* 0x10 first second of a dropped minute */
    int perSec;                 /* 0x14 */
    int minPerTen;              /* 0x18 */
    int dropped;                /* 0x1C frames skipped at a minute start */
} SftimDf;

extern int D_00459920[];        /* frame rate * 1000 by rate index */
extern SftimDf D_004596F0;      /* 29.97 */
extern SftimDf D_00459710;      /* 59.94 */
extern long long UTY_MulDivRound64(long long a, long long b, long long c);    /* a * b / c */

extern void SFTIM_Tc2Time(SftimTc *tc, int *time, int *unit);
/* The audio start PTS as a sample offset at sample rate sfreq, pts * sfreq /
 * 90000, or -1 while it is unset; stores the last PTS and result in D_003EE308
 * and D_003EE310 and never reads them back. */
extern int SFTIM_GetAudioStartSample(SftimWork *tim, int sfreq);
extern int GetArrayElemA0C_35A1C8(void *hn, int idx);      /* SFSET_GetCond */
extern int SFLIB_SetErr(SftimHn *hn, int code);
extern int SFHDS_GetMuxVerNum(void *hn);
extern void SFSET_SetCond(void *hn, int idx, int val);      /* SFSET_SetCond */

/* Track ch's time stamp queue (SfdBufCh.ptsQue). */
extern int SFPTS_IsPtsQueFull(SftimHn *hn, int ch);
/* Append *item unless its pts is negative or the queue isn't set up; *full as in
 * sfpts_WritePtsQueSub. An error code when the queue was full, else 0. */
extern int SFPTS_WritePtsQue(SftimHn *hn, int ch, const SfptsItem *item, int *full);

/* Picture header decode. */
extern int sfmpv_ChkMpvErr(SftimHn *hn, int st, int n, int code);
extern void sfmpv_ReadPtsQue(SftimHn *hn, MpvPicAtr *pic, Sint8 *psc, long *pts, long *time, int update);
extern void sfmpv_CalcRepeatField(SftimHn *hn, MpvPicAtr *pic, int update);
extern void sfmpv_ReformTc(SftimHn *hn, MpvPicAtr *info, long time, int update);
extern int sfmpv_DetectTcErr(SftimHn *hn, MpvPicAtr *info);
extern void sfmpv_DoReformTc(SftimHn *hn, MpvPicAtr *info, long time, int update);
extern void sfmpv_Pts2Tc(long time, int rate, int drop, int ofs, SftimTc *tc);
extern void sfmpv_SetHeadTtu(SftimHn *hn, MpvPicAtr *pic);
extern void sfmpv_SetDecTtu(SftimHn *hn, MpvPicAtr *pic);
extern int sfmpv_FirstPicAtr(SftimHn *hn, struct MpvHandle *mpv, MpvPicAtr *pic, SjChunk *ck);
extern void sfmpv_SetMvInf(SfdMvInf *mv, int bitRate, MpvPicAtr *pic, int vbv);
extern int sfmpv_ChkBufSiz(SftimHn *hn, SfdMvInf *mv);
extern void sfmpv_AddRtotSj(SftimHn *hn, int n);
extern void SFBUF_AddRtotSj(SftimHn *hn, int ch, int n);
extern void sfmpv_SetSkipTtu(SftimHn *hn);
/* The stream header. */
extern int sfhds_GetHd(void *hn);       /* the address of the header copy in the MPS work, or 0 */
extern void sfhds_CopyFhd(SfdHdInf *dst, SfdHdInf *src);
extern void sfhds_SetHdrSeek(SftimHn *hn);
extern int sfhds_SetHdrRaw(SftimHn *hn, char *raw, int len);
extern void SFHDS_ReprocessHdr(SftimHn *hn);

/* Copy len bytes from src into channel ch's ring buffer. For channel 1, the video (0x35BF28), a pts
 * of 0 or more is queued as their time stamp (0x34F27C-0x34F2AC). For channel 2, the audio
 * (0x35BF60), pts and len go to the callback D_003EE2FC, when there is one (0x34F2D4-0x34F2EC).
 * Other channels don't use pts. Returns 1, or an error code, or 0 when the buffer or the time stamp
 * queue has no room or the callback returns -1 (0x34F2F4). */
extern int sfmps_CopyDstBuft(SftimHn *hn, int ch, char *src, int len, long pts);
/* Set the end flag of each channel the handle has, then SFMPVP_Flush(hn, flag). */
extern void sfmps_SetTermDst(SftimHn *hn, int flag);
/* 1 when the end flag (bit 0) of every channel the handle has is set, else 0. */
extern int sfmps_GetTermDst(SftimHn *hn);

/* Flush the video input buffer, the first time only (0x3569B0); arg is stored at SfdWork + 0x1148
 * (0x3569C0). */
extern void SFMPVP_Flush(SftimHn *hn, int arg);

/* The picture count callbacks (conditions 0x24 and 0x25). */
typedef void (*SfdPicCntFn)(SftimHn *hn, int picType, SfdErr *inf);
extern void SFPLY_AddDecPic(SftimHn *hn, int n, int picType);
extern void SFPLY_AddSkipPic(SftimHn *hn, int n, int picType);

#endif
