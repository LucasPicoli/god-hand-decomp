/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/sceVu0.h"
#include "godhand/fpu.h"

/* Sphere a of unit ua against sphere b of unit ub, in the ground plane: 0 when they don't touch.
 * Else return 1 and, unless ua's priority is 0, push ua's owner out by the depth times its
 * share: ub's share when the priorities are equal, all of it when ub's priority is lower, none
 * when it is higher. The direction is normalised in 3-D and only its x and z are applied.
 * self is not read. */
__attribute__((section(".text.cCollisionSolidManage_pushSphereSphere")))
int cCollisionSolidManage_pushSphereSphere(cCollisionSolidManage *self, cCollisionSolidManageUnit *ua,
                                           cCollisionSolidObj *a, cCollisionSolidManageUnit *ub,
                                           cCollisionSolidObj *b)
{
    cVec ca __attribute__((aligned(16)));   /* sqc2 writes ca; no byte effect */
    cVec cb __attribute__((aligned(16)));   /* sqc2 writes cb; no byte effect */
    cVec push __attribute__((aligned(16))); /* sceVu0 writes push with sqc2; no byte effect */
    cVec *q;                    /* cb.z is read through q: retail forms &cb with
                                 * addiu $v0, $sp, 0x10. Reading cb.z by name is
                                 * 3 instructions short (87 for 90). */
    float dx;
    float dz;
    float reach;
    float distSq;
    float dist;
    float depth;
    float keep;

    VU0_LQC2_SQC2_MEM(4, &ca, &a->unk60);
    VU0_LQC2_SQC2_MEM(4, &cb, &b->unk60);
    q = &cb;
    dx = cb.x - ca.x;
    dz = q->z - ca.z;
    reach = a->radius + b->radius;
    distSq = dx * dx + dz * dz;
    if (reach * reach < distSq)
        return 0;
    FPU_SQRT_S(dist, distSq);   /* retail's bare sqrt.s; __builtin_sqrtf adds the
                                 * errno check: 9 instructions long (99 for 90) */
    depth = reach - dist;
    if (ua->priority == 0)
        return 1;
    if (ua->priority == ub->priority)
        keep = ub->share;
    else if (ub->priority < ua->priority)
        keep = 1.0f;
    else
        keep = 0.0f;
    sceVu0SubVector(&push, &ca, &cb);
    sceVu0Normalize(&push, &push);
    sceVu0ScaleVector(&push, &push, depth);
    ua->owner->pos->x += push.x - push.x * (1.0f - keep);
    ua->owner->pos->z += push.z - push.z * (1.0f - keep);
    return 1;
}
