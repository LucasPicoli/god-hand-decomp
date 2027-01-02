/* include/godhand/mwsfd.h - Sofdec (MWSFD) handle views used by the cygnus code at 0x347008..
 *
 * Field names are ours; offsets are exact. The SFX side stores its converted
 * values as an enum and the decoder side keeps three pointer-typed words.
 */
#ifndef GODHAND_MWSFD_H
#define GODHAND_MWSFD_H

#include "godhand/sftim.h"
#include "godhand/criSj.h"

/* Frame info as the decoder hands it over (at 0x88 of the handle). */
typedef struct MwsfdFrmInf {
    unsigned int fmtA;          /* 0x00 */
    unsigned int fmtB;          /* 0x04 */
    void *w08;
    void *w0C;
    void *w10;
    unsigned int flagA;         /* 0x14 */
    unsigned int flagB;         /* 0x18 */
} MwsfdFrmInf;

/* Most buffers func_00344568 records on one handle. */
#define MWSFD_BUF_NUM   0x20

/* The creation parameters func_00343340 builds a handle from. */
typedef struct MwsfdCrePrm {
    int ftype;                  /* 0x00 file type: 1, 2 or 3 */
    int size;                   /* 0x04 sizes the stream buffers: size / 8 bytes each */
    int w;                      /* 0x08 frame width */
    int h;                      /* 0x0C frame height */
    int nfrm;                   /* 0x10 frame buffers */
    int nstm;                   /* 0x14 streams, at least 1 is assumed */
    int unk18[2];               /* 0x18 */
    int unk20;                  /* 0x20 0 or 0x101: the tag joint is used (MWSFTAG_IsUseAinfSj) */
    int fmt;                    /* 0x24 buffer format, as mwsfcre_ConvBufFmtFromMwsfd takes it */
} MwsfdCrePrm;
typedef char MwsfdCrePrm_chk_fmt[((int)&((MwsfdCrePrm *)0)->fmt == 0x24) ? 1 : -1];

/* One of the handle's two stream slots (0x20 bytes). */
typedef struct MwsfdSlot {
    int flag;                   /* 0x00 1 = open */
    int id;                     /* 0x04 */
    int opened;                 /* 0x08 */
    int base;                   /* 0x0C */
    int limit;                  /* 0x10 */
    SjObj *sj;                  /* 0x14 */
    char *buf;                  /* 0x18 */
    int made;                   /* 0x1C */
} MwsfdSlot;

/* The handle's record of one stream of the movie: what its SUD data says. */
typedef struct SudStmEnt {
    int state;                  /* 0x00 1 once filled */
    int unk04;
    int type;                   /* 0x08 what MWSFD_IsColAdjFile returns */
    int totalFrm;               /* 0x0C frames (MWSFD_GetTotalFrmNum) */
    int ccs;                    /* 0x10 the fx type (MWSFD_GetFxType), 0x11 until filled */
} SudStmEnt;
typedef char SudStmEnt_size_check[(sizeof(SudStmEnt) == 0x14) ? 1 : -1];

#define MWSFD_SUD_NUM   8

/* The handle's own memory pool (mwsfcre_OrgMalloc). */
typedef struct MwsfdPool {
    int on;                     /* 0x00 nonzero: func_00344568 takes buffers from it */
    unsigned int size;          /* 0x04 */
    unsigned int cur;           /* 0x08 next free address */
    unsigned int used;          /* 0x0C */
} MwsfdPool;

typedef struct MwsfdHn {
    int used;                   /* 0x000 */
    int stat;                   /* 0x004 */
    MwsfdCrePrm prm;            /* 0x008 what it was created with */
    char unk30[0x3C - 0x30];
    SftimHn *sfd;               /* 0x03C the SFD handle */
    void *stm;                  /* 0x040 the MWSTM stream reading a file or range */
    char unk44[4];
    void *lsc;                  /* 0x048 the LSC object queueing the files (LSC_OBJ, lsc.h) */
    int compoReq;               /* 0x04C compo mode asked for, 0 for none (0x346D08) */
    int compoMode;              /* 0x050 the one in use */
    char unk54[0x5C - 0x54];
    int reqSvrBdr;              /* 0x05C MWSFD_SetReqSvrBdrHn */
    int forceSvrBdr;            /* 0x060 */
    char unk64[0x70 - 0x64];
    signed char concat;         /* 0x070 the stream link switch (mwPlyLinkStm, 0x347EA0) */
    signed char stopReq;        /* 0x071 */
    signed char pause;          /* 0x072 */
    char unk73;
    int nreq;                   /* 0x074 read requests queued */
    int hdrSize;                /* 0x078 */
    char unk7C[0x84 - 0x7C];
    int unk84;                  /* 0x084 */
    MwsfdFrmInf frm;            /* 0x088 */
    char unkA4[0xA8 - 0xA4];
    void *sfx;                  /* 0x0A8 the SFX handle (SFX_SetTagInf, 0x3475F0) */
    void *compoWork;            /* 0x0AC its work area (mwsfcre_MallocCompoWork) */
    int compoWorkSize;          /* 0x0B0 */
    int unkB4;                  /* 0x0B4 */
    int stmNo;                  /* 0x0B8 the last frame's stream; its record is sud[stmNo % 8] */
    int unkBC;                  /* 0x0BC */
    SudStmEnt sud[MWSFD_SUD_NUM];   /* 0x0C0 by stream number, modulo 8 */
    char unk160[0x17C - 0x160];
    SjObj *tagSj;               /* 0x17C the joint the tag data arrives on, 0 if none */
    void *tagBuf;               /* 0x180 the buffer tagSj is made on */
    int tagBufSize;             /* 0x184 */
    SjChunk usr;                /* 0x188 user buffer the AINF tag is copied to, data 0 if none */
    int ainfNo;                 /* 0x190 the frame word the tag was last read at, -1 at first */
    SjTagRec ainf;              /* 0x194 the AINF tag found in tagSj */
    char unk1A0[0x1A4 - 0x1A0];
    char *fname;                /* 0x1A4 the file-name buffer (MWSFPLY_RecordFname) */
    int fnameSize;              /* 0x1A8 longest name it holds */
    int startReq;               /* 0x1AC 1 while a start from dir, ofst and nsct is asked for */
    int dir;                    /* 0x1B0 the range ADXF_GetFnameRangeEx found: its directory, */
    int ofst;                   /* 0x1B4 first sector */
    int nsct;                   /* 0x1B8 and sector count */
    SjObj *playSj;              /* 0x1BC the joint being played (mwply_StartSj) */
    SjObj *inputSj;             /* 0x1C0 the handle's own input joint (mwPlyGetInputSj) */
    void *stmBuf;               /* 0x1C4 stream buffer */
    int stmBufSize;             /* 0x1C8 stream buffer size less stmExtra */
    int stmExtra;               /* 0x1CC SjRbf.extra of the ring buffer: 0x800 or D_003EC7CC */
    /* 0x1D0 to 0x1DC: the supply record's kind, buffer, size and extra size for a joint that is
     * neither of the two below (MWSFCRE_SetSupplySj) */
    int sjKind;                 /* a SupKind, read as an int (0x343044) */
    unsigned int sjBuf;
    int sjSize;
    int sjExtra;
    SjObj *sub1E0;              /* 0x1E0 a joint the handle destroys with itself */
    unsigned int sub1E0Buf;     /* 0x1E4 its buffer (0x343020) */
    int sub1E0Size;             /* 0x1E8 and its size (0x343018) */
    MwsfdPool pool;             /* 0x1EC */
    char unk1FC[0x200 - 0x1FC];
    int nbuf;                   /* 0x200 buffers out: func_00344568 adds, MWSFD_Free subtracts */
    void *buf[MWSFD_BUF_NUM];   /* 0x204 */
    MwsfdSlot slot[2];          /* 0x284 */
    char unk2C4[0x2CC - 0x2C4];
    int unk2CC;                 /* 0x2CC */
    void *kg;                   /* 0x2D0 the MWSKG_Create handle */
    int latch;                  /* 0x2D4 status, set once */
    /* The looped play mwPlyExecInfiniteLoopHandle (0x347F20) keeps going. */
    int unk2D8;                 /* 0x2D8 0: nothing is done */
    int lpOn;                   /* 0x2DC 1 from a looped start to the stop */
    int lpRestart;              /* 0x2E0 1 while RestartSingleLoop starts the file again */
    unsigned int lpMode;        /* 0x2E4 the start to repeat: 1 file name, 2 AFS file, 3 range */
    int lpStat;                 /* 0x2E8 1 started, 2 playing, 3 release due, 4 released */
    int lpPatid;                /* 0x2EC the AFS file's partition */
    int lpFid;                  /* 0x2F0 and number */
    int lpOfst;                 /* 0x2F4 the range's first sector */
    int lpNsct;                 /* 0x2F8 and sector count */
    int lpTime;                 /* 0x2FC play time the loop is released at, -1 until known */
    int lpCount;                /* 0x300 restarts */
} MwsfdHn;

/* Offsets of the fields named here and of the first field after each named range. */
typedef char MwsfdHn_chk_sfd[((int)&((MwsfdHn *)0)->sfd == 0x3C) ? 1 : -1];
typedef char MwsfdHn_chk_concat[((int)&((MwsfdHn *)0)->concat == 0x70) ? 1 : -1];
typedef char MwsfdHn_chk_sud[((int)&((MwsfdHn *)0)->sud == 0xC0) ? 1 : -1];
typedef char MwsfdHn_chk_tagSj[((int)&((MwsfdHn *)0)->tagSj == 0x17C) ? 1 : -1];
typedef char MwsfdHn_chk_usr[((int)&((MwsfdHn *)0)->usr == 0x188) ? 1 : -1];
typedef char MwsfdHn_chk_ainf[((int)&((MwsfdHn *)0)->ainf == 0x194) ? 1 : -1];
typedef char MwsfdHn_chk_fname[((int)&((MwsfdHn *)0)->fname == 0x1A4) ? 1 : -1];
typedef char MwsfdHn_chk_fnameSize[((int)&((MwsfdHn *)0)->fnameSize == 0x1A8) ? 1 : -1];
typedef char MwsfdHn_chk_inputSj[((int)&((MwsfdHn *)0)->inputSj == 0x1C0) ? 1 : -1];
typedef char MwsfdHn_chk_stmBuf[((int)&((MwsfdHn *)0)->stmBuf == 0x1C4) ? 1 : -1];
typedef char MwsfdHn_chk_stmBufSize[((int)&((MwsfdHn *)0)->stmBufSize == 0x1C8) ? 1 : -1];
typedef char MwsfdHn_chk_stmExtra[((int)&((MwsfdHn *)0)->stmExtra == 0x1CC) ? 1 : -1];
typedef char MwsfdHn_chk_sub1E0[((int)&((MwsfdHn *)0)->sub1E0 == 0x1E0) ? 1 : -1];
typedef char MwsfdHn_chk_pool[((int)&((MwsfdHn *)0)->pool == 0x1EC) ? 1 : -1];
typedef char MwsfdHn_chk_nbuf[((int)&((MwsfdHn *)0)->nbuf == 0x200) ? 1 : -1];
typedef char MwsfdHn_chk_buf[((int)&((MwsfdHn *)0)->buf == 0x204) ? 1 : -1];
typedef char MwsfdHn_chk_slot[((int)&((MwsfdHn *)0)->slot == 0x284) ? 1 : -1];
typedef char MwsfdHn_chk_kg[((int)&((MwsfdHn *)0)->kg == 0x2D0) ? 1 : -1];
typedef char MwsfdHn_chk_lpMode[((int)&((MwsfdHn *)0)->lpMode == 0x2E4) ? 1 : -1];
typedef char MwsfdHn_size_check[(sizeof(MwsfdHn) == 0x304) ? 1 : -1];

/* Report an error: fmt and its arguments, as vsprintf writes them (0x348BE0). */
extern void MWSFSVM_Error(const char *fmt, ...);
extern int SFBUF_GetPrepFlg(SftimHn *hn, int ch);
extern void SFBUF_SetPrepFlg(SftimHn *hn, int ch, int arg);
/* The ring buffer part of the input channel's track, hn->track[hn->ch.sj].buf. */
extern SfdBufCh *sfmps_GetSupSj(SftimHn *hn);
extern int SFBUF_GetWTot(SftimHn *hn, int ch);
/* 1 once channel 0's write total reaches the prepare size, else 0. ch isn't read. */
extern int sfmps_IsPrepEnd(SftimHn *hn, int ch);

/* The buffer format for an MWSFD format: 0 and 2 give 2, 1 gives 1, 3 gives 3; any
 * other is an error and gives 3. */
extern int mwsfcre_ConvBufFmtFromMwsfd(int fmt);
/* Allocate size bytes for hn, from its own pool when hn->pool is set, and
 * record the buffer; 0 when MWSFD_BUF_NUM are out, size is negative or the
 * allocation fails. */
extern void *func_00344568(MwsfdHn *hn, int size);
/* Fill tab with prm->nfrm frame buffers, from D_00758A38 when D_003EC7D0 is set
 * or func_00344568 otherwise; -1 when D_003EC7D0 is set but below nfrm + 2, or a
 * buffer is missing or too small. */
extern int mwsfcre_MallocTab(MwsfdHn *hn, MwsfdCrePrm *prm, void **tab);

/* The player calls. 1 when mw is a handle in use, else 0. */
extern int GetField0OrZero_346828(MwsfdHn *mw);
extern int MWSFLIB_SetErrCode(int err);
extern int Forward345250_344F18(MwsfdHn *mw);
extern int MWSFD_GetTotalFrmNum(MwsfdHn *mw);
extern int MWSFD_IsColAdjFile(MwsfdHn *mw, int no);
extern int MWSFD_GetFxType(MwsfdHn *mw, int no);
struct MwsfPlayRec;                     /* mwsfPlay.h */
extern int mwPlyGetStat(MwsfdHn *mw);
extern void mwPlyStartAfs(MwsfdHn *mw, int patid, int fid);
extern void mwPlySetOutVol(MwsfdHn *mw, int vol);
/* Get the next frame into inf; 1 when there is one (003447a8.c). */
extern int func_003447A8(MwsfdHn *mw, int *size, struct MwsfPlayRec *inf);
/* Give frame no back to the player (00344e88.c). */
extern int mwPlyRelFrm(MwsfdHn *mw, int no);
/* Stop the player (0032ef00.c). */
extern int func_00345EE0(MwsfdHn *mw);
extern void func_00345F48(MwsfdHn *mw, int sw);
/* MWSFSFX_SetOutBufSize with a last argument of 0. */
extern int Forward347218_3471F0(MwsfdHn *mw, int pitch, int h);
/* Convert the frame frm into dst through the handle's SFX. */
extern void func_003498E8(MwsfdHn *mw, struct MwsfPlayRec *frm, void *dst);
/* func_00349988 with the frame's a0C and a10 as the size. */
extern int Forward349988_349960(MwsfdHn *mw, struct MwsfPlayRec *frm, void *dst);
extern int func_003468B8(MwsfdHn *mw);
extern void func_00346968(MwsfdHn *mw, int *time, int *tunit);
extern void MWSFPLY_RecordFname(MwsfdHn *mw, const char *fname);
extern void mwPlyStartFnameLp(MwsfdHn *mw, char *fname);
extern void mwPlyStartAfsLp(MwsfdHn *mw, int patid, int fid);
extern void mwPlyStartFnameRangeLp(MwsfdHn *mw, char *fname, int ofst, int nsct);
extern void mwPlyEntryFname(MwsfdHn *mw, char *fname);
extern void MwsfdHn_forwardStmRequest(MwsfdHn *mw, char *fname, int ofst, int nsct);
extern void mwPlySetSeamlessLp(MwsfdHn *mw, int on);
extern void mwPlyStartSeamless(MwsfdHn *mw);
extern void CheckReleasLpTiming(MwsfdHn *mw);
/* Set the handle's stream link switch (SFD concat play); an invalid handle is only reported. */
extern void mwPlyLinkStm(MwsfdHn *mw, int on);
extern void MWSST_SetLnkSw(MwsfdSlot *slot, int on);
extern int Obj0000_Call_0035A128_Field_3C(MwsfdHn *mw, int id, int *out);
/* Record the AINF tag of mw->tagSj in mw->ainf: set and empty when tagSj has
 * no data or no tag; else copied to mw->usr when it has a buffer (then tagSj is
 * drained and reset), or in place (then the user SJ is cleared). */
extern void mwsftag_GetAinfFromSj(MwsfdHn *mw);
/* Hand mw's SFD handle tagSj as user SJ 2; 0, or -1 when SFD refuses. */
extern int MWSFTAG_SetAinfSj(MwsfdHn *mw);
/* Clear user SJ 2 of mw's SFD handle; 0, or -1 when SFD refuses. */
extern int MWSFTAG_ClearUsrSj(MwsfdHn *mw);
/* When mw has a tag joint, record its AINF tag, then the SFX info from it. */
extern void MWSFTAG_UpdateTagInf(MwsfdHn *mw);
extern void mwsftag_GetSFXinfFromAinf(MwsfdHn *mw);
/* 1 when mw was created for file type 2. */
extern int func_003472D8(MwsfdHn *mw);

/* The work sizes mwPlyCalcWorkSfd adds up: the stream buffers', the frame buffers' and three
 * others, whose sum func_00342E50 returns, and func_00342E80's file-name buffer. */
extern void mwsfcre_CalcWorkStmBuf(MwsfdCrePrm *prm, int *sbuf, int *abuf, int *vbuf, int *wk1,
                                   int *wk2, int *wk3);
/* The picture size prm asks for, and the size it is shown at: half of it, the width rounded up to a
 * multiple of 32. */
extern void mwsfcre_CalcFrmRes(MwsfdCrePrm *prm, int *w, int *h, int *dispW, int *dispH);
extern void mwsfcre_CalcWorkFrmBuf(MwsfdCrePrm *prm, int *frm0, int *frm1);
extern int func_00342E50(MwsfdCrePrm *prm, int *size0, int *size1, int *size2);
extern int func_00342E80(void);
/* Gives mw->playSj to the SFD handle as its supply. */
extern void MWSFCRE_SetSupplySj(MwsfdHn *mw);

/* The SFD calls it makes. */
extern int SFD_SetSupplySj(SftimHn *hn, SupInfo *q);
extern int SFD_SetConcatPlay(SftimHn *hn);
extern int SFD_GetTime(SftimHn *hn, int *time, int *tunit);
extern int SFD_GetHnStat(SftimHn *hn);
/* Condition id of hn, or of the defaults when hn is 0. */
extern int SFD_SetCond(SftimHn *hn, int id, int val);
extern int SFD_GetCond(SftimHn *hn, int id, int *out);
extern int SFD_GetFps(SftimHn *hn, int *out);
/* Set sj and a3 as user SJ idx of the SFD handle; 0, or SFLIB_SetErr's
 * answer to the error. */
extern int SFD_SetUsrSj(SftimHn *hn, int idx, SjObj *sj, int a3);

#endif
