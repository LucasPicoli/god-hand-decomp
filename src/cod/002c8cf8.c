/* sn-2.95.3-136 matched TU. */
#include "godhand/cSescr.h"

/* The four area tests take margin before their last two pointers: with the pointers first, this
 * function is 87 for 88 instructions. */

/* Tests target against the source's area, widened by margin. Returns nonzero and sets
 * CSESCR_RUN_ACTIVE when it is inside, else returns 0 with the flag cleared. On a hit level gets
 * the distance and *out the nearest point of the source. On a miss, or for a kind over 3, nothing
 * has written dist, and retail stores it in level all the same (0x2C8E1C to 0x2C8E38).
 * Retail's name is At_ck__6cSescrP4cVecfT1: target, margin, out. */
__attribute__((section(".text.cSescr_At_ck")))
int cSescr_At_ck(cSescr *self, cVec *target, float margin, cVec *out)
{
    cSescrParam *param = &self->param; /* held: read through self, 86 for 88 instructions */
    cVec *pos = &self->pos;            /* held: &self->pos in each call, 91 for 88 */
    float dist;
    int hit = 0;

    switch (self->kind) {
    case CSESCR_KIND_POINT:
        hit = func_002DAA40(pos, &self->work, target, param->radius, margin, &dist, out);
        break;
    case CSESCR_KIND_AREA:
        hit = func_002DACE8(pos, &self->work, target, param->radius, param->radius2, margin,
                            &dist, out);
        break;
    case CSESCR_KIND_NEAR:
        hit = func_002DAF68(pos, target, param->radius, margin, &dist, out);
        break;
    case CSESCR_KIND_FAR:
        hit = func_002DB008(pos, target, param->radius, param->radius2, margin, &dist, out);
        break;
    }
    self->flags &= ~CSESCR_RUN_ACTIVE;
    self->level = dist;
    if (hit) {
        self->flags |= CSESCR_RUN_ACTIVE;
    }
    return hit;
}
