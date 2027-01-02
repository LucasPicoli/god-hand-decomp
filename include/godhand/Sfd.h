/* include/godhand/Sfd.h - Sofdec movie player records.
 *
 * A Sofdec handle (SftimHn, sftim.h) keeps its track table at 0x1310, one 0x74-byte SfdTrack per
 * track number. A track that is set up has a nonzero `ready` word. Names are
 * ours; unnamed fields stay as unkNN padding.
 */
#ifndef GODHAND_SFD_H
#define GODHAND_SFD_H

#include "godhand/criSjIf.h"
#include "godhand/MpvDelim.h"
#include "godhand/sfpts.h"

#define SFD_ERR_TRACK_NOT_READY  0xFF000401  /* error raised for a track that is not set up */
#define SFD_TRIF_IDLE_CALL       0xB         /* track-interface call made on a track that is not set up */

/* What a supply is: 0 the ring buffer sfbuf_CreateSj makes, 1 MwsfdHn.sub1E0's, 2 a joint the
 * caller gave (mwply_StartSj). The names, and that this is an enum, are our guess. */
typedef enum SupKind { SUP_KIND_RING, SUP_KIND_1, SUP_KIND_USER } SupKind;

/* A supply record. sfbuf_CreateSj (0x34BCC0) fills one: f0 = 0, the SJ object from func_003395A0,
 * the ring buffer and its size, the extra size, f14 = 0. */
typedef struct SupInfo {
    SupKind f0;                         /* 0x00 */
    SjObj *sj;                          /* 0x04 the SJ object */
    unsigned int buf;                   /* 0x08 address of the ring buffer (0x359564) */
    int size;                           /* 0x0C its bytes, without the extra ones (0x359558) */
    int extra;                          /* 0x10 */
    int f14;                            /* 0x14 */
} SupInfo;
typedef char SupInfo_size_check[(sizeof(SupInfo) == 0x18) ? 1 : -1];

/* The ring buffer part of a track, from 0x10: the SFBUF_* calls take its address
 * (SFBUF_AddRtotSj, SFBUF_GetWTot, SFBUF_SetUoch). */
typedef struct SfdBufCh {
    SupInfo sup;                        /* 0x00 copied in by sfbuf_SetSupSj (0x34C190-0x34C1C0) */
    Sint8 *conti[2];                    /* 0x18 the continuity record (sfbuf_ResetConti) */
    int wtot;                           /* 0x20 bytes written, or negative when not counted */
    int rtotSj;                         /* 0x24 bytes read, or negative when not counted */
    SfptsQue ptsQue;                    /* 0x28 time stamps of the data in the buffer */
} SfdBufCh;
typedef char SfdBufCh_size_check[(sizeof(SfdBufCh) == 0x3C) ? 1 : -1];

/* A track; a buffer that isn't connected has stage 9. */
typedef struct SfdTrack {
    int kind;                           /* 0x00 what the buffer is, 2 to 5 (sfbuf_InitBufData) */
    int ready;                          /* 0x04 nonzero once the track is set up */
    char unk08[0x10 - 0x08];
    SfdBufCh buf;                       /* 0x10 */
    int type;                           /* 0x4C the stage that writes it, selects the interface */
    int rdType;                         /* 0x50 the stage that reads it (sftrn_ConnBufTrn) */
    char unk54[0x74 - 0x54];
} SfdTrack;
typedef char SfdTrack_size_check[(sizeof(SfdTrack) == 0x74) ? 1 : -1];

/* The audio time stamp callback's record, in the handle at 0x12E0 (0x358DC0-0x358DC8). The function
 * at D_003EE2FC gets its address, and the time stamp and length of the data that sfmps_CopyDstBuft
 * copies to channel 2 (0x34F2DC). The one at D_003EE2F8 gets that of a copy (0x358DD4). */
typedef struct SfdUsrCb {
    int fn;
    int a1;
    int a2;
} SfdUsrCb;

/* The free or filled part of a track's ring buffer, as two runs, because it may wrap: ptr1 and len1
 * are the part after the wrap. Each run is an SjChunk's two words (0x34C344 to 0x34C360), so the
 * pointers have its type; sfmpv_GoDdelim reads the bytes signed (0x35458C). func_0034C2D0 zeroes
 * the words up to 0x18 (0x34C30C), so the record is at least 0x1C bytes. The word at 0x1C isn't
 * proven: 0x20 is the room the record has on sfmps_CopyDstBuft's stack (0x34F20C, 0x34F2A4). */
typedef struct SfdRbSpan {
    Sint8 *ptr0;                        /* 0x00 */
    int len0;                           /* 0x04 */
    Sint8 *ptr1;                        /* 0x08 */
    int len1;                           /* 0x0C */
    /* 0x10 a pointer: its zero is stored after the load of the int at 0x34C314, as ptr1's is, and
     * the ints' before it */
    void *unk10;
    int tag;                            /* 0x14 */
    int unk18;
    int unk1C;
} SfdRbSpan;
typedef char SfdRbSpan_size_check[(sizeof(SfdRbSpan) == 0x20) ? 1 : -1];

/* An error slot: D_003EE25C, for calls made without a handle, and SftimHn.errSlot (0x34DDA0,
 * 0x34DDB4). SFD_SetErrFn fills fn and obj; func_0034DD58 clears the five words. */
typedef struct SfdErrSlot {
    void (*fn)(void *obj, int code);    /* 0x00 */
    void *obj;                          /* 0x04 */
    int code;                           /* 0x08 the first code reported */
    int f0C;                            /* 0x0C */
    int f10;                            /* 0x10 */
} SfdErrSlot;
typedef char SfdErrSlot_size_check[(sizeof(SfdErrSlot) == 0x14) ? 1 : -1];
extern SfdErrSlot D_003EE25C;           /* the system block's, D_003EE0C0 + 0x19C */

struct SftimHn;

/* The ring buffer of track ch: func_0034C2D0 (0x34C2B0) and sfbuf_RingAddSub (0x34C388) with a last
 * argument of 0. tag isn't read: 0x34F354 passes it, and 0x34C37C puts 0 in its register. */
/* What track ch has in lane (SJ_LANE_FREE or SJ_LANE_FULL), in span; 0. */
extern int func_0034C2D0(struct SftimHn *hn, int ch, SfdRbSpan *span, int lane);
extern int func_0034C2A0(struct SftimHn *hn, int ch, SfdRbSpan *span);
extern int func_0034C378(struct SftimHn *hn, int ch, int len, int tag);
/* Keep code in the slot if it holds none yet, and report a nonzero code to the slot's callback. */
extern void sflib_SetErrSub(SfdErrSlot *slot, int code);
/* Pass len bytes of track ch to its supply object in mode and count them; 0, or SFLIB_SetErr's code
 * when the object takes less twice. */
extern int sfbuf_RingAddSub(struct SftimHn *hn, int ch, int len, int mode);
/* Nonzero when condition 0x31 is set; the system one also when 0x38 is, the video one when 0x39
 * is. */
extern int SFCON_IsEndcodeSkip(void *h);
extern int SFCON_IsSystemEndcodeSkip(void *h);
extern int SFCON_IsVideoEndcodeSkip(void *h);
/* func_00350528, or error 0xFF000185 when the handle check fails. */
extern int SFD_SetPicUsrBuf(struct SftimHn *hn, unsigned char *buf, int num, int size);
/* Nonzero for a B picture (ptype 3) or P picture (ptype 2) that the MPV check finds empty, and
 * counts it. 0 for other types and, without checking, while condition 7 is set. */
extern int sfmpv_IsEmptyBpic(struct SftimHn *hn, int ptype, SjChunk *ck);
/* Search r for a delimiter whose MPV_CheckDelim bits are in mask: its address, or 0.
 * *found gets its bits, 0 when none. found stays int *: the function is still assembly, and
 * 00350d08.c, 00350f48.c and 00354478.c pass it int locals. */
extern Sint8 *sfmpv_SearchDelim(SfdRbSpan *r, int mask, int *found);
/* The same searched from the end. */
extern Sint8 *sfmpv_BsearchDelim(SfdRbSpan *r, int mask, MpvDelim *found);
/* The bytes of r before p, 0 when p isn't in r. */
extern int sfmpv_CalcDistance(SfdRbSpan *r, Sint8 *p);
/* 1 when the delimiter at ptr leaves nothing safe to refresh from. */
extern int sfmpv_NeedSafeDlmRefresh(SfdRbSpan *rb, int flags, Sint8 *ptr);

#endif
