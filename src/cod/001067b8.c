/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmLinked.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/fpu.h"
#include "godhand/sceVu0.h"

/* No header declares D_003BD880; ten units declare it locally in six types. */
extern float D_003BD880[];

/* Pushes pos out of every sphere in list that it is inside. When the turn
 * angle (law of cosines: pos stays len from center and lands on the sphere's
 * surface) is between 0.01 and pi - 0.01, puts pos at distance len from
 * center, turned by that angle from the line to the sphere's centre about
 * axis (the normal of the plane through center, pos and the sphere's centre);
 * else puts it on the line from center through the sphere's centre, radius + 1
 * past the sphere's centre. Returns 1 if pos moved, 0 if not or when there is
 * no list. */
__attribute__((section(".text.PushStep_keepOutOfSpheres")))
int PushStep_keepOutOfSpheres(cVec *pos, cVec *center, PushSphereList *list)
{
    float mtx[4][4];
    cVec d __attribute__((aligned(16)));    /* sqc2 writes d, e and axis; no byte effect */
    cVec e __attribute__((aligned(16)));
    cVec axis __attribute__((aligned(16)));
    CVEC_TEMPS;
    PushSphere *s;
    unsigned int i;
    int moved;
    float len;
    float r2;
    float dist;
    float ang;

    CVEC_ZERO(d);
    CVEC_ZERO(e);
    CVEC_ZERO(axis);
    if (list == 0) {
        return 0;
    }
    /* pRet bound before the subtraction puts addiu $a0, $sp, 0x70 in bnez's
     * delay slot (retail's bnez + b early return); plain &ret_ is 2
     * instructions short (269 for 271). */
    {
        cVec *pRet = &ret_;
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, pos, center);
        VU0_LQC2_SQC2_MEM(4, pRet, &tmp_);
        /* retail keeps sqrtf's c.eq.s check here (0x106854); FPU_SQRT_S is
         * 9 instructions short (262 for 271) */
        len = __builtin_sqrtf(capVu0LengthSq(pRet));
    }
    s = list->sphere;
    moved = 0;
    for (i = 0; i < list->num; i++, s++) {
        d.x = pos->x - s->center[0];
        d.y = pos->y - s->center[1];
        d.z = pos->z - s->center[2];
        r2 = s->radius * s->radius;
        if (d.x * d.x + d.y * d.y + d.z * d.z < r2) {
            d.x = s->center[0] - center->x;
            d.y = s->center[1] - center->y;
            d.z = s->center[2] - center->z;
            /* a bare sqrt.s here (0x106948); __builtin_sqrtf is 6 instructions
             * long (277 for 271) */
            FPU_SQRT_S(dist, d.x * d.x + d.y * d.y + d.z * d.z);
            ang = capVu0Acos((r2 - len * len - dist * dist) / (len * -2.0f * dist));
            if (ang > 0.01f && ang < 3.1315928f) {
                e.x = pos->x - center->x;
                e.y = pos->y - center->y;
                e.z = pos->z - center->z;
                sceVu0OuterProduct(&axis, &d, &e);
                func_0015AF30(mtx, &axis.x, D_003BD880, ang);
                cVec_unitOf(&tmp_, &d);
                VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
                /* retail copies the slot without operator='s self-check;
                 * CVEC_FROM_RET(d) is 4 instructions long (275 for 271) */
                cVec_copy3(&d, &ret_);
                VU0_VSCALE_XYZ_MEM(&d, 0, len);
                sceVu0ApplyMatrix(&d, mtx, &d);
                pos->x = center->x + d.x;
                pos->y = center->y + d.y;
                pos->z = center->z + d.z;
            } else {
                cVec_unitOf(&tmp_, &d);
                VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
                cVec_copy3(&d, &ret_);
                VU0_VSCALE_XYZ_MEM(&d, 0, s->radius + 1.0f);
                pos->x = s->center[0] + d.x;
                pos->y = s->center[1] + d.y;
                pos->z = s->center[2] + d.z;
            }
            moved = 1;
        }
    }
    return moved;
}
