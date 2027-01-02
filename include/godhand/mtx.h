/* include/godhand/mtx.h - 4x4 matrix helpers.
 *
 * A matrix is 16 floats, row-major: rows 0 to 2 are the scaled axes, row 3
 * the translation. */
#ifndef GODHAND_MTX_H
#define GODHAND_MTX_H

#include "godhand/cVecType.h"

/* mtx = a rotation by angle about y, no translation. */
void MtxInitRotY(float *mtx, float angle);
/* dst = src turned by angle about y. */
void VecRotY(cVec *dst, const cVec *src, float angle);
/* mtx = a rotation by rot's x, y and z about those axes, no translation; order picks which of the
 * six axis orders (0x147764, 0x147780). Any other order leaves the identity (0x147768). Retail's
 * MtxInitRotVec__FR7cMatrixRC4cVecUc. */
void MtxInitRotVec(float *mtx, const cVec *rot, unsigned char order);

/* Set mtx's translation, row 3, to pos's x, y and z (0x147C44, 0x147C4C, 0x147C58); its w stays. */
void CopyVec3ToField30_147C40(float *mtx, const cVec *pos);

/* mtx = the scale by scale's x, y and z, no translation. */
void MtxInitScaleVec(void *mtx, const void *scale);
/* mtx = the translation by trans's x, y and z, no rotation. */
void MtxInitTransVec(float *mtx, const float *trans);
/* dst = src * the rotation by rot in axis order order (MtxInitRotVec). */
void MtxMulRotVec(float *dst, const float *src, const cVec *rot, unsigned char order);

/* dst = the inverse of src. */
void MtxInverse(float *dst, float *src);

/* dst = the matrix src, through func_0030A548 (0x147530). Matrices are float[16], cVec[4] or a
 * record that starts with one, so the parameters are untyped. */
void MtxCopy(void *dst, const void *src);
/* dst = src * the scale by scale (MtxInitScaleVec, 0x147C14); dst may be src. */
void MtxMulScaleVec(void *dst, const void *src, const void *scale);
/* dst = src * the rotation by the quaternion q (MtxInitRotQuaternion, 0x147BB0); dst may be src. */
void BuildMatrixAndForward_147BB0(void *dst, const void *src, const float *q);

/* dst = mtx * src, through sceVu0ApplyMatrix; dst may be src (001b5160.c). */
void Tramp_func_0030A2B0_001508D8(cVec *dst, const float *mtx, const cVec *src);

/* m0 = m1 * m2 (m0 may be m1 or m2). */
void sceVu0MulMatrix(void *m0, const void *m1, const void *m2);
/* dst = a * b, through sceVu0MulMatrix; dst may be a or b (001b5160.c). Retail's
 * MtxMultiply__FR7cMatrixRC7cMatrixT1. */
void MtxMultiply(float *dst, const float *a, const float *b);
/* out = mtx * vec, returning VU0's clip flags (002a38e8.c): six bits for this point, and above them
 * those of the last three. mtx is untyped as MtxCopy's matrices are. */
int katVu0ViewVolumeClip(void *out, const void *mtx, const cVec *vec);
/* The same for a further point, with the matrix the last call left in VU0 (002a3930.c). */
int func_002A3930(void *out, const cVec *vec);
/* The clip flags with four points all beyond one side of the view (0x1F8D08 to 0x1F8D98). */
#define CLIP4_POS_X 0x041041
#define CLIP4_NEG_X 0x082082
#define CLIP4_POS_Y 0x104104
#define CLIP4_NEG_Y 0x208208
#define CLIP4_POS_Z 0x410410
#define CLIP4_NEG_Z 0x820820
/* dst = src * the translation by trans (MtxInitTransVec). */
void MtxMulTransVec(float *dst, const float *src, const float *trans);

/* dst = the length of each of m's first three rows, the scale of each axis, and w = 1
 * (00148160.c). */
void MtxGetScaleVec(void *dst, float *m);
/* dst = (x, y, z, 1) (00150710.c). */
void func_00150710(void *dst, float x, float y, float z);
/* rot = the Euler angles (x, y, z, 1) of mtx's rotation for axis order 0 to 5; any other order is
 * read as 0 (00147c88.c). mtx is untyped as MtxCopy's matrices are. */
void func_00147C88(void *rot, void *mtx, unsigned char order);

/* q (x, y, z, w) = the rotation of the 4x4 matrix m. */
void func_0015A190(float *q, void *m);

#endif /* GODHAND_MTX_H */
