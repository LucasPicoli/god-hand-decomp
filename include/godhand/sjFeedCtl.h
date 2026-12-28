/* include/godhand/sjFeedCtl.h - the feed state machine of a Sofdec stream joint pair (cygnus code at 0x3BA148).
 *
 * A feed reads from the `in` joint (data waiting) and writes into the `out` joint.
 * State 1 starts, 2 runs and copies one block per call, 3 means the source is
 * drained and 4 means an error stopped it. Each call at state 2 takes a 6-byte
 * header chunk from `in`, checks it, and passes one SJFEED_BLOCK block to `out`.
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_SJFEEDCTL_H
#define GODHAND_SJFEEDCTL_H

#include "godhand/criSj.h"

#define SJFEED_BLOCK        0x1800
#define SJFEED_HDR_LEN      6
#define SJFEED_BIG          0x7FFFFFFF
#define SJFEED_IEC_HDR_LEN  8       /* src bytes before the frame data */

#define SJFEED_START        1
#define SJFEED_RUN          2
#define SJFEED_DRAINED      3
#define SJFEED_ERROR        4

/* SjFeedCtl.syncOrder: the byte order of the frame's sync word. */
#define SJFEED_SYNC_0B77    1       /* src is byte-swapped before it is written (0x3BA30C) */
#define SJFEED_SYNC_770B    2

typedef struct SjFeedCtl {
    char unk00[4];
    int state;                          /* 0x04 SJFEED_* */
    char *src;                          /* 0x08 the block the feed copies out */
    int srcLen;                         /* 0x0C bytes in src */
    SjObj *in;                          /* 0x10 joint with the data waiting */
    SjObj *out;                         /* 0x14 joint the blocks go to */
    char unk18[4];
    int pos;                            /* 0x1C bytes passed so far */
    int sent;                           /* 0x20 bytes written to out */
    int final;                          /* 0x24 1: the source has ended */
    int syncOrder;                      /* 0x28 SJFEED_SYNC_*, set by func_003BA3D8 */
    int sampleRate;                     /* 0x2C Hz */
    int bitRate;                        /* 0x30 bits a second */
    int step;                           /* 0x34 bytes per block: one AC-3 frame */
    int bsmod;                          /* 0x38 AC-3 bit stream mode, set by func_003BA4F8 */
} SjFeedCtl;                            /* 0x3C (0x3B9F84) */

typedef char SjFeedCtl_chk_size[(sizeof(SjFeedCtl) == 0x3C) ? 1 : -1];
typedef char SjFeedCtl_chk_syncOrder[((int)&((SjFeedCtl *)0)->syncOrder == 0x28) ? 1 : -1];
typedef char SjFeedCtl_chk_sampleRate[((int)&((SjFeedCtl *)0)->sampleRate == 0x2C) ? 1 : -1];
typedef char SjFeedCtl_chk_bitRate[((int)&((SjFeedCtl *)0)->bitRate == 0x30) ? 1 : -1];
typedef char SjFeedCtl_chk_step[((int)&((SjFeedCtl *)0)->step == 0x34) ? 1 : -1];
typedef char SjFeedCtl_chk_bsmod[((int)&((SjFeedCtl *)0)->bsmod == 0x38) ? 1 : -1];

/* Read the AC-3 frame header at hdr into feed's syncOrder, sampleRate, bitRate and step. 0, or -1
 * after an error message when the sync word, the sample-rate code or the frame-size code is bad. */
extern int func_003BA3D8(SjFeedCtl *feed, unsigned char *hdr);
/* Read byte 5 of the frame, or byte 4 when its sync word is 77 0B: the low three bits go to feed's
 * bsmod. hdr is the frame plus 4. 0, or -1 after an error message when the top five bits, the
 * stream's version, are 9 or more. */
extern int func_003BA4F8(SjFeedCtl *feed, unsigned char *hdr);
/* Copy step bytes of the in joint into src after its IEC header; 0, or -1 when the joint is short. */
extern int func_003BA5A0(SjFeedCtl *feed);
/* Copy the SJFEED_BLOCK bytes at src into the out joint; 0, or -1 when it has no room for them. */
extern int SjFeed_writeAll(SjFeedCtl *feed);

#endif
