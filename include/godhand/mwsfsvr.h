/* include/godhand/mwsfsvr.h - the Sofdec server work area (CRI libmwsfd, src/cod/00344*..0034a*).
 *
 * GetD003EC7E0_3452B0 returns the one 0x1890-byte work area. Field names are
 * ours, taken from the matched accessors; offsets are exact. A field nobody
 * has named yet stays as unkNNN padding.
 */
#ifndef GODHAND_MWSFSVR_H
#define GODHAND_MWSFSVR_H

#include "godhand/mwsfd.h"
#include "godhand/newlibString.h"

#define MWSFSVR_WORK_SIZE   0x1890
#define MWSFSVR_DEF_FPS     59.94f
#define MWSFSVR_HN_NUM      8

/* The decode server setting (MWSFSVR_GetDecSvrFromIprm returns it); 0 is mwsflib_InitLibWork's
 * default. An enum: retail loads it before the int stores (0x345538). */
typedef enum SfdDecSvr {
    SFD_DEC_SVR_IDLE = 0
} SfdDecSvr;

/* Frame timing as the caller hands it over; the default is NTSC video. */
typedef struct MwsfsvrTiming {
    float fps;                          /* 0x00 frames per second */
    int num;                            /* 0x04 */
    int latency;                        /* 0x08 vsyncs; mwPlyInitSfdFx takes 2 off, not below 0 */
    SfdDecSvr decSvr;                   /* 0x0C */
} MwsfsvrTiming;

/* mwPlyInitSfdFx's parameters. */
typedef struct SfdInitPrm {
    MwsfsvrTiming time;                 /* 0x00 frame timing, 59.94 per second by default */
    int f10;                            /* 0x10 */
    int f14;
    int f18;
    int f1C;
} SfdInitPrm;

typedef struct MwsfsvrWork {
    char unk00[4];
    MwsfsvrTiming time;                 /* 0x04 */
    char unk14[0x24 - 0x14];
    int reqSvrBdr;                      /* 0x24 (MWSFD_GetReqSvrBdrLib) */
    void *(*alloc)(void *obj, int n);   /* 0x28 mwPlySetMallocFn */
    void (*freep)(void *obj, void *p);  /* 0x2C */
    void *obj;                          /* 0x30 */
    char unk34[4];
    int active;                         /* 0x38 */
    int unk3C;                          /* 0x3C */
    void (*decTopFn)(int arg);          /* 0x40 */
    int decTopArg;                      /* 0x44 */
    void (*decEndFn)(int arg);          /* 0x48 */
    int decEndArg;                      /* 0x4C */
    void (*restFn)(int arg);            /* 0x50 */
    int restArg;                        /* 0x54 */
    int svrFlg;                         /* 0x58 */
    int unk5C;                          /* 0x5C */
    char unk60[0x6C - 0x60];
    MwsfdHn hn[MWSFSVR_HN_NUM];         /* 0x6C */
    int flg;                            /* 0x188C */
} MwsfsvrWork;                          /* 0x1890 */
typedef char MwsfsvrWork_chk_hn[((int)&((MwsfsvrWork *)0)->hn == 0x6C) ? 1 : -1];
typedef char MwsfsvrWork_size_check[(sizeof(MwsfsvrWork) == MWSFSVR_WORK_SIZE) ? 1 : -1];

extern MwsfsvrWork *GetD003EC7E0_3452B0(void);
extern void MWSFSVR_SetMwsfdSvrFlg(int flg);
extern int MWSFD_GetProhibitServer(void);
extern int MWSFD_GetReqSvrBdrLib(void);
/* Set the flag at flg; 1 when it was free. */
extern int Forward33BF18_348BC8(void *flg);
/* Run one server pass for the handle hn. */
extern int Forward349590_349578(void *hn);
extern int SFD_IsSvrWait(void);
/* Clear the work area and take the frame timing from prm, or the defaults when prm is 0. */
extern void mwsflib_InitLibWork(MwsfsvrTiming *prm);

#endif
