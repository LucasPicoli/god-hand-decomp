/* include/godhand/quat.h - quaternions held in a cVec: x, y, z the vector part, w the scalar. */
#ifndef GODHAND_QUAT_H
#define GODHAND_QUAT_H

#include "godhand/cVecType.h"

/* (1, 0, 0, 1), the x axis. */
extern cVec D_003BD8A0;

/* Hamilton product o = a * b of two quaternions (x, y, z vector part, w scalar part). */
static __inline__ void Quat_mul(cVec *o, cVec *a, cVec *b)
{
    o->x = a->y * b->z - a->z * b->y + a->x * b->w + a->w * b->x;
    o->y = a->z * b->x - a->x * b->z + a->y * b->w + a->w * b->y;
    o->z = a->x * b->y - a->y * b->x + a->z * b->w + a->w * b->z;
    o->w = a->w * b->w - a->x * b->x - a->y * b->y - a->z * b->z;
}

/* dst = q * (v, 0) * conj(q), with dst->w = 1: v rotated by the unit quaternion q. Returns dst. */
cVec *Quat_rotatePoint(cVec *dst, cVec *q, cVec *v);
/* q = the rotation of angle radians about axis. */
void Quaternion_SetRotationAxis(cVec *q, cVec *axis, float angle);
/* m = the rotation matrix of the unit quaternion q (x, y, z, w). */
void MtxInitRotQuaternion(float m[4][4], float q[4]);
/* q = the rotation of the frame whose z axis is dirZ, y = unit(dirZ x xdir) and x = unit(y x z). */
void func_0015ABA0(cVec *q, cVec *xdir, cVec *dirZ);

#endif /* GODHAND_QUAT_H */
