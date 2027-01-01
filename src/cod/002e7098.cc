/* sn-2.95.3-136 matched TU. */
/* C++ (-fno-exceptions): written with cVec's operators, as func_002F7918. fp_hazard_rules "fdiv"
 * for the nops before both sqrt.s (0x2E7470, 0x2E75CC). */
extern "C" {

#include "godhand/cObjGround.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cNode.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/capVu0.h"
#include "godhand/espNodeFn.h"
#include "godhand/fpu.h"

}

#include "godhand/cVecOps.h"

/* The object's bounce. Does nothing when it has not moved, or when the line from its last position
 * to this one hits nothing (ChkLine). On a hit, puts it 0.1 out from the surface. Then, by the wall
 * mode:
 * - 1 and 2: starts the ground effect when the surface faces up (normal.y above 0.98), else the
 *   wall effect; with no such effect (kind -1), its own effect with group c5 or
 *   c6. Mode 1 then releases the node.
 * - 3: releases the node.
 * - 2 and the rest: reflects the velocity about the normal and scales it by the old speed times
 *   ofs.y, and turns the spin round at 0.8. Below speed 0.05 it stops and is on the ground.
 * func_002E2E00 is the same code for Esp02Node. */
__attribute__((section(".text.func_002E7098")))
void func_002E7098(cObjGround *self)
{
    cVecOp out;
    cVecOp hit;
    cVecOp prev;
    cVecOp normal;
    cVec pos;

    StoreVecFromFieldB0_2B6160(&pos, self);
    cVecOp vel(self->vel[0], self->vel[1], self->vel[2]);
    prev = pos - vel;
    if (cVec_equal(pos, prev)) {
        return;
    }
    if (!ChkLine(&prev, &pos, &hit, &normal, 3, 0x24, 0, 0, 0, 0, 0, 0, 1)) {
        return;
    }
    hit += normal * 0.1f;
    cNode_setTranslationFromWorld(self, &hit.x);
    if (self->wallMode == 1 || self->wallMode == 2) {
        cEffectParam param;

        cEffectParam_init(&param);
        param.unk70 = 0;
        param.unk72 = 0;
        param.unk74 = 0;
        param.unk78 = 0;
        cVecOp rot;
        cVec at;

        if (self->vel[0] == 0.0f && self->vel[2] == 0.0f) {
            rot.x = rot.y = rot.z = 0.0f;
        } else {
            rot.x = rot.z = 0.0f;
            rot.y = capVu0Atan2(self->vel[0], self->vel[2]);
        }
        StoreVecFromFieldB0_2B6160(&at, self);
        cVec_copy3(&param.unk20, &at);
        cVec_copy3(&param.unk10, &rot);
        if (normal.y > 0.98f) {
            if (self->gndKind != -1) {
                SetEffect(self->gndKind, self->gndNo + 1, 0, &param, -1, EFFECT_FOLLOW_OWNER);
            } else {
                param.unk74 = self->c5;
                SetEffect(self->effKind, self->effNo, 0, &param, -1, EFFECT_FOLLOW_OWNER);
            }
        } else {
            if (self->wallKind != -1) {
                SetEffect(self->wallKind, self->wallNo + 1, 0, &param, -1, EFFECT_FOLLOW_OWNER);
            } else {
                param.unk74 = self->c6;
                SetEffect(self->effKind, self->effNo, 0, &param, -1, EFFECT_FOLLOW_OWNER);
            }
        }
        if (self->wallMode != 2) {
            UpdateObjByIndexedOp_2FBE50(self);
            return;
        }
    }
    if (self->wallMode == 3) {
        UpdateObjByIndexedOp_2FBE50(self);
        return;
    }
    cVecOp dir(self->vel[0], self->vel[1], self->vel[2]);
    float speed;
    float d;

    /* vel already holds this; retail stores it again (0x2E745C). Without this,
     * 382 for 385 instructions. */
    vel = dir;
    /* No call to sqrtf for a negative sum here (0x2E7478), unlike the one below (0x2E75E8). */
    FPU_SQRT_S(speed, self->vel[0] * self->vel[0] + self->vel[1] * self->vel[1]
                          + self->vel[2] * self->vel[2]);
    dir *= -1.0f;
    /* d: with the call written in the sum, 29 words differ (of 385). */
    d = cVec_dot(normal, dir);
    out = normal * (2.0f * d) + vel;
    speed *= self->ofs.y;
    dir = out * speed;

    cVecOp spin(self->rotSpeed[0], self->rotSpeed[1], self->rotSpeed[2]);

    spin *= -0.8f;
    if (__builtin_sqrtf(capVu0LengthSq(&dir)) < 0.05f) {
        self->ground |= GROUND_ON;
        self->vel[0] = self->vel[1] = self->vel[2] = 0.0f;
        self->accel[0] = self->accel[1] = self->accel[2] = 0.0f;
        self->rotSpeed[0] = self->rotSpeed[1] = self->rotSpeed[2] = 0.0f;
    } else {
        self->vel[0] = dir.x;
        self->vel[1] = dir.y;
        self->vel[2] = dir.z;
        self->rotSpeed[0] = spin.x;
        self->rotSpeed[1] = spin.y;
        self->rotSpeed[2] = spin.z;
    }
}
