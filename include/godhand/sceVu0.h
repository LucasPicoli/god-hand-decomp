/* include/godhand/sceVu0.h - libvu0 matrix calls shared across the game code.
 *
 * Vectors are 16 bytes (x, y, z, w) and matrices 4x4 floats, both 16-byte
 * aligned: the SDK's sceVu0FVECTOR and sceVu0FMATRIX.
 */
#ifndef GODHAND_SCEVU0_H
#define GODHAND_SCEVU0_H

#include "godhand/cOmBase.h"
#include "godhand/vu0.h"

/* The SDK's libvu0 types. */
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

/* v0 = v1 / q. */
extern void sceVu0DivVector(void *v0, void *v1, float q);

/* v0 = m0 * v1 (v0 may be v1). */
extern void sceVu0ApplyMatrix(void *v0, const void *m0, const void *v1);

/* v0 = the screen position of v1 through m0, in 12.4 fixed point (0030ab48.c). */
void sceVu0RotTransPers(void *v0, void *m0, void *v1, int mode);
/* v0 = v1 in 28.4 fixed point (0030a570.c). */
void sceVu0FTOI4Vector(void *v0, void *v1);

/* out = a + b (all four components). */
void sceVu0AddVector(void *out, void *a, void *b);
/* out = in * s in x, y and z; w copied. */
void sceVu0ScaleVectorXYZ(void *out, void *in, float s);
/* a0 = a1 - a2 (all four components). */
void sceVu0SubVector(void *a0, void *a1, void *a2);
/* a0 = a1 x a2 in x, y and z; w cleared. */
void sceVu0OuterProduct(void *a0, void *a1, void *a2);
/* The dot product of a0 and a1 in x, y and z (0030a348.c). */
float sceVu0InnerProduct(void *a0, void *a1);
/* out = the matrix that turns the z axis onto dir, rolled by roll and placed
 * at pos (0015af30.c). */
void func_0015AF30(float out[4][4], float *dir, float *pos, float roll);
/* a0 = a1 * s (all four components). */
void sceVu0ScaleVector(void *a0, void *a1, float s);
/* a0 = a1 scaled to length 1 in x, y and z; w zeroed. */
void sceVu0Normalize(void *a0, void *a1);
/* m = the identity matrix. */
void sceVu0UnitMatrix(void *m);
/* out = the view matrix of a camera at p looking along zd with up yd. */
void sceVu0CameraMatrix(void *out, void *p, void *zd, void *yd);
/* dst = the matrix src (sceVu0CopyMatrix). */
void func_0030A548(void *dst, const void *src);
/* v0 = v1 (all four components). */
void sceVu0CopyVector(void *v0, void *v1);
/* m0 = m1 turned by ry about the y axis. */
void sceVu0RotMatrixY(void *m0, void *m1, float ry);
/* dst = src turned by ang[0], ang[1] and ang[2] (0030a870.c). */
void sceVu0RotMatrix(void *dst, void *src, const float *ang);
/* m0 = m1 turned by rx; sceVu0RotMatrix applies rot[0] with it (0x30A870). */
void func_0030A700(void *m0, void *m1, float rx);
/* m0 = the inverse of the rigid-body matrix m1. */
void sceVu0InversMatrix(void *m0, void *m1);

/* v = m * v, in place. */
static __inline__ void cVec_applyMatrix(cVec *v, void *m) {
    sceVu0ApplyMatrix(v, m, v);
}

/* Zero all four components, stored in place. */
static __inline__ void cVec_zero(cVec *v) {
    VU0_SQC2_VF0_MEM(v, 0);
}

/* Length of v (x, y, z). */
extern float Tramp_001F7DF8_00101E28(void *v);

/* *out = v scaled to length 1, or zero when v has no length. */
static __inline__ void cVec_unitOf(cVec *out, cVec *v)
{
    float len;
    float inv;

    VU0_SQC2_VF0_MEM(out, 0);
    len = Tramp_001F7DF8_00101E28(v);
    if (len > 0.0f) {
        inv = 1.0f / len;
        out->x = v->x * inv;
        out->y = v->y * inv;
        out->z = v->z * inv;
        out->w = v->w;
    }
}

#endif /* GODHAND_SCEVU0_H */
