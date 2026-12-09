/* sn-2.95.3-136 matched TU. */
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/cObjBase.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"

/* CVEC_SET_SUB of cVec.h with tmp_ zeroed in its own statement, as 00262aa8.c
 * defines it for func_00262AA8. The pointers a_ and b_ then live one
 * instruction longer, which gives retail's registers ($v1 for self->pos, and
 * $v0 for the address of tmp_). */
#define EM_VEC_SUB(d, a, b)                                     \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* Turn the object's yaw (rot.y) toward target by at most maxTurn radians. */
__attribute__((section(".text.cObjBase_turnToward")))
void cObjBase_turnToward(cObjBase *self, float maxTurn, cVec *target)
{
    CVEC_TEMPS;
    float diff;
    float step;

    EM_VEC_SUB(ret_, target, self->pos);
    diff = Adjust_theta(capVu0Atan2(ret_.x, ret_.z) - self->rot.y);
    if (diff < -maxTurn) {
        step = -maxTurn;
    } else if (maxTurn < diff) {
        step = maxTurn;
    } else {
        step = diff;
    }
    self->rot.y += step;
    self->rot.y = Adjust_theta(self->rot.y);
}
