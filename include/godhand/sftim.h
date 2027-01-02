/* include/godhand/sftim.h - Sofdec timing and picture-decode work areas.
 *
 * SftimHn is the Sofdec handle (SFD_Create's); the MWSFD player keeps it at
 * MwsfdHn.sfd (mwsfd.h). Offsets are exact; unnamed fields stay as unkNNN
 * padding. Field names are ours, taken from the functions that use them.
 */
#ifndef GODHAND_SFTIM_H
#define GODHAND_SFTIM_H

#include "godhand/criSj.h"
#include "godhand/sfpts.h"
#include "godhand/Sfd.h"
#include "godhand/MpvPicAtr.h"
#include "godhand/sceMpeg.h"
#include "godhand/sftrnHn.h"
#include "godhand/mwsfPlay.h"

struct MpvHandle;

typedef struct SfdErr {
    int nDec;                   /* 0x00 pictures decoded (SFPLY_AddDecPic) */
    int nSkip;                  /* 0x04 pictures skipped (SFPLY_AddSkipPic) */
    int f08;                    /* 0x08 */
    int f0C;                    /* 0x0C */
    int nEmptyB;                /* 0x10 empty B pictures (sfmpv_IsEmptyBpic, 0x3535BC) */
    int nEmptyP;                /* 0x14 empty P pictures (0x353604) */
    char unk18[0x20 - 0x18];
    int f20;                    /* 0x20 the time stands still while it is nonzero
                                 * (sftim_IsTimeIncre) */
    char unk24[0x28 - 0x24];
    int f28;                    /* 0x28 */
    int err;                    /* 0x2C */
} SfdErr;
typedef char SfdErr_size_check[(sizeof(SfdErr) == 0x30) ? 1 : -1];

/* What SFD_Create takes; the handle starts with a copy. */
typedef struct SfdCrePrm {
    void **trif;                /* 0x00 the interface table of each of the nine stages (0x35BCD8) */
    void *buf;                  /* 0x04 the buffers' memory */
    int prepSize;               /* 0x08 bytes to buffer before the start, if positive (0x34F8E4) */
    int f0C;                    /* 0x0C */
    int f10;                    /* 0x10 */
    int unk14[5];               /* 0x14 */
    int f28;                    /* 0x28 */
    int nfrm;                   /* 0x2C frame buffers */
    int width;                  /* 0x30 */
    int height;                 /* 0x34 */
    int fmt;                    /* 0x38 buffer format, as mwsfcre_ConvBufFmtFromMwsfd gives it */
    void *work;                 /* 0x3C */
    int workSize;               /* 0x40 */
} SfdCrePrm;
typedef char SfdCrePrm_size_check[(sizeof(SfdCrePrm) == 0x44) ? 1 : -1];

/* A sum of time spans (SFTMR_AddTsum). */
typedef struct SfdPrf {
    long sum;                   /* 0x00 */
    long min;                   /* 0x08 */
    long max;                   /* 0x10 */
    int n;                      /* 0x18 how many were added */
} SfdPrf; /* 0x20 */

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
#define SFTIM_SMPL_NUM  32

/* A clock: gives the time and its unit, and returns 0 or an error. */
typedef int (*SftimTimeFn)(struct SftimHn *hn, int *time, int *unit);
/* The caller's own clock (SFD_SetExtClockFn): gives its position, which may wrap, and its unit
 * (0x35AD7C). */
typedef int (*SftimExtClockFn)(int obj, int *pos, int *unit);

typedef struct SftimWork {
    SftimTimeFn timeFn[6];      /* 0x00 the clocks SFTIM_GetNowTime chooses from: none, vsync, audio
                                 * (0x34B008), func_0035AD00, the user's (0x35AF2C), the external
                                 * clock */
    /* 0x18 the user's skip test, set by SFD_SetUsrIsSkipFn (hn+0xD48, 0x35AEB0); sfmpv_IsLate
     * returns its answer when it is set (0x353688) */
    int (*usrIsSkipFn)(struct SftimHn *hn, int picType, int time, int unit);
    SftimTc tc;                 /* 0x1C current timecode */
    SftimRec rec[6];            /* 0x3C start, 0x68 longest, 0x94, 0xC0 last, 0xEC, 0x118 */
    int unk144;                 /* 0x144 SFTIM_InitHn zeroes this and the next (0x35A390) */
    int unk148;
    long clockBase;             /* 0x150 the stream clock's offset, -1 until set */
    long audioPts;              /* 0x158 audio start PTS in 90 kHz ticks, < 0 until set */
    int f160;                   /* 0x160 */
    int f164;                   /* 0x164 */
    int unk168;
    int unk16C[SFTIM_SMPL_NUM]; /* 0x16C SFTIM_InitHn zeroes it (0x35A3C0) */
    int smplHz;                 /* 0x1EC second argument of the last SFCON_WriteTotSmplQue */
    int unk1F0;                 /* 0x1F0 the sample total sfmpv_CalcAudioTotTime adds up */
    int smplWr;                 /* 0x1F4 totals written to totSmpl */
    int smplRd;                 /* 0x1F8 and taken from it */
    int totSmpl[SFTIM_SMPL_NUM];    /* 0x1FC queue of sample totals */
    int frmTime;                /* 0x27C time of the frame SFMPV_GetRead took last */
    int frmUnit;                /* 0x280 its unit */
    int f284;                   /* 0x284 latest frame time */
    int f288;                   /* 0x288 its unit */
    int unk28C;                 /* 0x28C to 0x2A4: SFTIM_InitHn's values (0x35A47C to 0x35A490) */
    int unk290;
    int unk294;
    int unk298;
    int unk29C;
    int unk2A0;
    int unk2A4;
    /* 0x2A8 the time sftim_GetTimeVsync gives, in vsyncs. Volatile, because SFTIM_InitHn reads it
     * back right after clearing it (0x35A418, 0x35A430). */
    volatile int vsync;
    int speed;                  /* 0x2AC 1000 is normal (SFD_SetSpeed) */
    int unk2B0;                 /* 0x2B0 to 0x2C8: SFTIM_InitHn's values (0x35A494 to 0x35A4A4) */
    int unk2B4;
    int unk2B8;
    int unk2BC;
    float unk2C0;               /* 0x2C0 set to -1.0f (swc1, 0x35A4A0) */
    int unk2C4;
    float unk2C8;               /* 0x2C8 set to -1.0f (swc1, 0x35A45C) */
    /* 0x2CC the time since take-off, in the units of vsync: below 0 until sftim_IsTakeOffExecTime
     * first asks. Volatile, because the vblank handler adds to it (0x35A74C) and a reader loads it
     * again for its second use (0x35B868, 0x35B888). */
    volatile int takeOffTime;
    int unk2D0;                 /* 0x2D0 the value of vsync at the init (0x35A460) */
    SftimExtClockFn extClockFn; /* 0x2D4 set by SFD_SetExtClockFn */
    /* The external clock's state. Volatile, because sftim_GetTimeExtClock reads lastPos twice
     * (0x35AD98, 0x35ADA8), and sftim_GetVtimeTmr loads total and lastTick in the order of volatile
     * reads (0x35A870, 0x35A880). For extClockArg1 only SFTIM_InitHn's order shows it: retail moves
     * the store to lastTick ahead of plain ones (0x35A454), as it does when another volatile store
     * comes after it, and that is this one (0x35A468). Without it, 5 words differ (of 135). */
    volatile int lastPos;       /* 0x2D8 last position read, -5 before the first */
    volatile int total;         /* 0x2DC running total of positions read */
    volatile int lastTick;      /* 0x2E0 the unit last read with it */
    volatile int extClockArg1;  /* 0x2E4 the position the clock wraps after (0x35ADB8) */
    int extClockArg2;           /* 0x2E8 what extClockFn is called with */
    int unk2EC;
    SftrnHn tst;                /* 0x2F0 */
    SftimFld fld[64];           /* 0x4B0, by frame offset (0x3522F0 fills 64 slots) */
    SfdUsrCb usrCb;             /* 0x5B0 the user data callback, cleared by SFTIM_InitHn
                                 * (0x35A4B0) */
} SftimWork;
typedef char SftimWork_size_check[(sizeof(SftimWork) == 0x5C0) ? 1 : -1];

/* The movie info: picture size and rates from the first picture header. */
typedef struct SfdMvInf {
    int width;                  /* 0x00 */
    int height;                 /* 0x04 */
    int f08;                    /* 0x08 */
    int f0C;                    /* 0x0C */
    int bitRate;                /* 0x10 */
    int rate;                   /* 0x14 */
    int f18;                    /* 0x18 sfmps_SetMpsHd reports 50 times it as the rate (0x34FBE4) */
    int f1C;                    /* 0x1C */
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

/* The MPS work: the video streams found, and stream joints by channel id 0xBC..0xFF. */
typedef struct SfdSjTbl {
    void *mps;                  /* 0x000 the MPS handle (SFMPS_Destroy) */
    int f04;                    /* 0x004 */
    int f08;                    /* 0x008 */
    int unk0C;
    long clock;                 /* 0x010 */
    long now;                   /* 0x018 the largest long until known */
    int nConcat;                /* 0x020 streams joined on so far (sfmps_Concat) */
    int curVch;                 /* 0x024 video stream of the last piece (sfmps_CopyVideo) */
    int last;                   /* 0x028 audio: the last time mark (sfmps_CopyAudio) */
    int firstVch;               /* 0x02C the first one met, -1 before */
    int f30;                    /* 0x030 audio: the first time mark (sfmps_CopyAudio); also
                                 * copied into the player's record */
    int playVch;                /* 0x034 the one decoded, -1 until chosen */
    int mark;                   /* 0x038 audio: the mark whose data is handed on */
    int f3C;                    /* 0x03C what sfmps_ShortSupply ends the channels with, and
                                 * sfmps_ChkSupply's end-code flag */
    void *sj[0x44];             /* 0x040 */
    int unk150;                 /* 0x150 */
    int unk154;                 /* 0x154 */
    int gap;                    /* 0x158 bytes passed since an end code that was skipped, negative
                                 * once a packet has followed (sfmps_DecodeOneUnit) */
} SfdSjTbl;

/* Channel ids of the SFD ring buffer; SFD_CH_NONE when absent. That this is an enum is our guess,
 * from the load of SfdMpvStg.ch after the store at 0x350D38. */
typedef enum SfdCh { SFD_CH_NONE = 8 } SfdCh;

typedef struct SfdChIds {
    int prep;                   /* 0x00 */
    int term;                   /* 0x04 */
    int sjTbl;                  /* 0x08 an SfdSjTbl *, kept as an int: retail's loads of it stay
                                 * below int stores (0x34E4FC, 0x34E9FC), and a pointer's would
                                 * move above them */
    void *trif;                 /* 0x0C */
    int sj;                     /* 0x10 the input channel, read at 0x34E3D0 */
    int video;                  /* 0x14 sfmps_CopyVideo writes to it (0x34EE64) */
    int audio;                  /* 0x18 sfmps_CopyAudio writes to it (0x34EC94) */
    int other;                  /* 0x1C */
    int ofs;                    /* 0x20 read total just past the end code, negative until seen
                                 * (sfmps_ChkSupply, 0x34F520 to 0x34F53C) */
} SfdChIds;
typedef char SfdChIds_size_check[(sizeof(SfdChIds) == 0x24) ? 1 : -1];

/* The seek record in the handle at 0x36B0 (0x358558). */
typedef struct SfseeSub {
    int unk00;
    int unk04;
    int unk08;
} SfseeSub;

/* A rate and channel count, once set. */
typedef struct MpsInfo {
    int set;                    /* 0x00 */
    int rate;                   /* 0x04 */
    int ch;                     /* 0x08 */
} MpsInfo;

typedef struct MpsAud {
    int on;                     /* 0x00 */
    char pad4[8];
    int rate;                   /* 0x0C */
    char pad10[0x24];
    int scale;                  /* 0x34 */
} MpsAud;

/* The seek object (the first 0xDD8 bytes; its size isn't known). */
typedef struct SfdSeekObj {
    int done;                   /* 0x000 set once the head is analyzed (sfsee_ExecHeadAnaly) */
    int rate;                   /* 0x004 */
    int ch;                     /* 0x008 */
    MpsAud aud;                 /* 0x00C */
    char unk044[0x8A0 - 0x44];
    MpsInfo mps;                /* 0x8A0 */
    char unk8AC[0xAD0 - 0x8AC];
    MpsInfo vid;                /* 0xAD0 */
    char unkADC[0xD0C - 0xADC];
    MpsInfo adx;                /* 0xD0C */
    char unkD18[0xDAC - 0xD18];
    int headPos;                /* 0xDAC stream position the first time below belongs to */
    int time;                   /* 0xDB0 */
    int unit;                   /* 0xDB4 */
    char unkDB8[0xDC4 - 0xDB8];
    int fileSize;               /* 0xDC4 SFD_SetFileSize */
    int totTime0;               /* 0xDC8 */
    int totTime1;               /* 0xDCC */
    int byteRate;               /* 0xDD0 SFD_SetByteRate */
    int seekPos;                /* 0xDD4 SFD_SetSeekPos */
} SfdSeekObj;
typedef char SfdSeekObj_seekPos_check[((int)&((SfdSeekObj *)0)->seekPos == 0xDD4) ? 1 : -1];

typedef struct SfseeRec {
    SfdSeekObj *seekObj;          /* 0x00 */
    SfseeSub sub;               /* 0x04 */
} SfseeRec;
typedef char SfseeRec_size_check[(sizeof(SfseeRec) == 0x10) ? 1 : -1];

/* User data buffer: pointer and length. */
typedef struct SfdUsrBuf {
    unsigned char *buf;         /* 0x00 */
    int len;                    /* 0x04 */
} SfdUsrBuf;

#define SFD_USR_NUM 18          /* picture user data buffers a work area has room for */

/* The picture user data area (func_00350528 lays it out, sfmpv_InitPicUsr clears it): the caller's
 * area, how many buffers it holds and the size of each, then the buffers. Retail indexes one array
 * at 0x0C from entry 2 on (0x354B44 to 0x354B80, 0x3505BC to 0x3505CC). */
typedef struct SfdUsrRec {
    unsigned char *base;        /* 0x00 */
    int num;                    /* 0x04 */
    int size;                   /* 0x08 */
    SfdUsrBuf buf[SFD_USR_NUM]; /* 0x0C 0: the picture being read, 1: a copy of the
                                 * last I or P picture's (0x35422C to 0x354248),
                                 * 2 on: one per frame */
} SfdUsrRec;
typedef char SfdUsrRec_size_check[(sizeof(SfdUsrRec) == 0x9C) ? 1 : -1];

#define SFD_FRM_NUM 16          /* pictures in the frame pool */

typedef struct SfdFrm {
    union {
        int state;              /* 0 free, 1 busy, 2/4 decoded */
        int w[2];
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
    int id;                     /* 0x58 given when the picture is handed out, -1 before */
    MpvPicAtr pic;              /* 0x5C */
    char unkDC[0xE0 - 0xDC];
    long decTime;               /* 0xE0 */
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
    void *unk10;                /* 0x10 always 0 (SFD_SetMpvParaTbl) */
    int bufW;                   /* 0x14 */
    int bufH;                   /* 0x18 */
    int nbuf;                   /* 0x1C */
    void *buf;                  /* 0x20 frame buffer area, or 0 */
} SfdFrmCfg;

/* The MPEG decoder's two work buffers, aligned to 0x40 (0x356478, 0x35647C). */
typedef struct SfdMpegBuf {
    int p[2];
} SfdMpegBuf;

/* Each frame's buffer. */
typedef struct SfdFrmBufs {
    char *p[SFD_FRM_NUM];
} SfdFrmBufs;

/* The video input ring buffer (viBuf*), SfdVidBlock.vi. */
typedef struct ViBuf {
    /* 0x00 */ unsigned char *base;
    /* 0x04 */ void *tagp;               /* DMA tags, uncached */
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

/* The video control words, SfdVidBlock.ctl. */
typedef struct SfdVibufCtl {
    int state;                  /* 0x00 1 once the setup is done, 0 when video is off */
    int pscPrev;                /* 0x04 picture start codes in the piece before the last */
    int pscLast;                /* 0x08 picture start codes in the last piece searched */
    int pscNum;                 /* 0x0C those of the pieces before that, less one for each picture
                                 * decoded (sfmpvp_ConsumePsc, 0x356E94) */
    unsigned char tail[3];      /* 0x10 last 3 bytes of the piece before */
    char pad13;
    int pending;                /* 0x14 1 while SFMPVP_DecodeFrmSj decodes a picture */
    int endPut;                 /* 0x18 set to 1 when mpegNodata puts the end codes in (0x356748);
                                 * SFMPVP_DecodeFrmSj then returns -3 */
    int flushed;                /* 0x1C 1 once SFMPVP_Flush has flushed the ViBuf (0x3569C4) */
    int flushArg;               /* 0x20 SFMPVP_Flush's arg (0x3569C0) */
    char pad24[4];
} SfdVibufCtl;
typedef char SfdVibufCtl_size_check[(sizeof(SfdVibufCtl) == 0x28) ? 1 : -1];

/* The video block at SfdWork 0x1128: the control words, the MPEG decoder object and the ring
 * buffer. Retail reaches the ring buffer as the block's address + 0x70 (0x356524, 0x356530,
 * 0x356C18). */
typedef struct SfdVidBlock {
    SfdVibufCtl ctl;            /* 0x00 */
    sceMpeg mpeg;               /* 0x28 what SFMPVP_Destroy resets (0x35681C, 0x356838) */
    ViBuf vi;                   /* 0x70 the video input ring buffer */
} SfdVidBlock;
typedef char SfdVidBlock_mpeg_check[((int)&((SfdVidBlock *)0)->mpeg == 0x28) ? 1 : -1];
typedef char SfdVidBlock_vi_check[((int)&((SfdVidBlock *)0)->vi == 0x70) ? 1 : -1];
typedef char SfdVidBlock_size_check[(sizeof(SfdVidBlock) == 0xD0) ? 1 : -1];

/* libmpeg's callbacks, by the numbers func_003563B8 registers them under (0x3564CC to 0x35651C). */
typedef enum SfdMpegCbType {
    SFD_MPEG_CB_NONE = -1,
    SFD_MPEG_CB_ERROR,          /* mpegError */
    SFD_MPEG_CB_NODATA,         /* mpegNodata */
    SFD_MPEG_CB_STOPDMA,        /* func_00356790 */
    SFD_MPEG_CB_RESTARTDMA      /* func_003567B8 */
} SfdMpegCbType;

/* What mpegError was last called with: the first 8 bytes of the callback's data (0x356628). */
typedef struct SfdMpegErr {
    SfdMpegCbType type;         /* 0x0 SFD_MPEG_CB_NONE after setup (0x35657C) */
    char *msg;                  /* 0x4 the error message, which func_003565D0 returns */
} SfdMpegErr;

/* What sfmpv_ComplementPts keeps between pictures, to give a time stamp to pictures that repeat
 * the last one. */
typedef struct SfdCmplPts {
    int ofs;                    /* 0x00 the frame offset (pic->ofs) of that picture */
    int base;                   /* 0x04 frames counted before the current group */
    int run;                    /* 0x08 the group's frame count so far */
    SfptsItem last;             /* 0x10 the last stamp read (0x352190, 0x35219C) */
} SfdCmplPts;
typedef char SfdCmplPts_size_check[(sizeof(SfdCmplPts) == 0x20) ? 1 : -1];

typedef struct SfdWork {
    struct MpvHandle *dec;      /* 0x000 */
    SfdFrmCfg cfg;              /* 0x004 */
    SfdMpegBuf mpegBuf;         /* 0x028 */
    SfdFrmBufs frmBuf;          /* 0x030 */
    SfdFrm *drawn;              /* 0x070 the picture handed out (sfmpv_AddReadSub) */
    unsigned int f74;           /* 0x074 which pictures sfmpv_IsDefect lets through */
    unsigned int f78;           /* 0x078 picture types to time */
    int f7C;                    /* 0x07C */
    int f80;                    /* 0x080 */
    int f84;                    /* 0x084 */
    int f88;                    /* 0x088 */
    MpvPicAtr pic;              /* 0x08C */
    int f10C;                   /* 0x10C */
    int f110;                   /* 0x110 set when f10C changed */
    int f114;                   /* 0x114 */
    SfdCmplPts cmplPts;         /* 0x118 set up by sfmpv_InitComplementPts */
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
    SfdFrm frm[SFD_FRM_NUM];    /* 0x180 frame pool */
    SfdUsrRec usrRec;           /* 0x1080 */
    char unk111C[0x1120 - 0x111C];
    long time;                  /* 0x1120 */
    SfdVidBlock vid;            /* 0x1128 */
    SfdMpegErr err;             /* 0x11F8 */
} SfdWork;
/* The handle has it at 0x23A8 (0x354670, 0x354684), and its next member at 0x35A8 (0x34AC88). */
typedef char SfdWork_size_check[(sizeof(SfdWork) == 0x1200) ? 1 : -1];
typedef char SfdWork_vid_check[((int)&((SfdWork *)0)->vid == 0x1128) ? 1 : -1];
typedef char SfdWork_err_check[((int)&((SfdWork *)0)->err == 0x11F8) ? 1 : -1];

/* The info SFMPV_GetRead gives for a picture. */
typedef struct SfdFrmInf {
    int fmtA;                   /* 0x00 */
    int w04;
    int w08;
    int w0C;
    int fmtB;                   /* 0x10 */
    int time;                   /* 0x14 */
    int unit;                   /* 0x18 time scale */
    int fmtC;                   /* 0x1C */
    int w20;                    /* 0x20 copied to the playback record's head */
    int w24;                    /* 0x24 */
    int w28;                    /* 0x28 */
    int stm;                    /* 0x2C the stream it belongs to */
    int timeB;                  /* 0x30 */
    int timeA;                  /* 0x34 */
    char unk38[0x48 - 0x38];
    MwsfTail tail;              /* 0x48 copied to the playback record 0x50 */
} SfdFrmInf;
typedef char SfdFrmInf_size_check[(sizeof(SfdFrmInf) == 0x80) ? 1 : -1];

/* What the handle keeps for one picture handed out: whether it is out, and its info. */
typedef struct SfdVfrm {
    int used;                   /* 0x00 */
    int unk04;
    SfdFrmInf inf;              /* 0x08 */
} SfdVfrm;
typedef char SfdVfrm_size_check[(sizeof(SfdVfrm) == 0x88) ? 1 : -1];

/* The parameters SFD_SetAdxtPara takes; it rounds the two buffer addresses up to 32. */
typedef struct SfdAdxtPara {
    int f00;                    /* 0x00 */
    int f04;                    /* 0x04 */
    void *buf08;                /* 0x08 */
    int f0C;                    /* 0x0C */
    int f10;                    /* 0x10 */
    int f14;                    /* 0x14 */
    void *buf18;                /* 0x18 */
} SfdAdxtPara;
typedef char SfdAdxtPara_size_check[(sizeof(SfdAdxtPara) == 0x1C) ? 1 : -1];

/* The callback table the ADXT side installs (SFADXT_Create, 0x34AD5C). The handles are void *, as
 * are SfdAdxt.adxt, SfdAdxt.sj, SftimHn.cb and AdxPly.rna: retail loads rna (0x34AD64) only after
 * the stores of the other three, so it took them for one type. */
typedef struct SfCbTbl {
    void *rna;                  /* 0x00 the ADXT handle's RNA output (0x34AD64) */
    void *fn04;                 /* 0x04 */
    void *fn08;                 /* 0x08 */
    void *fn0C;                 /* 0x0C */
    void *fn10;                 /* 0x10 */
    void (*setSpeed)(struct SftimHn *hn, int speed); /* 0x14 SFADXT_SetSpeed */
} SfCbTbl;

/* The ADXT side of the handle, its record at 0x35A8. */
typedef struct SfdAdxt {
    void *adxt;                 /* 0x00 the ADXT handle */
    void *sj;                   /* 0x04 its stream joint, an SjObj */
    SfdAdxtPara para;           /* 0x08 what it was created with */
    int f24;                    /* 0x24 */
    int f28;                    /* 0x28 */
    int f2C;                    /* 0x2C sfadxt_DoPause does nothing on a resume while it is 1 */
    int f30;                    /* 0x30 */
    int f34;                    /* 0x34 */
    int lead;                   /* 0x38 audio samples played ahead of the video */
    /* 0x3C next step, sfadxt_CopyData once in sync */
    void (*step)(struct SftimHn *hn, void *data, int len, int *done);
    int f40;                    /* 0x40 sfadxt_GetHd gives no header once it is positive */
    int svrFreq;                /* 0x44 the rate last given to ADXT_SetSvrFreq, -1 before */
    int f48;                    /* 0x48 */
    int f4C;                    /* 0x4C */
    char unk50[0xB4 - 0x50];
    SfCbTbl cbTbl;              /* 0xB4 */
    char unkCC[0x108 - 0xCC];
} SfdAdxt;
typedef char SfdAdxt_size_check[(sizeof(SfdAdxt) == 0x108) ? 1 : -1];

/* The records of the video and audio decoding stages. */
typedef struct SfdMpvStg {
    int prep;                   /* 0x00 */
    int term;                   /* 0x04 */
    SfdWork *work;              /* 0x08 */
    void *trif;                 /* 0x0C */
    SfdCh ch;                   /* 0x10 track of the video stream */
    int out;                    /* 0x14 */
    char unk18[0x20 - 0x18];
    int seekOfs;                /* 0x20 where the first picture after a seek is, negative until
                                 * found (sfmpv_FixedForSeek) */
    char unk24[0x44 - 0x24];
} SfdMpvStg;
typedef char SfdMpvStg_size_check[(sizeof(SfdMpvStg) == 0x44) ? 1 : -1];

typedef struct SfdAdxtStg {
    int prep;                   /* 0x00 */
    int term;                   /* 0x04 */
    /* 0x08 the address of the stage's SfdAdxt. An int, because retail reads it after the store
     * through the int pointer before it (0x34A434, 0x34A444) */
    int adxt;
    void *trif;                 /* 0x0C */
    int ch;                     /* 0x10 track of the audio stream */
    int out;                    /* 0x14 track the decoded audio goes to */
    char unk18[0x44 - 0x18];
} SfdAdxtStg;
typedef char SfdAdxtStg_size_check[(sizeof(SfdAdxtStg) == 0x44) ? 1 : -1];

/* The record of the user stream stage. */
typedef struct SfdUsrStg {
    int prep;                   /* 0x00 */
    int term;                   /* 0x04 */
    char *sj;                   /* 0x08 the user stream joints, 16 bytes each (SFD_SetUsrSj) */
    void *trif;                 /* 0x0C */
    int ch;                     /* 0x10 track they read, SFD_CH_NONE if none */
    char unk14[0x44 - 0x14];
} SfdUsrStg;
typedef char SfdUsrStg_size_check[(sizeof(SfdUsrStg) == 0x44) ? 1 : -1];

#define SFD_COND_NUM    0x64

#define SFD_STAT_SETUP_A    3   /* SftimHn.stat 3 and 4 accept a track call */
#define SFD_STAT_SETUP_B    4

/* The Sofdec handle. From 0x1F30 it holds one 0x44-byte record for each of nine stages (0x35C338):
 * 0x00 prepared flag, 0x04 end flag, 0x08 the stage's own data, 0x0C its interface table, 0x10 the
 * track it reads, 0x14 the up to three it writes. The members of a record used by name are listed
 * one by one here. */
typedef struct SftimHn {
    SfdCrePrm prm;              /* 0x00 */
    int dirty;                  /* 0x44 set by sfbuf_RingAddSub (0x34C4C4), SFD_Start, SFD_Pause */
    int stat;                   /* 0x48 SFLIB_SetErr negates it when positive (0x34DDB8-0x34DDC4) */
    int phase;                  /* 0x4C sfply_Fin sets 6 */
    int pauseSw;                /* 0x50 the last pause switch, 0 for none */
    int unk54;
    int frmMode;                /* 0x58 2: pictures are handed out by id (SFMPV_GetRead) */
    int nextFrmId;              /* 0x5C (SFMPVF_IssueFrmId) */
    int stop;                   /* 0x60 nonzero ends playback (sfply_ChkFin) */
    char unk064[0x78 - 0x64];
    SfdHdInf hdr;               /* 0x78 */
    SfdMvInf mv;                /* 0x90C */
    char unk930[0x950 - 0x930];
    struct SfdErr errInf;       /* 0x950 */
    char unk980[0x990 - 0x980];
    long mpsRead;               /* 0x990 bytes the MPS decoder took (sfmps_DecodeSomeUnit) */
    long total1;                /* 0x998 */
    long flowCnt;               /* 0x9A0 */
    long rtotSj;                /* 0x9A8 bytes read from the stream joint */
    long skipped;               /* 0x9B0 bytes sfmpv_GoDdelim passed over that weren't padding */
    long f9B8;                  /* 0x9B8 counts of the audio input joint (sfadxt_UpdateFlowCnt) */
    long f9C0;                  /* 0x9C0 */
    long discarded;             /* 0x9C8 ADX bytes dropped to catch up with the video */
    long f9D0;                  /* 0x9D0 flow counts of the ADXT stream joint */
    long f9D8;                  /* 0x9D8 */
    char unk9E0[0x9F8 - 0x9E0];
    SfdErrSlot errSlot;         /* 0x9F8 */
    int cond[SFD_COND_NUM];     /* 0xA0C GetArrayElemA0C_35A1C8 reads it by index */
    int condSet[SFD_COND_NUM];  /* 0xB9C the conditions a reset puts back (sfply_ResetHn) */
    int unkD2C;
    SftimWork tim;              /* 0xD30 */
    char unk12F0[0x1310 - 0x12F0];
    SfdTrack track[8];          /* 0x1310 one per track (ring buffer channel) */
    SfdVfrm vfrm[SFD_FRM_NUM];  /* 0x16B0 one per picture of the frame pool */
    char unk1F30[0x1F44 - 0x1F30];
    int memCh;                  /* 0x1F44 track the memory reader writes (SFMEM_ExecServer) */
    char unk1F48[0x1F74 - 0x1F48];
    SfdChIds ch;                /* 0x1F74 */
    char unk1F98[0x1FB8 - 0x1F98];
    SfdMpvStg mpv;              /* 0x1FB8 */
    SfdAdxtStg aud;             /* 0x1FFC */
    char unk2040[0x20D8 - 0x2040];
    int vomCh;                  /* 0x20D8 track the video output reads */
    char unk20DC[0x2114 - 0x20DC];
    void *cb;                   /* 0x2114 the audio output's callbacks, an SfCbTbl */
    int unk2118;
    int aomCh;                  /* 0x211C track the audio output reads */
    char unk2120[0x2150 - 0x2120];
    SfdUsrStg usr;              /* 0x2150 */
    char unk2194[0x23A8 - 0x2194];
    SfdWork wk;                 /* 0x23A8 what mpv.work points at once SFMPV_Create has run */
    SfdAdxt adxtRec;            /* 0x35A8 */
    SfseeRec see;               /* 0x36B0 */
    struct SfdPrf prf[4];       /* 0x36C0 decode time by picture type */
    char unk3740[0x37A0 - 0x3740];
    void (*readCb)(void *obj, char *ptr, int len);  /* 0x37A0 */
    void *readCbObj;            /* 0x37A4 */
    int readPos;                /* 0x37A8 */
    Sint8 *lastRead;            /* 0x37AC start of the last data offered to readCb (0x34E43C) */
} SftimHn;
typedef char SftimHn_dirty_check[((int)&((SftimHn *)0)->dirty == 0x44) ? 1 : -1];
typedef char SftimHn_hdr_check[((int)&((SftimHn *)0)->hdr == 0x78) ? 1 : -1];
typedef char SftimHn_mpsRead_check[((int)&((SftimHn *)0)->mpsRead == 0x990) ? 1 : -1];
typedef char SftimHn_errSlot_check[((int)&((SftimHn *)0)->errSlot == 0x9F8) ? 1 : -1];
typedef char SftimHn_cond_check[((int)&((SftimHn *)0)->cond == 0xA0C) ? 1 : -1];
typedef char SftimHn_tim_check[((int)&((SftimHn *)0)->tim == 0xD30) ? 1 : -1];
typedef char SftimHn_usrCb_check[((int)&((SftimHn *)0)->tim.usrCb == 0x12E0) ? 1 : -1];
typedef char SftimHn_vfrm_check[((int)&((SftimHn *)0)->vfrm == 0x16B0) ? 1 : -1];
typedef char SftimHn_ch_check[((int)&((SftimHn *)0)->ch == 0x1F74) ? 1 : -1];
typedef char SftimHn_mpv_check[((int)&((SftimHn *)0)->mpv == 0x1FB8) ? 1 : -1];
typedef char SftimHn_aud_check[((int)&((SftimHn *)0)->aud == 0x1FFC) ? 1 : -1];
typedef char SftimHn_usr_check[((int)&((SftimHn *)0)->usr == 0x2150) ? 1 : -1];
typedef char SftimHn_wk_check[((int)&((SftimHn *)0)->wk == 0x23A8) ? 1 : -1];
typedef char SftimHn_adxtRec_check[((int)&((SftimHn *)0)->adxtRec == 0x35A8) ? 1 : -1];
typedef char SftimHn_see_check[((int)&((SftimHn *)0)->see == 0x36B0) ? 1 : -1];
typedef char SftimHn_readCb_check[((int)&((SftimHn *)0)->readCb == 0x37A0) ? 1 : -1];
/* The size SFD_Init sets as D_003EE2E4 (0x34DB80). */
typedef char SftimHn_size_check[(sizeof(SftimHn) == 0x37B0) ? 1 : -1];

/* The tables SFD_SetMpvParaTbl and SFD_SetAdxtPara fill for the next handle. */
extern SfdFrmCfg D_00766BA8;
extern SfdMpegBuf D_00766BD0;
extern SfdFrmBufs D_00766BD8;
extern SfdAdxtPara D_00760D90;
extern void SFD_SetMpvParaTbl(SfdFrmCfg *cfg, int *buf, void **frmBuf);
extern void SFD_SetAdxtPara(SfdAdxtPara *para);

extern int SfdTrack_callIfIdle(SftimHn *hn, int trno, int arg1, int arg2);


/* The ADXT stage (sfadxt_*). */
/* Takes the handle's ADXT parameters into ax; 0, or an error when no buffer was given. */
extern int sfadxt_InitInf(SftimHn *hn, SfdAdxt *ax);
/* A new ADXT handle for these parameters, or 0. */
extern void *sfadxt_CreateEx(SfdAdxtPara *para);
extern void sfadxt_WaitStart(void *hn, int sw);
extern void sfadxt_SetTimeFn(void *hn);
/* What SFADXT_Create puts in SfCbTbl. */
extern void func_00349BA8(int hn);
extern void func_00349BC8(int hn);
extern void func_00349BE8(int hn, int vol);
extern void func_00349C08(int hn);
extern void SFADXT_SetSpeed(SftimHn *hn, int speed);
extern int sfadxt_RingGetRead(SftimHn *hn, Sint8 **data, Sint32 *len);
extern int sfadxt_RingAddRead(SftimHn *hn, int len);
extern void sfadxt_UpdateFlowCnt(SftimHn *hn);
/* Hand the waiting data to the current step and take out what it used; its size goes to size. */
extern int sfadxt_SupplyData(SftimHn *hn, int *size);
/* The three steps SfdAdxt.step takes. */
extern void func_0034A400(SftimHn *hn, void *data, int size, int *done);
extern void sfadxt_AdjustSync(SftimHn *hn, void *data, int len, int *done);
extern void sfadxt_CopyData(SftimHn *hn, void *data, int len, int *done);
extern char *sfadxt_SearchAlign(void *hn, char *buf, int len);

/* The video stage's ring (sfmpv_*). */
extern int sfmpv_CheckViBufSiz(SftimHn *hn);
/* How many bytes of the ring can be decoded, and what ends them. */
extern int sfmpv_GetActiveSize(SftimHn *h, int *dist, int *code, int *flag);

/* Frame-pool lock guard enter/leave (16-byte guard on the caller stack). */
extern void Thunk_func_0033B658(void *guard);
extern void Thunk_func_0033B670(void *guard);
extern SfdFrm *SFMPVF_AllocFrm(SftimHn *hn);
/* The best picture nobody has taken yet, or 0. */
extern SfdFrm *SFMPVF_HoldFrm(SftimHn *hn);
extern SfdFrm *SFMPVF_SearchFrmObj(SftimHn *hn, SfdFrmInf *inf);
extern SfdFrm *SFMPVF_SearchFrmObjFromId(SftimHn *hn, int id);
/* The handle's record of frm, or 0 when frm isn't in the pool. */
extern SfdVfrm *SFMPVF_SearchVfrmData(SftimHn *hn, SfdFrm *frm);
/* The record inf is in. */
extern SfdVfrm *func_00355258(SftimHn *hn, SfdFrmInf *inf);
extern int SFMPVF_IssueFrmId(SftimHn *hn);
extern void SFMPVF_EndDrawFrm(SfdFrm *frm);
extern int sfmpvf_IsChkFirst(SfdFrm *best, SfdFrm *cand);
/* Set up n frames of the pool, each with its buffer. */
extern void sfmpv_InitFrmObj(SfdFrm *frm, char **buf, int n);
extern int sfmpv_InitInf(SftimHn *hn, SfdWork *w);
extern void sfmpv_SetFrmInf(SftimHn *hn, SfdFrm *frm, SfdFrmInf **out);
extern int SFTIM_IsGetFrmTime(SftimHn *hn, SfdFrmInf *inf);
extern int SFMPVP_IsSceMpegUsed(SftimHn *hn);

extern int D_00459730[];        /* picture/extension type by 3-bit code */
extern int D_003EE2F0;          /* delimiter search error count */
extern char D_00459748[0x10];   /* four sequence end codes */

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
extern long long sfmpv_Nfrm2Pts(int count, int rate);
extern long sfmpv_ComplementPts(SftimWork *tim, SfdCmplPts *cmpl, MpvPicAtr *pic,
                                const SfptsItem *item, int newGroup, long *pts);
extern SftimDf D_004596F0;      /* 29.97 */
extern SftimDf D_00459710;      /* 59.94 */
extern long long UTY_MulDivRound64(long long a, long long b, long long c);    /* a * b / c */

extern void SFTIM_Tc2Time(SftimTc *tc, int *time, int *unit);
/* Write the timecode one picture after src into dst, with NTSC drop-frame; dst->fieldA and
 * dst->frameAdd are not written. */
extern void sfmpv_NextTc(SftimTc *src, SftimTc *dst);
/* The audio start PTS as a sample offset at sample rate sfreq, pts * sfreq /
 * 90000, or -1 while it is unset; stores the last PTS and result in D_003EE308
 * and D_003EE310 and never reads them back. */
extern int SFTIM_GetAudioStartSample(SftimWork *tim, int sfreq);
/* Whether the vblank handler should advance tim->takeOffTime. */
extern int sftim_IsVbinStIncre(SftimHn *hn, SftimWork *tim);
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
/* The time code the picture header carries. */
extern void sfmpv_ReadTcode(MpvPicAtr *pic, SftimTc *tc);
/* A frame's times from its time code, and from those its presentation and display times. */
extern void sfmpv_CalcFrmTtu(SftimHn *hn, SfdFrm *ft);
extern void sfmpv_CalcFrmTime(SftimHn *hn, SfdFrm *ft);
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

/* Searches the next len bytes of the video stream for picture start codes, which it counts, and
 * sequence end codes, which flush the video input buffer unless the handle skips them. */
extern void SFMPVP_SearchPsc(SftimHn *hn, Sint8 *buf, int len);
/* Set up the MPEG decoder and the video input buffer of hn's work area. */
extern void func_003563B8(SftimHn *hn);
/* The callbacks it registers with libmpeg. */
extern int mpegError(void *mp, void *cb, SftimHn *hn);
extern int mpegNodata(void *mp, MpegCbData *cb, SftimHn *hn);
extern int func_00356790(int mp, int cb, SftimHn *hn);
extern int func_003567B8(int mp, int cb, SftimHn *hn);
/* Keep hn's decoder object in D_00766C28 (0x356878), and copy it back from there. */
extern sceMpeg D_00766C28;
extern void sfmpvp_SaveMpvp(SftimHn *hn);
extern void sfmpvp_RestoreMpvp(SftimHn *hn);
/* Set b up: nblk 2 KB blocks at base, its DMA tags at tagp, and nent entries at ent. */
extern int viBufCreate(ViBuf *b, unsigned char *base, void *tagp, int nblk, void *ent, int nent);
/* Stop the DMA that feeds b. */
extern int viBufStopDMA(ViBuf *b);
/* Queue b's whole 2 KB blocks for DMA; 0 when b isn't active, else 1. */
extern int viBufAddDMA(ViBuf *b);
/* Empty b and set its DMA tags up again. */
extern int viBufReset(ViBuf *b);
/* The free space of b in its two pieces, each an address and a byte count. */
extern int viBufBeginPut(ViBuf *b, unsigned char **d0, int *n0, unsigned char **d1, int *n1);
/* Copy src and then src2 into the pieces d0 and d1; 0 when they don't fit. */
extern int copy2area(char *d0, int n0, char *d1, int n1, char *src, int len, char *src2, int len2);
/* Count n bytes as written to b. */
extern void viBufEndPut(ViBuf *b, int n);
/* Copy len bytes from src into b and queue them; returns how many fitted. */
extern int sfmpvp_PutVibuf(ViBuf *b, char *src, int len);
/* Round the bytes waiting in b up to whole 2 KB blocks, after adding 4 (0x356318). */
extern void viBufFlush(ViBuf *b);
/* Set up the picture user data area over buf, num buffers of size bytes; a 0 buf, num or size
 * clears it. 0, or the error code when num is below hn->prm.nfrm + 4. */
extern int func_00350528(SftimHn *hn, unsigned char *buf, int num, int size);
/* Clears the picture user data area. */
extern void sfmpv_InitPicUsr(SfdUsrRec *usr);
/* Clears the seek record: no seek object, and its sub-record set to 0, -3, 1. */
extern void SFSEE_InitHn(SfseeRec *see);
/* The movie info as sfply_InitMvInf writes it: twelve words, after clearing 0x40 bytes
 * (0x3585A0). SfdMvInf names only the first nine. */
typedef struct MvInf {
    int f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24, f28, f2c;
} MvInf;
typedef char MvInf_size_check[(sizeof(MvInf) == 0x30) ? 1 : -1];

typedef struct ChBlock {
    char body[0x20];
} ChBlock;
typedef char ChBlock_size_check[(sizeof(ChBlock) == 0x20) ? 1 : -1];

/* The timer-info view sfply_InitTmrInf writes: it clears 0x38 words (0x358698). */
typedef struct ChSet {
    ChBlock ch[5];
    ChBlock master;
    long c0;
    long c8;
    long d0;
    int d8;
    int dc;
} ChSet;
typedef char ChSet_size_check[(sizeof(ChSet) == 0xE0) ? 1 : -1];

typedef struct SfdRange {
    int pos;
    int len;
} SfdRange;
typedef char SfdRange_size_check[(sizeof(SfdRange) == 8) ? 1 : -1];

/* The create-record view SFBUF_InitHn reads (0x34BA88). */
typedef struct SfdRangeHdr {
    int unk0;
    int size;
    SfdRange rng;
    char pad10[0x18];
    int unit;                           /* 0x28 (0x34BAC4) */
} SfdRangeHdr;
typedef char SfdRangeHdr_size_check[(sizeof(SfdRangeHdr) == 0x2C) ? 1 : -1];
typedef char SfdRangeHdr_unit_check[((int)&((SfdRangeHdr *)0)->unit == 0x28) ? 1 : -1];

extern int D_003EE300;                  /* work size of the first handle, 0 before any (0x3583B4) */
extern void SFHDS_InitFhd(void *a0);
extern void sfply_InitMvInf(MvInf *mv);
extern void sfply_InitPlyInf(int *a0);
extern void sfply_InitTmrInf(ChSet *s);
extern void func_0034DD58(SfdErrSlot *slot);
extern void SFTIM_InitHn(SftimHn *hn, SftimWork *tim);
extern void SFTIM_SetTimeFn(SftimHn *hn, SftimTimeFn fn, int kind);
/* The handle's time and its unit, from the clock chosen by condition 15; the clock's result. */
extern int SFTIM_GetNowTime(SftimHn *hn, int *time, int *unit);
/* 1 when the handle's state has a time; else 0, with -1 in *time and 1 in *unit (0035ae18.c). */
extern int SFTIM_ChkRegularTime(SftimHn *hn, int *time, int *unit);
/* 1 while the handle is in state 4, not paused, and errInf.f20 is 0 (00306fc0.c). */
extern int sftim_IsTimeIncre(SftimHn *hn);
extern void SFTIM_InitTcode(SftimTc *tc);
extern void SFTIM_InitTtu(SftimRec *rec, int time);
extern int sftim_GetTimeNone(SftimHn *hn, int *time, int *unit);
extern int sftim_GetTimeVsync(SftimHn *hn, int *time, int *unit);
extern int func_0035AD00(SftimHn *hn, int *time, int *unit);
extern int sftim_GetTimeExtClock(SftimHn *hn, int *time, int *unit);
/* Add a length of time to the vblank clock and to the external clock (0032f068.c, 00322c18.c). */
extern void sftim_AddHnVbIn(SftimHn *hn, int time, int unit);
extern void sftim_AddExtClock(SftimHn *hn, int time, int unit);
/* a * b / c in 64 bits; the largest or smallest int when c is 0 (0036c920.c). */
extern int UTY_MulDiv(int a, int b, int c);
/* Take the next sample total and the rate off the queue; 0 when it is empty (00324108.c). */
extern int SFCON_ReadTotSmplQue(SftimHn *hn, int *smpl, int *hz);
/* How long the stream that has just ended played, from its pictures' time codes or its samples
 * (00325360.c). */
extern int sfmpv_CalcVideoTotTime(SftimHn *hn);
extern int sfmpv_CalcAudioTotTime(SftimHn *hn);
extern void *D_004593D8[];              /* the ADXT audio stage's interface table */
extern int SFBUF_InitHn(void *sfd, void *sfb, SfdRangeHdr *h);
/* a3 is passed by sfply_CreateHn (0x358544) and not read. */
extern int SFTRN_InitHn(SftimHn *hn, void *trn, SfdCrePrm *prm, int a3);
extern int func_003587D0(SftimHn *hn);
extern SftimHn *sfply_CreateHn(SfdCrePrm *prm, int flag);

/* The picture count callbacks (conditions 0x24 and 0x25). */
typedef void (*SfdPicCntFn)(SftimHn *hn, int picType, SfdErr *inf);
extern void SFPLY_AddDecPic(SftimHn *hn, int n, int picType);
extern void SFPLY_AddSkipPic(SftimHn *hn, int n, int picType);

/* The steps of sfmpv_DecodeFrm (0x353928 to 0x353BD4), which decodes one picture from sj. */
extern int sfmpv_DecodeFrm(SftimHn *hn, SjObj *sj);
extern int sfmpv_SetFrmPara(SftimHn *hn, MpvPicAtr *pic, SfdOut *out, SfdFrm **pfrm);
extern void sfmpv_ReadRefErrCnt(SftimHn *hn, SfdWork *work, int *x, int *y);
extern void sfmpv_CopyPicUsrInf(SfdUsrBuf *dst, SfdUsrBuf *src);
extern void sfmpv_SetStartTtu(SftimHn *hn);
extern void sfmpv_SetFrmTime(SftimHn *hn, SfdFrm *ft);
extern void sfmpv_ChangePicUd(SftimHn *hn, SfdFrm *ft, SjObj *sj);
extern int SFMPVP_DecodeFrmSj(struct MpvHandle *dec, SjObj *sj, SfdOut *out, SftimHn *hn);
/* Hand a decoded frame on, as a reference picture or not (0034bfa8.c). */
extern void SFMPVF_RefStbyFrm(SfdFrm *frm);
extern void SFMPVF_StbyFrm(SfdFrm *frm);
extern void func_00355630(SfdFrm *frm);     /* give a frame back: clears its first word */
extern void func_003554F8(void *hn, int a1);
/* The timer, and adding a span of it to a record. long: its callers store or subtract the result
 * as 64 bits with no widening (0x353A10); its own code matches only as int (0035ba58.c). */
extern long func_0035BA58(void);
extern void SFTMR_AddTsum(SfdPrf *prf, long t);

#endif
