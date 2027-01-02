/* include/godhand/RecTrack.h - a keyframe track cursor over a packed record.
 *
 * The cursor holds the kind of the record (1, 3 or 5), the position of the
 * current key in the blob, the key times that bracket the sampled time, and
 * the four floats of the cubic blend. RecDecode_readHeader fills it from a
 * record header; QuantBox_decodeBounds reads the key values once the cursor moved.
 *
 * Offsets are exact. A field nobody has named yet stays as unkNN padding.
 */
#ifndef GODHAND_RECTRACK_H
#define GODHAND_RECTRACK_H

#define RECTRACK_KIND_BYTES   1         /* keys are 4 bytes apart */
#define RECTRACK_KIND_SHORTS  3         /* 8 bytes apart */
#define RECTRACK_KIND_SHORTS2 5         /* 16 bytes apart */

typedef struct RecTrack {
    unsigned char kind;                 /* 0x00 0 when the track is empty */
    char unk01[3];
    char *src;                          /* 0x04 */
    char *cur;                          /* 0x08 current key */
    unsigned short t0;                  /* 0x0C key time at or before the sample */
    unsigned short t1;                  /* 0x0E next key time */
    float v0;                           /* 0x10 value at t0 */
    float v1;                           /* 0x14 value at t1 */
    float tanIn;                        /* 0x18 */
    float tanOut;                       /* 0x1C */
} RecTrack;

/* The record header the cursor is set up from. */
typedef struct RecHdr {
    unsigned int hdr;                   /* 0x00 bits 12..15 kind, bits 16..31 entry count */
    int dataOff;                        /* 0x04 */
    union {
        int off;                        /* 0x08 kinds 1, 3 and 5: data offset from the blob */
        float value;                    /* 0x08 any other kind: the constant value */
    } u;
} RecHdr;

/* Fill the cursor from the record header in (001599b0.c). */
void RecDecode_readHeader(RecTrack *out, char *blob, RecHdr *in);
/* Read the values at the cursor's key (00159da0.c). */
void QuantBox_decodeBounds(RecTrack *self);
/* The track's value at time t (00159ad0.c). */
float func_00159AD0(RecTrack *self, char *blob, RecHdr *in, float t);

#endif
