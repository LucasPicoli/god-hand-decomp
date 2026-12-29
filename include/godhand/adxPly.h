/* include/godhand/adxPly.h - the ADXT handle (cygnus code at 0x329490..).
 *
 * Sixteen handles of 0xC8 bytes at D_003C7420. adxt_Create (0x329490)
 * hands out the first one whose `used` byte is 0 and clears all 0xC8 bytes;
 * the destroy call (0x3298F0) hands back everything the handle owns and
 * clears it again. The handle owns an ADXSJD decoder, a stream, an RNA
 * output, up to two channels of stream joints in three banks, one main
 * joint, an amp and one helper object.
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

typedef struct AdxPly {
    signed char used;                   /* 0x00 0 when the handle is free */
    signed char stat;                   /* 0x01 ADXT_STAT_* */
    signed char pmode;                  /* 0x02 ADXT_PMODE_* */
    signed char maxnch;                 /* 0x03 most channels it plays (0x32C6C0) */
    AdxSjd *sjd;                        /* 0x04 decoder, released by ADXSJD_Destroy */
    ADXStm *stm;                        /* 0x08 stream */
    struct RnaObj *rna;                 /* 0x0C RNA output, released by the tramp chain */
    SjObj *sjo;                         /* 0x10 main joint */
    char unk14[4];
    SjObj *sjiA[ADXPLY_CH_MAX];         /* 0x18 first joint bank, the decoder output */
    char unk20[0x38 - 0x20];
    int svrfreq;                        /* 0x38 server calls per second */
    char unk3C[0x40 - 0x3C];
    short outvol;                       /* 0x40 */
    char unk42[0x48 - 0x42];
    int flush;                          /* 0x48 most samples decoded at a time */
    char unk4C[0x50 - 0x4C];
    int lpRest;                         /* 0x50 bytes from the loop's end to the next sector */
    char unk54[0x60 - 0x54];
    short ercode;                       /* 0x60 -1 after a read error */
    char unk62[0x6C - 0x62];
    signed char lpflg;                  /* 0x6C 1 while the handle loops */
    char unk6D[0x70 - 0x6D];
    char busy;                          /* 0x70 */
    char unk71;                         /* 0x71 */
    signed char pause;                  /* 0x72 set by adxt_Pause; holds the vsync clock */
    char unk73;
    void *amp;                          /* 0x74 */
    SjObj *sjiB[ADXPLY_CH_MAX];         /* 0x78 second joint bank */
    SjObj *sjiC[ADXPLY_CH_MAX];         /* 0x80 third joint bank */
    int ofs;                            /* 0x88 added to every time */
    int lpEndSct;                       /* 0x8C sectors up to the loop's end */
    int trapSmpl;                       /* 0x90 samples up to the next trap */
    void *rsv94;                        /* 0x94 */
    char unk98[0x9C - 0x98];
    unsigned int baseCount;             /* 0x9C the sample count at baseVsync */
    int baseVsync;                      /* 0xA0 the vsync count at baseCount */
    int base;                           /* 0xA4 added to the sample-clock time */
    int sub;                            /* 0xA8 */
    signed char startReq;               /* 0xAC 1: open the stream on the file below */
    char unkAD[0xB4 - 0xAD];
    char *fname;                        /* 0xB4 */
    void *dir;                          /* 0xB8 as ADXStm.dir */
    int fileOfst;                       /* 0xBC first sector of the range */
    int fileNsct;                       /* 0xC0 its size in sectors */
    int lpPos;                          /* 0xC4 where to stop once looping ends, 0 for none */
} AdxPly;                               /* 0xC8 */

typedef char AdxPly_size_check[sizeof(AdxPly) == ADXPLY_SIZE ? 1 : -1];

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
extern void func_0033C238(void *amp, int sfreq);
/* Count one resynchronisation of the vsync clock (D_003D1428). */
extern int Obj0000_PostInc_D_003D1428_32A148(void);

#endif
