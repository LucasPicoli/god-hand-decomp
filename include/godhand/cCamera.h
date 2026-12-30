/* include/godhand/cCamera.h - cCamera, the base camera object.
 *
 * A cCamera holds seven 4x4 matrices at 0x000..0x1BF, the target, eye and
 * rotation vectors at 0x200..0x230, two vibration channels at 0x254 and the
 * vtable at 0x35C. The constructor zeroes the vectors and calls reset;
 * reset aims the camera from its default eye at its default target and
 * clears the vibration. move runs the vtable's step, then stepVib, then
 * update. cPlCamera and the other camera classes build on this record.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CCAMERA_H
#define GODHAND_CCAMERA_H

#include "godhand/cOmBase.h"

#define CAMERA_MTX_NUM   7
#define CAMERA_VIB_NUM   2

/* One screen-shake channel: it runs while count is non-zero, shrinking amp
 * by decay and advancing the phase by speed each frame. */
typedef struct cCamVib {
    float amp;                          /* 0x00 */
    float speed;                        /* 0x04 phase step per frame */
    float decay;                        /* 0x08 amp multiplier per frame */
    float phase;                        /* 0x0C angle, kept in range by Adjust_theta */
    unsigned char count;                /* 0x10 frames left */
    char unk11[3];
} cCamVib;                              /* 0x14 */

/* The camera method table: a g++ delta and function pointer at 0x10 and
 * 0x14 that move calls first. */
typedef struct cCamVt {
    char unk00[0x10];
    short moveDelta;                    /* 0x10 */
    short pad12;
    void (*move)(int self);             /* 0x14 */
} cCamVt;

struct cCamera {
    float mtx[CAMERA_MTX_NUM][16];      /* 0x000 */
    int unk1C0;                         /* 0x1C0 cleared by reset */
    char unk1C4[0x3C];
    cVec target;                        /* 0x200 the point the camera looks at */
    cVec eye;                           /* 0x210 the camera's position */
    cVec rot;                           /* 0x220 angles from target to eye */
    char unk230[0x10];
    cVec up;                            /* 0x240 */
    float fov;                          /* 0x250 */
    cCamVib vib[CAMERA_VIB_NUM];        /* 0x254 */
    char unk27C[0x35C - 0x27C];
    cCamVt *vt;                         /* 0x35C */
};

/* The type is only ever written `struct cCamera`: the constructor function has the same name. */

extern float Adjust_theta(float angle);
/* Adjust_theta on *theta. Our guess: with the assignment written out, func_0013AD90 has 5 words
 * other than retail's (of 379), the store at 0x13B124 moving down. */
static __inline__ void wrapThetaInPlace(float *theta)
{
    *theta = Adjust_theta(*theta);
}
/* The signed yaw step from cur toward the XZ direction from -> to, at most max. */
float Turn_dest(const float *from, float cur, const float *to, float max);
/* The yaw and pitch steps from (curYaw, curPitch) toward from -> to, at most maxYaw and
 * maxPitch. */
void Turn_dest_Y(const float *from, float curYaw, float curPitch, const float *to,
                 float maxYaw, float maxPitch, float *outYaw, float *outPitch);
/* The signed step from now toward dest: at most spd, the shorter way round. */
float Turn_dest_dir(float now, float dest, float spd);

/* cCamera_reset, then clear 0x1C0. */
void func_00139090(char *self);

#endif
