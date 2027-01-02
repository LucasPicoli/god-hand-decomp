/* sn-2.95.3-136 matched TU. */
/* C++ (-fno-exceptions): written with cVec's operators, as func_002F7918. fp_hazard_rules "fdiv"
 * for the nops before both sqrt.s (0x2E31D8, 0x2E3334). */
extern "C" {

#include "godhand/espSys.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cNode.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/capVu0.h"
#include "godhand/espNodeFn.h"
#include "godhand/fpu.h"

}

#include "godhand/cVecOps.h"

/* The node's bounce. Does nothing when it has not moved, or when the line from its last position
 * to this one hits nothing (ChkLine). On a hit, puts it 0.1 out from the surface. Then, by the wall
 * mode:
 * - 1 and 2: starts the ground effect when the surface faces up (normal.y above 0.98), else the
 *   wall effect; with no such effect (kind -1), its own effect with group unk2D6 or
 *   unk2D7. Mode 1 then releases the node.
 * - 3: releases the node.
 * - 2 and the rest: reflects the velocity about the normal and scales it by the old speed times
 *   unk2B0.y, and turns the spin round at 0.8. Below speed 0.05 it stops and is on the ground.
 * func_002E7098 is the same code for cObjGround. */
__attribute__((section(".text.func_002E2E00")))
void func_002E2E00(Esp02Node *self)
{
    cVecOp out;
    cVecOp hit;
    cVecOp prev;
    cVecOp normal;
    cVec pos;

    StoreVecFromFieldB0_2B6160(&pos, self);
    cVecOp vel(self->anim.vel[0], self->anim.vel[1], self->anim.vel[2]);
    prev = pos - vel;
    if (cVec_equal(pos, prev)) {
        return;
    }
    if (!ChkLine(&prev, &pos, &hit, &normal, 3, 0x24, 0, 0, 0, 0, 0, 0, 1)) {
        return;
    }
    hit += normal * 0.1f;
    cNode_setTranslationFromWorld(self, &hit.x);
    if (self->unk2C8 == 1 || self->unk2C8 == 2) {
        cEffectParam param;

        cEffectParam_init(&param);
        param.unk70 = 0;
        param.unk72 = 0;
        param.unk74 = 0;
        param.unk78 = 0;
        cVecOp rot;
        cVec at;

        if (self->anim.vel[0] == 0.0f && self->anim.vel[2] == 0.0f) {
            rot.x = rot.y = rot.z = 0.0f;
        } else {
            rot.x = rot.z = 0.0f;
            rot.y = capVu0Atan2(self->anim.vel[0], self->anim.vel[2]);
        }
        StoreVecFromFieldB0_2B6160(&at, self);
        cVec_copy3(&param.unk20, &at);
        cVec_copy3(&param.unk10, &rot);
        if (normal.y > 0.98f) {
            if (self->unk2C0 != -1) {
                SetEffect(self->unk2C0, self->unk2C1 + 1, 0, &param, -1, EFFECT_FOLLOW_OWNER);
            } else {
                param.unk74 = self->unk2D6;
                SetEffect(self->anim.effKind, self->anim.effNo, 0, &param, -1, EFFECT_FOLLOW_OWNER);
            }
        } else {
            if (self->unk2C2 != -1) {
                SetEffect(self->unk2C2, self->unk2C3 + 1, 0, &param, -1, EFFECT_FOLLOW_OWNER);
            } else {
                param.unk74 = self->unk2D7;
                SetEffect(self->anim.effKind, self->anim.effNo, 0, &param, -1, EFFECT_FOLLOW_OWNER);
            }
        }
        if (self->unk2C8 != 2) {
            UpdateObjByIndexedOp_2FBE50(self);
            return;
        }
    }
    if (self->unk2C8 == 3) {
        UpdateObjByIndexedOp_2FBE50(self);
        return;
    }
    cVecOp dir(self->anim.vel[0], self->anim.vel[1], self->anim.vel[2]);
    float speed;
    float d;

    /* vel already holds this; retail stores it again (0x2E31C4). Without this,
     * 382 for 385 instructions. */
    vel = dir;
    /* No call to sqrtf for a negative sum here (0x2E31E0), unlike the one below (0x2E3350). */
    FPU_SQRT_S(speed, self->anim.vel[0] * self->anim.vel[0] + self->anim.vel[1] * self->anim.vel[1]
                          + self->anim.vel[2] * self->anim.vel[2]);
    dir *= -1.0f;
    /* d: with the call written in the sum, 29 words differ (of 385). */
    d = cVec_dot(normal, dir);
    out = normal * (2.0f * d) + vel;
    speed *= self->unk2B0.y;
    dir = out * speed;

    cVecOp spin(self->anim.rotSpeed[0], self->anim.rotSpeed[1], self->anim.rotSpeed[2]);

    spin *= -0.8f;
    if (__builtin_sqrtf(capVu0LengthSq(&dir)) < 0.05f) {
        self->unk2CC |= 1;
        self->anim.vel[0] = self->anim.vel[1] = self->anim.vel[2] = 0.0f;
        self->anim.accel[0] = self->anim.accel[1] = self->anim.accel[2] = 0.0f;
        self->anim.rotSpeed[0] = self->anim.rotSpeed[1] = self->anim.rotSpeed[2] = 0.0f;
    } else {
        self->anim.vel[0] = dir.x;
        self->anim.vel[1] = dir.y;
        self->anim.vel[2] = dir.z;
        self->anim.rotSpeed[0] = spin.x;
        self->anim.rotSpeed[1] = spin.y;
        self->anim.rotSpeed[2] = spin.z;
    }
}
