/* include/godhand/CurveKey.h - keyed Hermite curve track (0x159xxx).
 *
 * A track is an array of 16-byte keys. Each key holds a time and three
 * floats: the value, and the two tangents the cubic blend reads. A track is
 * found through a header record that holds the key count and the byte offset
 * of the first key from the base pointer the caller passes.
 */
#ifndef GODHAND_CURVEKEY_H
#define GODHAND_CURVEKEY_H

typedef struct CurveKey {
    unsigned short time;                /* 0x0 key time, compared as a float */
    unsigned short pad02;
    float value;                        /* 0x4 */
    float tanIn;                        /* 0x8 */
    float tanOut;                       /* 0xC */
} CurveKey;                             /* 0x10 */

/* A key of the 12-byte kind, whose tangents are fixed point, 0x1000 = 1 (0x2AC5B0). */
typedef struct HermiteKey {
    float value;                        /* 0x0 */
    short tanIn;                        /* 0x4 */
    short tanOut;                       /* 0x6 */
    short time;                         /* 0x8 */
    char unk0A[2];
} HermiteKey;                           /* 0xC */

typedef char HermiteKey_chk_size[sizeof(HermiteKey) == 0xC ? 1 : -1];

typedef struct CurveTrack {
    char unk00[2];
    unsigned short count;               /* 0x2 number of keys */
    char unk04[4];
    int keyOfs;                         /* 0x8 byte offset of the first key from the base */
} CurveTrack;

/* The Catmull-Rom curve through p0 to p3, at t between p1 and p2 (001a4430.c). */
float ESLib_ESCatMullRom(float t, float p0, float p1, float p2, float p3);

typedef char CurveKey_chk_size[sizeof(CurveKey) == 0x10 ? 1 : -1];

#endif
