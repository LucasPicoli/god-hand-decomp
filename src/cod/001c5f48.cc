/* sn-2.95.3-136 matched TU. */
/* C++ for cVec's operators; as plain C with the CVEC macros it is 603 instructions for 595. */
extern "C" {
#include "godhand/cOmSub.h"
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
}
#include "godhand/cOmSubMove.h"

/* func_001C5F48, the step of cOmSub's type 2 move: a fall that bounces. The helpers are our
 * guess. */

/* v = v * k through the operators, as cVec_moveBy (0x1C6014 to 0x1C6034). With cVecOps.h's *=,
 * which works on v itself, 582 instructions for 595. */
static __inline__ void cVec_scaleBy(cVecOp &v, float k) { v = v * k; }

extern "C" {
/* Fall step: speed up by accel (turned round at the start when the record is reversed) and move pos
 * and the parts by the speed. With COMSUB_F_LAND, bounce on the end height until the speed drops
 * below accel, then settle on the goal; without it, one step ends the move. Returns 0 once done,
 * else 1. */
__attribute__((section(".text.func_001C5F48")))
int func_001C5F48(cOmSub *self)
{
    /* Before d, as retail does (0x1C5F80, 0x1C5F84): after it, 17 words differ. */
    self->time += 1.0f;
    cVecOp d;
    float rate = cEmManage_GetSpeedRate(&D_005864F0);

    switch (self->mode) {
    case 0:
        if (self->reverse == COMSUB_REVERSED) {
            /* (cVecOp &), here and below: a cVec written through its operator class. */
            cVec_scaleBy((cVecOp &)self->accel, -1.0f);
        }
        self->time = 1.0f;
        self->mode++;
    case 1:
        d = self->accel * rate;
        cVec_moveBy((cVecOp &)self->vel, d);
        d = self->vel * rate;
        if (self->flags & COMSUB_F_LAND) {
            if (self->accel.y > 0.0f) {
                if (self->pos->y + d.y < self->endPos.y) {
                    cOmSub_moveBy(self, d);
                    return 1;
                }
            } else if (self->endPos.y < self->pos->y + d.y) {
                cOmSub_moveBy(self, d);
                return 1;
            }
            /* Not d = self->vel: that goes through a temporary (52 words differ, 0x1C6474). */
            cVec_copy3(&d, &self->vel);
            d.y -= self->pos->y + self->vel.y - self->endPos.y;
            cOmSub_moveBy(self, d);
            self->vel.y *= -self->bounce;
            /* fpu.h's helper: with __builtin_fabsf, 593 instructions for 595 (0x1C6640). */
            if (fpu_absInPlace(self->vel.y) > fpu_absInPlace(self->accel.y)) {
                return 1;
            }
        }
        self->mode++;
    case 2:
        if (self->flags & COMSUB_F_LAND) {
            d = cVec_diff(*self->pos, self->startPos);
            d.y = self->endPos.y - self->startPos.y;
        }
        func_001C7310(self);
        cOmSub_moveBy(self, d);
        self->mode++;
    case 3:
        return 0;
    }
    return 1;
}
}
