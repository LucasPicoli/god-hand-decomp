/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmWeapon.h"
#include "godhand/effectPos.h"
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageGive.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/mtx.h"

/* A thrown weapon homing on the player.
 * Step 0: starts an effect on the weapon, aims it along its velocity, gives it 300 frames of life
 * and 30 frames of homing, sets speed to +0.2 or -0.2 degrees at random (not read here), and makes
 * the velocity 0.05 forward in the weapon's own frame.
 * Step 1: moves it by a 0.1 offset in x and y, turned 30 degrees more each frame (a corkscrew),
 * and by the velocity, which gains 0.005 a frame up to 0.2. While homing, the weapon turns toward
 * a point 1.8 above the player, by up to 6 degrees a frame; after that each move gets 0.25 more
 * (2.0 at most at game level 5, else 1.5). Its damage volume is on: kind 0x3E, power 0x3C, or
 * 0x78 when the thrower's number is 0x276. A hit on the line it moved along, or the end of its
 * life, leads to step 2.
 * Step 2: ends the weapon's effect and starts the burst effect and its sound. Step 3: two calls
 * later (counting step 2's), sets mode 1.
 * Homing time, life and movement scale with the speed rate.
 * Casts: the weapon starts with the fields of a cObj and a cGameObj, and its give with those of a
 * cDamageUnit; each cast passes that leading part. */
__attribute__((section(".text.func_001CE068")))
void func_001CE068(cOmWeapon *self)
{
    cGameObj *pl;
    float rate;
    float xz;
    cVec to;
    cVec from;
    cVec hit;
    sceVu0FMATRIX mtx;
    cVec tgt;
    cVec dir;
    CVEC_TEMPS;

    pl = Getplayer();
    rate = cEmManage_GetSpeedRate(&D_005864F0);
    CVEC_ZERO(to);
    CVEC_COPY(from, self->base.pos);
    CVEC_ZERO(hit);
    CVEC_ZERO(tgt);
    CVEC_ZERO(dir);
    CVEC_ASSIGN(tgt, pl->pos);
    tgt.y += 1.8f;

    switch (self->base.step) {
    case 0:
        SetEffect(0xCD, 0x1A, (cObj *)self, 0, 8, EFFECT_FOLLOW_OWNER);
        /* The XZ length. Retail has a bare sqrt.s (0x1CE188, 0x1CE350); with __builtin_sqrtf and
         * its range check, 414 instructions for 407 (the same in step 1). One local serves both
         * steps: with a local of its own here, 8 words differ (of 407). */
        FPU_SQRT_S(xz, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
        self->base.rot.x = -capVu0Atan2(self->vel.y, xz);
        self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
        self->base.rot.z = 0.0f;
        self->unk67C = 0.0f;
        self->life = 300.0f;
        self->base.unk531 = 2;
        self->fallVel = 30.0f;
        if (irand() & 1) {
            self->speed = 0.0034906585f;
        } else {
            self->speed = -0.0034906585f;
        }
        self->vel.x = 0.0f;
        self->vel.y = 0.0f;
        self->vel.z = 0.05f;
        self->base.step++;
        /* falls through */
    case 1:
        dir.x = capVu0Cos(self->unk67C) * rate * 0.1f;
        dir.y = capVu0Sin(self->unk67C) * rate * 0.1f;
        dir.z = 0.0f;
        MtxInitRotVec(mtx[0], &self->base.rot, 0);
        self->unk67C += rate * 0.5235988f;
        self->unk67C = Adjust_theta(self->unk67C);
        CVEC_ADD_TO(*self->base.pos, &dir);
        if (self->fallVel > 0.0f) {
            float turn = rate * 0.10471976f;
            float a;

            self->fallVel -= rate;
            cGameObj_SetTgtTurn((cGameObj *)self, &tgt, turn);
            CVEC_SET_SUB_SPLIT_VIA_T(dir, &tgt, self->base.pos);
            FPU_SQRT_S(xz, dir.x * dir.x + dir.z * dir.z);
            a = capVu0Atan2(dir.y, xz);
            self->base.rot.x += Turn_dest_dir(self->base.rot.x, -a, turn);
            self->base.rot.x = Adjust_theta(self->base.rot.x);
        } else {
            self->vel.z += rate * 0.25f;
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                if (self->vel.z > 2.0f) {
                    self->vel.z = 2.0f;
                }
            } else {
                if (self->vel.z > 1.5f) {
                    self->vel.z = 1.5f;
                }
            }
        }
        MtxInitRotVec(mtx[0], &self->base.rot, 0);
        CVEC_APPLY_DIRECT(mtx, &self->vel);
        cVec_copy3(&dir, &ret_);
        self->vel.z += rate * 0.005f;
        if (self->vel.z > 0.2f) {
            self->vel.z = 0.2f;
        }
        CVEC_INIT_MUL_S_DIRECT(ret_, &dir, rate);
        CVEC_ADD_TO(*self->base.pos, &ret_);
        CVEC_PUT(&to, *self->base.pos);
        if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
            CVEC_PUT(self->base.pos, hit);
            self->base.step = 2;
        }
        func_001FD988((cDamageUnit *)self->give, 1);
        self->give->kind = 0x3E;
        self->give->power = 0x3C;
        if (self->thrower != 0) {
            /* Retail stores 0x3C ahead of the test (0x1CE554) and again in the default arm
             * (0x1CE584), and tests 0x275 on its own (0x1CE568) with the default's body. */
            switch (self->thrower->emNo) {
            case 0x275:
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
        cDamageGive_setParams(self->give, 0x111, 0);
        cDamageGive_SetDmgGiveHitVec(self->give, &dir);
        func_00292F70(&D_005864F0, self->base.pos);
        self->life -= rate;
        if (self->life <= 0.0f) {
            self->base.step = 2;
        }
        break;
    case 2:
        KillEffect(self, 8, 2);
        SetEffectPos(0xCD, 0x13, 0, self->base.pos, 1.0f, -1);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 2, (cObj *)self, 0, 0, 0, 0);
        self->base.unk568 = 2;
        self->base.step++;
        /* falls through */
    case 3:
        if (--self->base.unk568 <= 0) {
            cGameObj_setPhase((cGameObj *)self, 1, 0, 0);
        }
        break;
    }
}
