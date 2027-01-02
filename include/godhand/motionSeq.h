/* include/godhand/motionSeq.h - the key records of a motion's sequence data.
 *
 * SEQ_DATA_HEADER_1 (cObjBase.h) points at four key blocks: speed, sound,
 * flag and effect keys. Motion_seq_ctr reads each key through its
 * Motion_seq_read* call, which returns a zero record unless the block's kind
 * byte is 1. Field names are guesses from what Motion_seq_ctr does with them.
 */
#ifndef GODHAND_MOTIONSEQ_H
#define GODHAND_MOTIONSEQ_H

/* A speed key: motionRate is rate between frames start and end. */
typedef struct SpdData {
    unsigned short start;               /* 0x0 */
    unsigned short end;                 /* 0x2 */
    float rate;                         /* 0x4 */
} SpdData;                              /* 0x8, returned in $v0 */

/* A sound key, started when the motion reaches frame start. */
#define MOTIONSE_SKIPPABLE 0x01         /* MotionSeData.flags: wait while seqSkip is set */

typedef struct MotionSeData {
    unsigned short start;               /* 0x0 */
    unsigned short id;                  /* 0x2 sound id */
    unsigned short rand;                /* 0x4 random range added to id, 0 for none */
    unsigned char flags;                /* 0x6 MOTIONSE_* */
    unsigned char unk7;
    unsigned char bank;                 /* 0x8 bits 4..5 add 0x100 steps to id */
    unsigned char unk9[3];
} MotionSeData;                         /* 0xC */

/* A flag key: flags are ORed into seqFlags while the frame is in [start, end]. */
typedef struct MotionQuad {
    unsigned short start;               /* 0x0 */
    unsigned short end;                 /* 0x2 */
    unsigned short flags;               /* 0x4 */
    unsigned short unk6;
} MotionQuad;                           /* 0x8, returned in $v0 */

/* An effect key, copied into a free seqEffect slot at frame start. */
typedef struct MotionEffectData {
    int handle;                         /* 0x0 */
    unsigned short start;               /* 0x4 */
    unsigned char unk6;
    unsigned char kind;                 /* 0x7 */
    unsigned char id;                   /* 0x8 */
    unsigned char part;                 /* 0x9 */
    unsigned char flags;                /* 0xA */
    unsigned char unkB;
} MotionEffectData;                     /* 0xC */

SpdData Motion_seq_readSpdData(void *data, unsigned char kind);
MotionSeData Motion_seq_readSeData(const void *src, unsigned char valid);
MotionQuad Motion_seq_readQuadData(void *data, unsigned char kind);
MotionEffectData Motion_seq_readEffectData(const void *src, unsigned char valid);

/* Runs the keys of self's sequence data for this frame (002c7fd0.cc). */
struct cGameObj;
struct SEQ_DATA_HEADER_1;
void Motion_seq_ctr(struct cGameObj *self, struct SEQ_DATA_HEADER_1 *seq);

extern char D_0044C400[];               /* "pl00", the player's kindName */
extern char D_0044C408[];               /* "cEm00", an enemy's kindName */

#endif
