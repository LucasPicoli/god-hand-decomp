/* include/godhand/mwsfHn.h - MWSF (Sofdec middleware) play handle and SUD stream table
 * (cygnus code at 0x344F18..0x348610).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_MWSFHN_H
#define GODHAND_MWSFHN_H

#include "godhand/criSj.h"

typedef struct MwsfHn {
    int unk00;
    int stat;                   /* 0x04 */
    char unk08[0x3C - 0x08];
    void *sfd;                  /* 0x3C */
    char unk40[0x70 - 0x40];
    char concat;                /* 0x70 */
    char concatSave;            /* 0x71 */
    char unk72[0x17C - 0x72];
    SjObj *tagSj;               /* 0x17C the joint the tag data arrives on, 0 if none */
    void *tagBuf;               /* 0x180 the buffer tagSj is made on */
    int tagBufSize;             /* 0x184 */
    SjChunk usr;                /* 0x188 user buffer the AINF tag is copied to, data 0 if none */
    int unk190;                 /* 0x190 */
    SjTagRec ainf;              /* 0x194 the AINF tag found in tagSj */
    char unk1A0[0x1A4 - 0x1A0];
    int fname;                  /* 0x1A4 the file-name buffer; int, as mwPlyStartFnameLp takes it */
    char unk1A8[0x284 - 0x1A8];
    char sub284[0x2A4 - 0x284]; /* 0x284 */
    char sub2A4[0x2D8 - 0x2A4]; /* 0x2A4 */
    int f2D8;                   /* 0x2D8 */
    int f2DC;                   /* 0x2DC */
    int busy;                   /* 0x2E0 */
    unsigned int mode;          /* 0x2E4 */
    int f2E8;                   /* 0x2E8 */
    int f2EC;                   /* 0x2EC */
    int f2F0;                   /* 0x2F0 */
    int f2F4;                   /* 0x2F4 */
    int f2F8;                   /* 0x2F8 */
    int f2FC;                   /* 0x2FC */
    int count;                  /* 0x300 */
} MwsfHn;

typedef char MwsfHn_chk_tagSj[((int)&((MwsfHn *)0)->tagSj == 0x17C) ? 1 : -1];
typedef char MwsfHn_chk_tagBufSize[((int)&((MwsfHn *)0)->tagBufSize == 0x184) ? 1 : -1];
typedef char MwsfHn_chk_usr[((int)&((MwsfHn *)0)->usr == 0x188) ? 1 : -1];
typedef char MwsfHn_chk_ainf[((int)&((MwsfHn *)0)->ainf == 0x194) ? 1 : -1];
typedef char MwsfHn_chk_fname[((int)&((MwsfHn *)0)->fname == 0x1A4) ? 1 : -1];
typedef char MwsfHn_size_check[(sizeof(MwsfHn) == 0x304) ? 1 : -1];

typedef struct SudStmEnt {
    int state;
    int unk04;
    int type;
    int unk0C;
    int ccs;
} SudStmEnt;

typedef struct SudStmTbl {
    char pad00[0xC0];
    SudStmEnt ent[8];           /* 0xC0 */
} SudStmTbl;

extern int GetField0OrZero_346828(MwsfHn *mw);
extern void MWSFSVM_Error(const char *fmt, ...);
extern int MWSFLIB_SetErrCode(int err);
extern int Forward345250_344F18(MwsfHn *mw);
extern int mwPlyGetStat(MwsfHn *mw);
extern int func_003468B8(MwsfHn *mw);
extern void func_00346968(MwsfHn *mw, int *time, int *tunit);
extern void mwPlyStartFnameLp(MwsfHn *mw, int a1);
extern void mwPlyStartAfsLp(MwsfHn *mw, int a1, int a2);
extern void mwPlyStartFnameRangeLp(MwsfHn *mw, int a1, int a2, int a3);
extern void CheckReleasLpTiming(MwsfHn *mw);
extern void MWSST_SetLnkSw(void *sub, int on);
extern int Obj0000_Call_0035A128_Field_3C(MwsfHn *mw, int id, int *out);
/* Record the AINF tag of mw->tagSj in mw->ainf: set and empty when tagSj has
 * no data or no tag; else copied to mw->usr when it has a buffer (then tagSj is
 * drained and reset), or in place (then the user SJ is cleared). */
extern void mwsftag_GetAinfFromSj(MwsfHn *mw);
/* Hand mw's SFD handle tagSj as user SJ 2; 0, or -1 when SFD refuses. */
extern int MWSFTAG_SetAinfSj(MwsfHn *mw);
/* Clear user SJ 2 of mw's SFD handle; 0, or -1 when SFD refuses. */
extern int MWSFTAG_ClearUsrSj(MwsfHn *mw);
/* When mw has a tag joint, record its AINF tag, then the SFX info from it. */
extern void MWSFTAG_UpdateTagInf(MwsfHn *mw);
/* 1 when word 0x08 of a0 is 2. */
extern int func_003472D8(void *a0);

extern int SFD_SetConcatPlay(void *sfd);
extern int SFD_GetTime(void *sfd, int *time, int *tunit);
extern int SFD_GetHnStat(void *sfd);
extern int SFD_GetFps(void *sfd, int *out);
/* Set sj and a3 as user SJ idx of the SFD handle a0; 0, or func_0034DD70's
 * answer to the error. */
extern int SFD_SetUsrSj(char *a0, int idx, SjObj *sj, int a3);

#endif /* GODHAND_MWSFHN_H */
