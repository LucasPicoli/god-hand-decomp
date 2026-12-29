/* sn-2.95.3-136 matched TU. */

#include "godhand/quat.h"

/* Rotate the point v by the unit quaternion q: dst = q * (v, 0) * conj(q), dst->w = 1. Returns dst. */
__attribute__((section(".text.Quat_rotatePoint")))
cVec *Quat_rotatePoint(cVec *dst, cVec *q, cVec *v)
{
    cVec rot, half, pure, conj, rq;

    pure.x = v->x;
    pure.y = v->y;
    pure.z = v->z;
    pure.w = 0.0f;
    {
        /* the reads are bound in this order and the copies stored in field order, as retail schedules them */
        float y = q->y, z = q->z, x = q->x, w = q->w;

        rq.x = x;
        rq.y = y;
        rq.z = z;
        rq.w = w;
    }
    Quat_mul(&half, &rq, &pure);
    conj.x = -rq.x;
    conj.y = -rq.y;
    conj.z = -rq.z;
    conj.w = rq.w;
    Quat_mul(&rot, &half, &conj);
    dst->x = rot.x;
    dst->y = rot.y;
    dst->z = rot.z;
    dst->w = 1.0f;
    return dst;
}
