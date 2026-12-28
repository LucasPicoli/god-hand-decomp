/* include/godhand/Sfd.h - Sofdec movie player records.
 *
 * A Sofdec handle keeps its track table at 0x1310, one 0x74-byte SfdTrack per
 * track number. A track that is set up has a nonzero `ready` word. Names are
 * ours; unnamed fields stay as unkNN padding.
 */
#ifndef GODHAND_SFD_H
#define GODHAND_SFD_H

#include "godhand/sfpts.h"

#define SFD_ERR_TRACK_NOT_READY  0xFF000401  /* error raised for a track that is not set up */
#define SFD_TRIF_IDLE_CALL       0xB         /* track-interface call made on a track that is not set up */

/* The ring buffer part of a track, from 0x10: the SFBUF_* calls take its address
 * (SFBUF_AddRtotSj, SFBUF_GetWTot, SFBUF_SetUoch). */
typedef struct SfdBufCh {
    int unk00;                          /* 0x00 */
    void *obj;                          /* 0x04 the track's object */
    unsigned int ringBase;              /* 0x08 the ring buffer (0x359564) */
    int ringSize;                       /* 0x0C its bytes (0x359558) */
    char unk10[0x24 - 0x10];
    int rtotSj;                         /* 0x24 bytes read, or negative when not counted */
    SfptsQue ptsQue;                    /* 0x28 time stamps of the data in the buffer */
} SfdBufCh;
typedef char SfdBufCh_size_check[(sizeof(SfdBufCh) == 0x3C) ? 1 : -1];

typedef struct SfdTrack {
    int unk00;                          /* 0x00 */
    int ready;                          /* 0x04 nonzero once the track is set up */
    char unk08[0x10 - 0x08];
    SfdBufCh buf;                       /* 0x10 */
    int type;                           /* 0x4C track type, selects the track interface */
    char unk50[0x74 - 0x50];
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
 * are the part after the wrap. func_0034C2D0 zeroes the words up to 0x18 (0x34C30C), so the record
 * is at least 0x1C bytes. The word at 0x1C isn't proven: 0x20 is the room the record has on
 * sfmps_CopyDstBuft's stack (0x34F20C, 0x34F2A4). */
typedef struct SfdRbSpan {
    char *ptr0;                         /* 0x00 */
    int len0;                           /* 0x04 */
    char *ptr1;                         /* 0x08 */
    int len1;                           /* 0x0C */
    int unk10;
    int tag;                            /* 0x14 */
    int unk18;
    int unk1C;
} SfdRbSpan;
typedef char SfdRbSpan_size_check[(sizeof(SfdRbSpan) == 0x20) ? 1 : -1];

typedef struct SfdHandle {
    char unk0000[0x1310];
    SfdTrack track[1];                  /* 0x1310 indexed by track number */
} SfdHandle;

struct SftimHn;

/* The ring buffer of track ch: func_0034C2D0 (0x34C2B0) and sfbuf_RingAddSub (0x34C388) with a last
 * argument of 0. tag isn't read: 0x34F354 passes it, and 0x34C37C puts 0 in its register. */
extern int func_0034C2A0(struct SftimHn *hn, int ch, SfdRbSpan *span);
extern int func_0034C378(struct SftimHn *hn, int ch, int len, int tag);

#endif
