/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmWeapon.h"
#include "godhand/cDamageGive.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/effectPos.h"
#include "godhand/mtx.h"
#include "godhand/cCamera.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"

/* A thrown weapon. Step 0 starts effect 0x19 of kind 0xCD, points the weapon along vel, gives it
 * 300 frames of life and 20 of climbing and picks a spin direction. Step 1: while climbing it
 * spins in yaw, and in the last 13 frames also pitches over and rises; after that, outside 3 units
 * (XZ) of the player it turns toward the point 1.6 above the player, outside 0.5 it also steers
 * its pitch there, and vel.z grows (capped at 1 on game level 5, else at 0.5). It moves by vel
 * turned by its rotation. A line hit (which also moves it to the hit point), a give with an
 * attacker set, or the end of its life goes to step 2. Step 2 ends the effect, plays the burst and
 * goes to step 3, which returns it to mode 1 on the next frame. Steps 2 and 3 count unk568 down
 * from 2. */
__attribute__((section(".text.func_001CD9C0")))
void func_001CD9C0(cOmWeapon *self)
{
    cGameObj *pl = Getplayer();
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cVec to;
    cVec from;
    cVec hit;
    float mtx[4][4];
    cVec target;
    cVec dir;
    CVEC_TEMPS;
    float dist;
    float len;      /* one variable for both steps; one in each: 8 words differ (of 426) */

    CVEC_ZERO(to);
    CVEC_COPY(from, self->base.pos);
    CVEC_ZERO(hit);
    CVEC_ZERO(target);
    CVEC_ZERO(dir);
    cVec_copy3(&target, pl->pos);
    target.y += 1.6f;
    dist = capVu0MagnitudeSqXZ(&self->base.pos->x, &pl->pos->x);
    switch (self->base.step) {
    case 0:
        /* (cObj *): the weapon starts with cObj's fields (cOmBase.h, cObjBase.h) */
        SetEffect(0xCD, 0x19, (cObj *)self, 0, 8, EFFECT_FOLLOW_OWNER);
        /* __builtin_sqrtf is a sqrtf call behind a NaN check (here alone, 434 instructions for
         * 426); retail has the bare sqrt.s */
        FPU_SQRT_S(len, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
        self->base.rot.x = -capVu0Atan2(self->vel.y, len);
        self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
        self->base.rot.z = 0.0f;
        self->life = 300.0f;
        self->base.unk531 = 2;
        self->fallVel = 20.0f;
        if (cEmManage_getNextNo(&D_005864F0) & 1)
            self->speed = 0.017453292f;
        else
            self->speed = -0.017453292f;
        self->unk67C = 0.017453292f;
        self->vel.z = 0.3f;
        self->base.step++;
        self->vel.x = 0.0f;
        self->vel.y = 0.0f;
        /* fall through */
    case 1:
        if (self->fallVel > 0.0f) {
            self->fallVel -= rate;
            if (self->fallVel <= 13.0f) {
                self->base.rot.x -= rate * 0.41887903f;
                self->base.rot.x = Adjust_theta(self->base.rot.x);
                self->base.pos->y += rate * 0.13f;
            }
            self->base.rot.y += self->speed * rate;
            self->base.rot.y = Adjust_theta(self->base.rot.y);
        } else {
            self->unk67C += rate * 0.0017453292f;
            if (self->unk67C > 0.078539819f)
                self->unk67C = 0.078539819f;
            if (dist > 9.0f)
                /* cast: cOmBase starts with cGameObj */
                cGameObj_SetTgtTurn((cGameObj *)self, &target, self->unk67C * rate);
            if (dist > 0.25f) {
                float turn;

                /* with CVEC_SET_SUB, 432 for 426 instructions */
                CVEC_SUB(&target, self->base.pos);
                cVec_copy3(&dir, &ret_);
                FPU_SQRT_S(len, dir.x * dir.x + dir.z * dir.z);
                turn = Turn_dest_dir(self->base.rot.x, -capVu0Atan2(dir.y, len),
                                     self->unk67C * rate);
                self->base.rot.x += turn;
                self->base.rot.x = Adjust_theta(self->base.rot.x);
            }
            self->vel.z += rate * 0.005f;
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                if (self->vel.z > 1.0f)
                    self->vel.z = 1.0f;
            } else {
                if (self->vel.z > 0.5f)
                    self->vel.z = 0.5f;
            }
        }
        MtxInitRotVec(&mtx[0][0], &self->base.rot, 0);
        /* CVEC_APPLY written out: with the macro, 100 words differ (of 426) */
        CVEC_COPY(tmp_, &self->vel);
        sceVu0ApplyMatrix(&tmp_, mtx, &tmp_);
        CVEC_COPY(ret_, &tmp_);
        cVec_copy3(&dir, &ret_);
        /* ret_ = dir * rate. With CVEC_INIT_MUL_S(ret_, &dir, rate), 428 for 426. */
        CVEC_COPY(tmp_, &dir);
        CVEC_MUL_SCALAR(tmp_, rate);
        CVEC_COPY(ret_, &tmp_);
        CVEC_ADD_TO(*self->base.pos, &ret_);
        cVec_copy3(&to, self->base.pos);
        if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
            cVec_copy3(self->base.pos, &hit);
            self->base.step = 2;
        } else {
            /* (cDamageUnit *): the give starts with cDamageUnit's fields (cDamageGive.h) */
            func_001FD988((cDamageUnit *)self->give, 1);
            self->give->kind = 0x3E;
            self->give->power = 0x3C;
            if (self->thrower != 0) {
                switch (self->thrower->emNo) {
                case 0x275:       /* tested at 0x1CDF04; without it, 424 for 426 */
                default:
                    self->give->power = 0x3C;
                    break;
                case 0x276:
                    self->give->power = 0x78;
                    break;
                }
            }
            cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 1);
            cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give, self->giveNode, 0.3f);
            {   /* one load of self->give for both stores; two loads: 428 for 426 */
                cDamageGive *give = self->give;
                give->unk44 = 0x123;
                give->unk40 = 0;
            }
            cDamageGive_SetDmgGiveHitVec(self->give, &dir);
            func_00292F70(&D_005864F0, self->base.pos);
            if (self->give->attacker == 0) {
                self->life -= rate;
                if (self->life <= 0.0f)
                    self->base.step = 2;
            } else {
                self->base.step = 2;
            }
        }
        break;
    case 2:
        KillEffect(self, 8, 2);
        SetEffectPos(0xCD, 0x13, 0, self->base.pos, 1.0f, -1);
        /* cast: cOmBase starts with cObj */
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 2, (cObj *)self, 0, 0, 0, 0);
        self->base.unk568 = 2;
        self->base.step++;
        /* fall through */
    case 3:
        if (--self->base.unk568 <= 0) {
            self->base.stepArg = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.mode = 1;
        }
        break;
    }
}
