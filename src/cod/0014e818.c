/* sn-2.95.3-136 matched TU. */
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/cObjBase.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"

/* Turn the object's yaw (rot.y) toward target by at most maxTurn radians. */
__attribute__((section(".text.cObjBase_turnToward")))
void cObjBase_turnToward(cObjBase *self, float maxTurn, cVec *target)
{
    CVEC_TEMPS;
    float diff;
    float step;

    CVEC_SET_SUB_Z(ret_, target, self->pos);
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
