/* include/godhand/MpvDec.h - the MPEG video decoder queue slot of a Sofdec handle (CRI libsfd, src/cod/00352f40.c).
 *
 * sfmpv_GetHd hands out the slot. sfmpv_SetMpvHd (0x352F40) stores the handle's
 * start time record and up to 0x200 bytes of the stream into it, then sets busy;
 * sfmpv_ReprocessShc (0x3552D0) copies the record back into the handle and
 * decodes those bytes again. Field names are ours, taken from the matched
 * routines; offsets are exact. A field nobody has named yet stays as unkNNN
 * padding.
 */
#ifndef GODHAND_MPVDEC_H
#define GODHAND_MPVDEC_H

#include "godhand/MpvHandle.h"

#define MPV_WORK_LEN        0x200
#define MPV_ERR_PICATR      0xFF000F1B

typedef struct MpvBlk {
    int w[11];                          /* the start time record, SftimWork.rec[0] in sftim.h */
} MpvBlk;

typedef struct MpvWork {
    char buf[MPV_WORK_LEN];
    int size;                           /* 0x200 */
} MpvWork;

typedef struct MpvDec {
    int busy;                           /* 0x00 set once the slot is filled */
    int rate;                           /* 0x04 */
    int on;                             /* 0x08 */
    MpvBlk blk;                         /* 0x0C */
    MpvWork work;                       /* 0x38 */
} MpvDec;

typedef struct MpvSub {
    char pad0[0x3C];
    MpvBlk blk;                         /* 0x3C, hn + 0xD6C */
} MpvSub;

typedef struct MpvHn {
    char pad0[0xD30];
    MpvSub sub;                         /* 0xD30 */
} MpvHn;

/* What MPV_DecodePicAtr takes: the work area and its used length. */
typedef struct MpvPicSrc {
    MpvWork *work;
    int size;
} MpvPicSrc;

extern MpvDec *sfmpv_GetHd(MpvHn *hn);
extern int MPV_DecodePicAtr(MpvHandle *hn, MpvPicSrc *src, int *out);
extern int SFLIB_SetErr(MpvHn *hn, int code);
/* Restores hn's start time record from its busy decoder slot and decodes the picture attributes
 * again from the stream bytes saved there, with *mpv. *done is 1 after a successful decode, else 0.
 * Returns 0, or SFLIB_SetErr's code when the decode fails. */
extern int sfmpv_ReprocessShc(MpvHn *hn, MpvHandle **mpv, int *done);

#endif
