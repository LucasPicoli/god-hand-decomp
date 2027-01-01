/* include/godhand/adxPly.h - the ADXT handle (cygnus code at 0x329490..).
 *
 * Sixteen handles of 0xC8 bytes at D_003C7420. adxt_Create (0x329490)
 * hands out the first one whose `used` byte is 0 and clears all 0xC8 bytes;
 * the destroy call (0x3298F0) hands back everything the handle owns and
 * clears it again. The handle owns an ADXSJD decoder, a stream, an RNA
 * output, up to two channels of stream joints in three banks, an input
 * joint, an amp and an LSC object.
 *
 * Field names are ours, except those shared with recvx-decomp and 3s-decomp (such as
 * maxnch, svrfreq and lpflg); offsets are exact.
 */
#ifndef GODHAND_ADXPLY_H
#define GODHAND_ADXPLY_H

#include "godhand/criSj.h"
#include "godhand/adxsjd.h"
#include "godhand/ADXStm.h"

struct RnaObj;      /* ps2rna.h */
struct LSC_OBJ;     /* lsc.h */

#define ADXPLY_SIZE     0xC8
#define ADXPLY_CH_MAX   2       /* channels per joint bank */

#define ADXPLY_USED     1       /* used: the handle is allocated */

/* AdxPly.stat */
#define ADXT_STAT_DECINFO   1       /* waiting for the stream header */
#define ADXT_STAT_PREP      2       /* filling the output before it plays */
#define ADXT_STAT_PLAYING   3
#define ADXT_STAT_DECEND    4
#define ADXT_STAT_PLAYEND   5
#define ADXT_STAT_ERROR     6       /* 0x32BC3C, 0x32C9DC, 0x32CEEC */

/* AdxPly.pmode, what the handle plays from */
#define ADXT_PMODE_FNAME    0       /* a named file range (0x32BD2C) */
#define ADXT_PMODE_AFS      1       /* a file of an AFS partition (0x32BC68) */
#define ADXT_PMODE_MEM      2       /* memory (0x32BF38) */
#define ADXT_PMODE_SJ       3       /* a stream joint of the caller's (0x329DD0) */

/* The amplitude reader of a handle (ADXAMP). */
typedef struct AdxAmp {
    signed char used;                   /* 0x00 */
    signed char stat;                   /* 0x01 2 once ADXAMP_Start is done, 0 when stopped */
    signed char maxnch;                 /* 0x02 */
    char unk03;
    SjObj *sji[2];                      /* 0x04 */
    SjObj *sjo[2];                      /* 0x0C */
    int unk14[2];                       /* 0x14 one per channel */
    int unk1C;
    int sfreq;                          /* 0x20 */
    int unk24;
    int unk28;
    int unk2C;                          /* 0x2C */
} AdxAmp;
typedef char AdxAmp_size_check[sizeof(AdxAmp) == 0x30 ? 1 : -1];

typedef struct AdxPly {
    signed char used;                   /* 0x00 0 when the handle is free */
    signed char stat;                   /* 0x01 ADXT_STAT_* */
    signed char pmode;                  /* 0x02 ADXT_PMODE_* */
    signed char maxnch;                 /* 0x03 most channels it plays (0x32C6C0) */
    AdxSjd *sjd;                        /* 0x04 decoder, released by ADXSJD_Destroy */
    ADXStm *stm;                        /* 0x08 stream */
    void *rna;                          /* 0x0C RNA output, an RnaObj; adxt_Destroy releases it */
    SjObj *sjf;                         /* 0x10 the input joint the stream fills */
    SjObj *sji;                         /* 0x14 the joint it plays from: sjf, or the caller's */
    SjObj *sjo[ADXPLY_CH_MAX];          /* 0x18 the decoder's output joints */
    char *ibuf;                         /* 0x20 sjf's buffer */
    int ibuflen;                        /* 0x24 */
    int ibufxlen;                       /* 0x28 */
    short *obuf;                        /* 0x2C the output joints' buffers */
    int obufsize;                       /* 0x30 samples per channel */
    int obufdist;                       /* 0x34 samples from one channel's buffer to the next */
    int svrfreq;                        /* 0x38 server calls per second */
    short maxsct;                       /* 0x3C sectors the input buffer holds */
    short minsct;                       /* 0x3E 85 percent of maxsct */
    short outvol;                       /* 0x40 */
    short outpan[ADXPLY_CH_MAX];        /* 0x42 -128: by the channel count */
    short outBalance;                   /* 0x46 -15 to 15 */
    int flush;                          /* 0x48 most samples decoded at a time */
    int unk4C;                          /* 0x4C */
    int lpRest;                         /* 0x50 bytes from the loop's end to the next sector */
    int trp;                            /* 0x54 */
    int wpos;                           /* 0x58 */
    int mofst;                          /* 0x5C */
    short ercode;                       /* 0x60 -1 after a read error */
    char unk62[2];
    int edecpos;                        /* 0x64 */
    short edeccnt;                      /* 0x68 */
    short eshrtcnt;                     /* 0x6A */
    signed char lpflg;                  /* 0x6C 1 while the handle loops */
    signed char autorcvr;               /* 0x6D */
    char unk6E[0x70 - 0x6E];
    char busy;                          /* 0x70 */
    char unk71;                         /* 0x71 */
    signed char pause;                  /* 0x72 set by adxt_Pause; holds the vsync clock */
    char unk73;
    AdxAmp *amp;                        /* 0x74 */
    SjObj *sjiB[ADXPLY_CH_MAX];         /* 0x78 second joint bank */
    SjObj *sjiC[ADXPLY_CH_MAX];         /* 0x80 third joint bank */
    int ofs;                            /* 0x88 added to every time */
    int lpEndSct;                       /* 0x8C sectors up to the loop's end */
    int trapSmpl;                       /* 0x90 samples up to the next trap */
    struct LSC_OBJ *lsc;                /* 0x94 the file ranges to play in turn (lsc.h) */
    char lnksw;                         /* 0x98 set by adxt_SetLnkSw */
    char unk99[0x9C - 0x99];
    unsigned int baseCount;             /* 0x9C the sample count at baseVsync */
    int baseVsync;                      /* 0xA0 the vsync count at baseCount */
    int base;                           /* 0xA4 added to the sample-clock time */
    int sub;                            /* 0xA8 */
    signed char startReq;               /* 0xAC 1: open the stream on the file below */
    signed char useDef;                 /* 0xAD 1: add the file's default volume and pan */
    char unkAE[0xB0 - 0xAE];
    char *fnameBuf;                     /* 0xB0 the buffer fname is copied into, after ibuf */
    char *fname;                        /* 0xB4 */
    void *dir;                          /* 0xB8 as ADXStm.dir */
    int fileOfst;                       /* 0xBC first sector of the range */
    int fileNsct;                       /* 0xC0 its size in sectors */
    int lpPos;                          /* 0xC4 where to stop once looping ends, 0 for none */
} AdxPly;                               /* 0xC8 */

typedef char AdxPly_size_check[sizeof(AdxPly) == ADXPLY_SIZE ? 1 : -1];

#define ADXPLY_NUM      16
extern AdxPly D_003C7420[ADXPLY_NUM];

/* Takes a free handle and carves its buffers from the size bytes at work; 0 on a bad argument, when
 * none is free or when a part can't be made. Create3D attaches a Pro Logic II encoder too. The
 * other two do the same inside the lock pair. */
extern AdxPly *adxt_Create(int maxnch, char *work, int size);
extern AdxPly *adxt_Create3D(char *work, int size);
extern AdxPly *func_00329438(int maxnch, char *work, int size);
extern AdxPly *func_003297A8(char *work, int size);
/* Gives back everything the handle owns and clears it. */
extern void adxt_Destroy(AdxPly *adxt);
extern void ADXT_Destroy(AdxPly *adxt);
/* Stop the handle; the second leaves the LSC running. */
extern void adxt_Stop(AdxPly *adxt);
extern void adxt_StopWithoutLsc(AdxPly *adxt);
/* Resets the outputs and starts decoding from joint sj. */
extern void adxt_start_sj(AdxPly *adxt, SjObj *sj);
extern void adxt_SetLnkSw(AdxPly *adxt, int sw);
extern void func_0032AB20(AdxPly *adxt, int sw);        /* useDef */
extern void adxt_SetOutVol(AdxPly *adxt, int vol);
extern int adxt_GetOutPan(AdxPly *adxt, int ch);
extern void adxt_SetOutPan(AdxPly *adxt, int ch, int pan);
extern void adxt_SetOutBalance(AdxPly *adxt, int pan);
extern int func_0032A9C0(AdxPly *adxt);                 /* outBalance */

/* One server step of a handle. */
extern void adxt_ExecHndl(AdxPly *adxt);
/* The step of ADXT_STAT_PLAYEND, which does nothing, and the checks every server step ends with. */
extern void func_0032CE98(AdxPly *adxt);
extern void ADXT_ExecRdCompChk(AdxPly *adxt);
extern void ADXT_ExecRdErrChk(AdxPly *adxt);
/* The end-of-stream, loop trap and no-loop trap callbacks, and the output pan. */
extern void adxt_eos_entry(char *self);
extern void adxt_trap_entry_lps(char *self);
extern void adxt_nlp_trap_entry(void *adxt);
extern int adxt_set_outpan(void *adxt);
/* Called with each stream's format once its header is decoded, when set. */
extern void (*D_003D145C)(AdxPly *adxt, int sfreq, int nch, int nsmpl);
/* The handle's time, from the sample clock: count and count units per second. */
extern void adxt_GetTimeSfreq2(AdxPly *adxt, int *pos, int *rate);
/* The same on the vsync clock, when that clock is in use. */
extern void adxt_GetTime(AdxPly *adxt, int *ncount, int *tscale);
/* Samples waiting in output channel ch. */
extern int adxt_GetNumSmplObuf(AdxPly *adxt, int ch);
/* Attach a Pro Logic II encoder or an AC3 decoder to a handle, in the a2 bytes at a1. */
extern void ADXT_AttachDolbyProLogicII(AdxPly *adxt, int a1, int a2);
extern void func_003B9998(AdxPly *adxt, int a1, int a2);
/* Sets the position of the Pro Logic II encoder of a handle with two channels. */
extern void ADXT_SetOutPos(AdxPly *adxt, int x, int y);
/* Calls on a handle, each inside the lock pair: its state (ADXT_STAT_*), channel count, stop,
 * output volume and link switch. */
extern int GuardedCall_00329FD0_329F98(AdxPly *adxt);   /* ADXT_GetStat in CRI's library */
extern int func_0032A5B8(AdxPly *adxt);                 /* ADXT_GetNumChan */
extern void ADXT_Stop(AdxPly *adxt);
extern void ADXT_SetOutVol(AdxPly *adxt, int vol);
extern void ADXT_SetLnkSw(AdxPly *adxt, int sw);
/* Pause (1) or go on (0), and the same without the lock pair. */
extern void func_0032B300(AdxPly *adxt, int sw);        /* ADXT_Pause */
extern void adxt_Pause(AdxPly *adxt, int sw);
/* Starts the handle on data from joint sj. */
extern void func_00329D38(AdxPly *adxt, SjObj *sj);
/* Opens the handle's stream on nsct sectors from ofst of a file and starts it. */
extern void adxt_start_stm(AdxPly *adxt, char *fname, void *dir, int ofst, int nsct);
/* Both do nothing (jr $ra); adxt_stat_decinfo passes these arguments (0x32C914, 0x32C938). */
extern void func_0032B490(AdxPly *adxt, int *whole, int *rest);
extern void func_0032B488(AdxPly *adxt, int whole, int rest);
/* Sets the word at 0x20 of a handle's amp. */
extern void func_0033C238(AdxAmp *amp, int sfreq);
/* Start an amp, stop it, and clear it. */
extern void ADXAMP_Start(AdxAmp *amp);
extern void func_0033C228(AdxAmp *amp);
extern void ADXAMP_Destroy(AdxAmp *amp);
/* Count one resynchronisation of the vsync clock (D_003D1428). */
extern int Obj0000_PostInc_D_003D1428_32A148(void);

/* 1 when data begins with an ADX header, whose size goes to hdrsize. */
extern int ADXT_IsHeader(unsigned short *data, int len, int *hdrsize);

#endif
