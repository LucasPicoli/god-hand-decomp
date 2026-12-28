/* include/godhand/mtx.h - 4x4 matrix helpers.
 *
 * A matrix is 16 floats, row-major: rows 0 to 2 are the scaled axes, row 3
 * the translation. */
#ifndef GODHAND_MTX_H
#define GODHAND_MTX_H

#include "godhand/cVecType.h"

/* mtx = a rotation by angle about y, no translation. */
void MtxInitRotY(float *mtx, float angle);
/* mtx = a rotation by rot's x, y and z about those axes, no translation; order picks which of the
 * six axis orders (0x147764, 0x147780). Any other order leaves the identity (0x147768). Retail's
 * MtxInitRotVec__FR7cMatrixRC4cVecUc. */
void MtxInitRotVec(float *mtx, const cVec *rot, unsigned char order);

/* Set mtx's translation, row 3, to pos's x, y and z (0x147C44, 0x147C4C, 0x147C58); its w stays. */
void CopyVec3ToField30_147C40(float *mtx, const cVec *pos);

/* dst = the inverse of src. */
void MtxInverse(float *dst, float *src);

/* q (x, y, z, w) = the rotation of the 4x4 matrix m. */
void func_0015A190(float *q, void *m);

#endif /* GODHAND_MTX_H */
