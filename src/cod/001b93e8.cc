/* sn-2.95.3-136 matched TU. */
/* C++ for cVecCtor.h's constructor; as plain C with CVEC_ZERO, 2116 for 2120 instructions. */
#include "godhand/cVecCtor.h"

extern "C" {

#include "godhand/cEmManage.h"
#include "godhand/cOmbe.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageGive.h"
#include "godhand/rand.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/cCamera.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"

/* *pos += vel * rate. A helper is our guess: retail cross-jumps its copies (0x1B96FC and 0x1B9FF4
 * both branch into the copy of case 17 at 0x1BA018); as a macro they stay apart, 2152
 * instructions for 2120. */
static inline void cOmbeFly_move(cOmbe *self, float rate)
{
    CVEC_TEMPS;

    /* ret_ = vel * rate, the product built in tmp_ and read back through a pointer formed before
     * the copy of vel (0x1B96F8, 0x1B9728); with &tmp_ at the copy, 2118 instructions for 2120. */
    {
        cVec *t_ = &tmp_;

        VU0_LQC2_SQC2_MEM(4, &tmp_, &self->base.unk580);
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, rate);
        VU0_LQC2_SQC2_MEM(4, &ret_, t_);
    }
    CVEC_ADD_TO(*self->base.pos, &ret_);
}

/* The casts in these macros and in the function: a cOmbe starts with the fields of cGameObj and of
 * cObj, and a cDamageGive with those of cDamageUnit. */
#define OMBE_EFFECT(kind_, id_, pos_)                                           \
    SetEffectPos(kind_, id_, 0, pos_, 1.0f, -1)

#define OMBE_SE(slot_, key_, obj_)                                              \
    cSnd_SeCall_2CBA48(&D_005FEE00, slot_, key_, (cObj *)self, obj_, 0, 0, 0)

/* End the flight with an effect at the object. */
#define OMBE_BURST(kind_, id_)                                                  \
    OMBE_EFFECT(kind_, id_, self->base.pos);                                    \
    self->base.mode = 1;                                                        \
    return

/* Set the hit up: unit kind 1, power, push direction, attack kind. */
#define OMBE_HIT(power_, atk_)                                                  \
    func_001FD988((cDamageUnit *)self->give0, 1);                               \
    self->give0->power = (power_);                                              \
    cDamageGive_SetDmgGiveHitVecDir(self->give0, &self->base.rot);              \
    self->give0->kind = (atk_)

#define OMBE_SECOND()                                                           \
    if (self->give1 != 0) {                                                     \
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give1, 1);         \
    }

#define OMBE_OFS(x_, y_, z_)                                                    \
    ofs.x = (x_);                                                               \
    ofs.y = (y_);                                                               \
    ofs.z = (z_)

#define OMBE_SIZE(x_, y_, z_)                                                   \
    size.x = (x_);                                                              \
    size.y = (y_);                                                              \
    size.z = (z_)

/* The kinds that scatter: unit kind 0, a side push turned at random. */
#define OMBE_SCATTER(atk_, power_)                                              \
    func_001FD988((cDamageUnit *)self->give0, 0);                               \
    self->give0->kind = (atk_);                                                 \
    self->give0->power = (power_)

#define OMBE_TURN_DIR(a_)                                                       \
    if (irand() & 1) {                                                          \
        dir.y += (a_);                                                          \
    } else {                                                                    \
        dir.y -= (a_);                                                          \
    }                                                                           \
    dir.y = Adjust_theta(dir.y);                                                \
    cDamageGive_SetDmgGiveHitVecDir(self->give0, &dir)

/* The homing kinds: *pos += (rotY(rot.y) * vel) * rate. step is copied without operator='s
 * self-check: retail stores it straight after sceVu0ApplyMatrix's result (kinds 1, 11, 27, 28). */
#define OMBE_HOME_STEP()                                                        \
    float mtx[16];                                                              \
    cVecCtor step;                                                              \
    CVEC_TEMPS;                                                                 \
    MtxInitRotY(mtx, self->base.rot.y);                                         \
    CVEC_APPLY(mtx, &self->base.unk580);                                        \
    step.x = ret_.x;                                                            \
    step.y = ret_.y;                                                            \
    step.z = ret_.z;                                                            \
    CVEC_INIT_MUL_S_DIRECT(ret_, &step, rate);                                  \
    CVEC_ADD_TO(*self->base.pos, &ret_)

/* Update a thrown cOmbe. By self->kind (0..47):
 *  1. When the attack volume has hit (give0 has an attacker): the hit effect, and most kinds go to
 *     mode 1 and return. Kinds 24, 31 and 17 show the effect and go on;
 *     4, 16, 29 and 33..47 go on.
 *  2. Flight: along the velocity times the game rate (0, 2, 3, 5..10, 13, 15, 18..22, 25, 29..32);
 *     bobbing (12, 14); homing (1, 11, 26..28; 11 also bobs); falling (17); skimming the ground
 *     (23); dropping effects at intervals (4, 16, 24; 44 and 45 count the same way with no
 *     effect); without the rate (41..43, 46, 47); none (33..40). Kinds 26..28 go to mode 1 and
 *     return once life runs out, as 1 and 11 do with an effect.
 *  3. Wall test (not for 26..28, 30..40): on a hit, the effect of the kind, mode 1 and return.
 *  4. When give0 is set: power, attack kind, offset and size of the damage volume; 41..45 and 47
 *     turn the push direction by a random side.
 *  5. The timer: mode 1 at zero.
 * Some cases are the same as others but stay apart: retail's four tables give them their own
 * blocks. */
__attribute__((section(".text.func_001B93E8")))
void func_001B93E8(cOmbe *self)
{
    float rate;
    int chk;

    rate = cEmManage_GetSpeedRate(&D_005864F0);
    self->base.unk531 = 2;
    if (self->give0 != 0 && self->give0->attacker != 0) {
        switch (self->kind) {
        case 2:
            OMBE_BURST(0xB8, 0x5);
        case 3:
            OMBE_BURST(0x58, 0x41);
        case 11:
        case 12:
        case 13:
            OMBE_EFFECT(0xAA, 2, self->base.pos);
            if (self->owner != 0) {
                OMBE_SE(1, GetSeqSEBase(self->owner) + 0x2A, (cObj *)self->owner);
                OMBE_SE(0, 0x133, 0);
            }
            self->base.mode = 1;
            return;
        case 14:
            OMBE_BURST(0xBC, 0x17);
        case 15:
            OMBE_BURST(0xBC, 0x19);
        case 18:
            OMBE_BURST(0x58, 0x41);
        case 19:
            OMBE_BURST(0x58, 0x41);
        case 25:
            OMBE_BURST(0xAE, 0x8);
        case 32:
            OMBE_BURST(0xAE, 0x8);
        case 20:
        case 21:
        case 22:
        case 23:
            OMBE_BURST(0x6F, 0x2);
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            OMBE_BURST(0xC8, 0x3);
        case 30:
            OMBE_EFFECT(0xC2, 4, self->base.pos);
            OMBE_SE(0, 2, 0);
            self->base.mode = 1;
            return;
        case 24:
            OMBE_EFFECT(0xAE, 8, self->base.pos);
            break;
        case 31:
            OMBE_EFFECT(0xC2, 0xE, self->base.pos);
            OMBE_SE(0, 2, 0);
            break;
        case 17:
            OMBE_EFFECT(0xBD, 3, self->base.pos);
            break;
        case 26:
        case 27:
        case 28:
            OMBE_BURST(0xAE, 0x8);
        case 4:
        case 16:
        case 29:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
            break;
        case 0:
        case 1:
        default:
            OMBE_BURST(0xA8, 0x10);
        }
    }

    chk = 1;
    switch (self->kind) {
    case 0:
    default:
        cOmbeFly_move(self, rate);
        break;
    case 30:
    case 31:
    case 32:
        cOmbeFly_move(self, rate);
        chk = 0;
        break;
    case 26:
        if (self->life > 0.0f) {
            cVec *pos;

            self->life -= rate;
            self->base.unk580.z += rate * 0.005f;
            if (self->base.unk580.z > 0.5f) {
                self->base.unk580.z = 0.5f;
            }
            pos = self->base.pos; /* read before the call (0x1B97AC) */
            if (capVu0MagnitudeSqXZ(&pos->x, &Getplayer()->pos->x) > 16.0f && self->life > 30.0f) {
                cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, rate * 0.09817477f);
            } else if (self->life > 30.0f) {
                self->life = 30.0f;
            }
            {
                cVec step;
                cVec ret_;
                float mtx[16];
                cVec tmp_;
                /* The homing step written out: retail copies step with operator='s self-check
                 * here (0x1B9884). t is declared ahead of s so that retail's registers come out,
                 * s2 for &tmp_ and s3 for &step (0x1B9820, 0x1B9858); declared where it is
                 * set, 11 words differ (of 2120). */
                cVec *t;
                cVec *s = &step;

                CVEC_ZERO(step);
                MtxInitRotY(mtx, self->base.rot.y);
                t = &tmp_;
                VU0_LQC2(4, &self->base.unk580, 0);
                VU0_SQC2_MEM(4, &tmp_, 0);
                cVec_applyMatrix(t, mtx);
                VU0_LQC2(4, t, 0);
                VU0_SQC2_MEM(4, &ret_, 0);
                CVEC_FROM_RET(*s);
                VU0_LQC2(4, s, 0);
                VU0_SQC2_MEM(4, &ret_, 0);
                VU0_VSCALE_XYZ_MEM(&ret_, 0, rate);
                VU0_LQC2(4, &ret_, 0);
                VU0_SQC2_MEM(4, &tmp_, 0);
                CVEC_ADD_TO(*self->base.pos, &tmp_);
            }
            chk = 0;
        } else {
            self->base.mode = 1;
            return;
        }
        break;
    case 27:
    case 28:
        if (self->life > 0.0f) {
            cVec *pos;

            self->life -= rate;
            self->base.unk580.z += rate * 0.005f;
            if (self->base.unk580.z > 0.5f) {
                self->base.unk580.z = 0.5f;
            }
            pos = self->base.pos;
            if (capVu0MagnitudeSqXZ(&pos->x, &Getplayer()->pos->x) > 16.0f && self->life > 30.0f) {
                cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, rate * 0.024543693f);
            } else if (self->life > 30.0f) {
                self->life = 30.0f;
            }
            {
                OMBE_HOME_STEP();
            }
            chk = 0;
        } else {
            self->base.mode = 1;
            return;
        }
        break;
    case 12:
    case 14:
        cOmbeFly_move(self, rate);
        self->bobAngle += rate * 0.5235988f;
        self->bobAngle = Adjust_theta(self->bobAngle);
        self->base.pos->y += capVu0Sin(self->bobAngle) * 0.02f * rate;
        break;
    case 11:
        if (self->life > 0.0f) {
            cVec *pos;

            self->life -= rate;
            pos = self->base.pos;
            if (capVu0MagnitudeSqXZ(&pos->x, &Getplayer()->pos->x) > 9.0f) {
                cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, rate * 0.15707964f);
            } else if (self->timer > 60.0f) {
                self->timer = 60.0f;
            }
            {
                OMBE_HOME_STEP();
            }
            self->bobAngle += rate * 0.2617994f;
            self->bobAngle = Adjust_theta(self->bobAngle);
            self->base.pos->y += capVu0Sin(self->bobAngle) * 0.1f * rate;
        } else {
            OMBE_BURST(0xAA, 2);
        }
        break;
    case 41:
    case 42:
    case 43:
    case 46:
    case 47:
        CVEC_ADD_TO(*self->base.pos, &self->base.unk580);
        break;
    case 4:
        cOmbeFly_move(self, rate);
        self->dropTimer -= rate;
        if (self->dropTimer <= 0.0f) {
            if (self->dropCount != 0) {
                cVecCtor ground;

                cVec_copy3(&ground, self->base.pos);
                ground.y = Pos_getGroundY(&ground);
                OMBE_EFFECT(0, 0x36, &ground);
                self->dropTimer = 3.0f;
                self->dropCount--;
            } else {
                self->base.mode = 1;
            }
        }
        break;
    case 16:
        cOmbeFly_move(self, rate);
        self->dropTimer -= rate;
        if (self->dropTimer <= 0.0f) {
            if (self->dropCount != 0) {
                cVecCtor ground;

                cVec_copy3(&ground, self->base.pos);
                ground.y = Pos_getGroundY(&ground);
                OMBE_EFFECT(0xBC, 0x1A, &ground);
                self->dropTimer = 3.0f;
                self->dropCount--;
            } else {
                self->base.mode = 1;
            }
        }
        break;
    case 24:
        cOmbeFly_move(self, rate);
        self->dropTimer -= rate;
        if (self->dropTimer <= 0.0f) {
            if (self->dropCount != 0) {
                cVecCtor ground;

                cVec_copy3(&ground, self->base.pos);
                ground.y = Pos_getGroundY(&ground);
                OMBE_EFFECT(0xAE, 7, &ground);
                self->dropTimer = 3.0f;
                self->dropCount--;
            } else {
                self->base.mode = 1;
            }
        }
        break;
    case 23: {
        float low;

        cOmbeFly_move(self, rate);
        low = Pos_getGroundY(self->base.pos) + 0.1f;
        if (self->base.pos->y - 2.0f < low) {
            self->base.pos->y = low;
        }
        self->dropTimer -= rate;
        if (self->dropTimer <= 0.0f) {
            cVecCtor ground;

            cVec_copy3(&ground, self->base.pos);
            ground.y = low - 0.1f;
            OMBE_EFFECT(0, 0x60, &ground);
            self->dropTimer = 5.0f;
        }
        break;
    }
    case 29:
        cOmbeFly_move(self, rate);
        break;
    case 17:
        self->base.unk580.y -= self->fallAccel * rate;
        cOmbeFly_move(self, rate);
        break;
    case 44:
    case 45:
        CVEC_ADD_TO(*self->base.pos, &self->base.unk580);
        self->dropTimer -= 1.0f;
        if (self->dropTimer <= 0.0f) {
            if (self->dropCount != 0) {
                cVecCtor ground;

                /* The height is found and not used (0x1BA0CC): no effect follows. */
                cVec_copy3(&ground, self->base.pos);
                ground.y = Pos_getGroundY(&ground);
                self->dropTimer = 3.0f;
                self->dropCount--;
            } else {
                self->base.mode = 1;
            }
        }
        break;
    case 1:
        if (self->life > 0.0f) {
            cVec *pos;

            self->life -= rate;
            self->base.unk580.z += rate * 0.005f;
            if (self->base.unk580.z > 0.2f) {
                self->base.unk580.z = 0.2f;
            }
            pos = self->base.pos;
            if (capVu0MagnitudeSqXZ(&pos->x, &Getplayer()->pos->x) > 16.0f) {
                cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, rate * 0.07853982f);
            }
            {
                OMBE_HOME_STEP();
            }
        } else {
            OMBE_BURST(0xA8, 0x10);
        }
        break;
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        chk = 0;
        break;
    }

    if (chk) {
        cVecCtor hit;

        if (ChkLine(&self->base.posA, self->base.pos, &hit, 0, 1, 0x13C, 0, 0, 0, 0, 0, 0, 1)) {
            switch (self->kind) {
            case 0:
            case 33:
            case 34:
            case 35:
            case 36:
            case 37:
            case 38:
            case 39:
            case 40:
            default:
                OMBE_EFFECT(0xA8, 0x10, &hit);
                break;
            case 2:
                OMBE_EFFECT(0xB8, 0x5, &hit);
                break;
            case 1:
                OMBE_EFFECT(0xA8, 0x10, &hit);
                break;
            case 3:
                OMBE_EFFECT(0x58, 0x41, &hit);
                break;
            case 11:
            case 12:
            case 13:
                OMBE_EFFECT(0xAA, 0x2, &hit);
                break;
            case 14:
                OMBE_EFFECT(0xBC, 0x17, &hit);
                break;
            case 15:
                OMBE_EFFECT(0xBC, 0x19, &hit);
                break;
            case 18:
                OMBE_EFFECT(0x58, 0x41, &hit);
                break;
            case 19:
                OMBE_EFFECT(0x58, 0x41, &hit);
                break;
            case 25:
                OMBE_EFFECT(0xAE, 0x8, &hit);
                break;
            case 20:
            case 21:
            case 22:
            case 23:
                OMBE_EFFECT(0x6F, 0x2, &hit);
                break;
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                OMBE_EFFECT(0xC8, 0x3, &hit);
                break;
            case 17:
                OMBE_EFFECT(0xBD, 0x3, &hit);
                break;
            case 26:
            case 27:
            case 28:
                OMBE_EFFECT(0x0, 0x3D, self->base.pos);
                break;
            case 41:
            case 42:
            case 43:
            case 47:
                OMBE_EFFECT(0x0, 0x3D, self->base.pos);
                break;
            case 4:
            case 16:
            case 24:
            case 29:
            case 30:
            case 31:
            case 32:
            case 44:
            case 45:
            case 46:
                break;
            }
            self->base.mode = 1;
            return;
        }
    }

    if (self->give0 != 0) {
        cVecCtor ofs;
        cVecCtor size;
        cVecCtor dir;

        OMBE_OFS(0.0f, -0.5f, 0.0f);
        OMBE_SIZE(0.5f, 1.0f, 0.5f);
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give0, 1);
        switch (self->kind) {
        case 0:
        default:
            OMBE_HIT(0x3C, 0x41);
            OMBE_SECOND();
            OMBE_OFS(0.0f, -1.0f, 0.0f);
            OMBE_SIZE(1.0f, 2.0f, 1.0f);
            break;
        case 2:
            OMBE_HIT(0x64, 0x41);
            OMBE_SECOND();
            OMBE_OFS(0.0f, -3.0f, 0.0f);
            OMBE_SIZE(2.0f, 6.0f, 1.0f);
            break;
        case 1:
            OMBE_HIT(0x3C, 0x41);
            OMBE_SECOND();
            OMBE_OFS(0.0f, -1.0f, 0.0f);
            OMBE_SIZE(1.0f, 2.0f, 1.0f);
            break;
        case 3:
            OMBE_HIT(0x1E, 0x41);
            OMBE_SECOND();
            OMBE_OFS(0.0f, -0.3f, 0.0f);
            OMBE_SIZE(0.3f, 0.6f, 0.3f);
            break;
        case 13:
            OMBE_HIT(0x3C, 0x3E);
            OMBE_SECOND();
            break;
        case 12:
            OMBE_HIT(0x28, 0x51);
            OMBE_SECOND();
            break;
        case 15:
            OMBE_HIT(0x3C, 0x3E);
            break;
        case 14:
            OMBE_HIT(0x28, 0x51);
            break;
        case 11:
            OMBE_HIT(0, 0x50);
            OMBE_SECOND();
            OMBE_OFS(0.0f, -1.0f, 0.0f);
            OMBE_SIZE(0.5f, 2.0f, 2.0f);
            break;
        case 16:
            OMBE_HIT(0x50, 0x41);
            OMBE_SECOND();
            break;
        case 18:
            OMBE_HIT(0x28, 0x41);
            cDamageGive_setParams(self->give0, 0xF0, 0);
            OMBE_SECOND();
            OMBE_OFS(0.0f, -0.3f, 0.0f);
            OMBE_SIZE(0.3f, 0.6f, 0.3f);
            break;
        case 19:
            OMBE_HIT(0x32, 0x41);
            OMBE_SECOND();
            break;
        case 20:
        case 21:
        case 22:
        case 23:
            OMBE_HIT(0x32, 0x41);
            OMBE_SECOND();
            break;
        case 5:
            OMBE_HIT(0x28, 0x41);
            OMBE_OFS(0.0f, -0.3f, 0.0f);
            OMBE_SIZE(0.3f, 0.6f, 0.3f);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            OMBE_HIT(0x28, 0x41);
            OMBE_OFS(0.0f, -0.3f, 0.0f);
            OMBE_SIZE(0.3f, 0.6f, 0.3f);
            break;
        case 30:
            OMBE_HIT(0x46, 0x41);
            OMBE_OFS(0.0f, -0.3f, 0.2f);
            OMBE_SIZE(0.6f, 0.6f, 0.6f);
            break;
        case 4:
            OMBE_HIT(0x28, 0x41);
            OMBE_SECOND();
            break;
        case 24:
            OMBE_HIT(0x3C, 0x41);
            OMBE_OFS(0.0f, -1.0f, 0.0f);
            OMBE_SIZE(0.5f, 3.0f, 1.0f);
            OMBE_SECOND();
            break;
        case 31:
            OMBE_HIT(0x64, 0x37);
            OMBE_OFS(0.0f, -1.0f, 0.0f);
            OMBE_SIZE(0.5f, 3.0f, 1.0f);
            OMBE_SECOND();
            break;
        case 26:
            OMBE_HIT(0x78, 0x41);
            OMBE_OFS(-0.3f, -1.0f, 0.0f);
            OMBE_SIZE(2.1f, 2.0f, 0.5f);
            OMBE_SECOND();
            break;
        case 27:
            OMBE_HIT(0xB4, 0x41);
            OMBE_OFS(-0.3f, -1.0f, 0.0f);
            OMBE_SIZE(2.1f, 2.0f, 0.5f);
            OMBE_SECOND();
            break;
        case 28:
            OMBE_HIT(0xB4, 0x41);
            OMBE_OFS(0.3f, -1.0f, 0.0f);
            OMBE_SIZE(2.1f, 2.0f, 0.5f);
            OMBE_SECOND();
            break;
        case 41:
            OMBE_SCATTER(0x1C, 0x5DC);
            cDamageGive_SetDmgGiveHitVecDir(self->give0, &self->base.rot);
            cVec_copy3(&dir, &self->base.rot);
            OMBE_TURN_DIR(0.2617994f);
            OMBE_OFS(0.0f, -2.0f, 0.0f);
            OMBE_SIZE(2.0f, 4.0f, 2.0f);
            break;
        case 42:
        case 43:
            OMBE_SCATTER(0x1C, 0x7D0);
            cDamageGive_SetDmgGiveHitVecDir(self->give0, &self->base.rot);
            cVec_copy3(&dir, &self->base.rot);
            OMBE_TURN_DIR(0.17453292f);
            OMBE_OFS(0.0f, -2.0f, 0.0f);
            OMBE_SIZE(2.0f, 4.0f, 2.0f);
            break;
        case 47:
            OMBE_SCATTER(0x27, 0x118);
            cVec_copy3(&dir, &self->base.rot);
            OMBE_TURN_DIR(0.17453292f);
            OMBE_OFS(0.0f, -2.0f, 0.0f);
            OMBE_SIZE(2.0f, 4.0f, 2.0f);
            break;
        case 44:
            OMBE_SCATTER(0x27, 0x50);
            cVec_copy3(&dir, &self->base.rot);
            OMBE_TURN_DIR(0.17453292f);
            OMBE_OFS(0.0f, -1.5f, 0.0f);
            OMBE_SIZE(0.7f, 3.0f, 2.0f);
            break;
        case 45:
            OMBE_SCATTER(0x27, 0xC8);
            cVec_copy3(&dir, &self->base.rot);
            OMBE_TURN_DIR(0.17453292f);
            OMBE_OFS(0.0f, -1.5f, 0.0f);
            OMBE_SIZE(1.5f, 3.0f, 2.0f);
            break;
        case 46:
            OMBE_SCATTER(0x27, 0x8C);
            cVec_copy3(&dir, &self->base.rot);
            cDamageGive_SetDmgGiveHitVecDir(self->give0, &dir);
            OMBE_OFS(0.0f, -0.5f, 0.0f);
            OMBE_SIZE(6.0f, 1.0f, 2.0f);
            break;
        case 25:
            OMBE_HIT(0x3C, 0x41);
            OMBE_OFS(0.0f, -0.3f, 0.0f);
            OMBE_SIZE(5.0f, 0.6f, 1.0f);
            break;
        case 32:
            OMBE_HIT(0x64, 0x37);
            OMBE_OFS(0.0f, -0.3f, 0.0f);
            OMBE_SIZE(5.0f, 0.6f, 1.0f);
            break;
        case 29:
            OMBE_HIT(0x28, 0x37);
            OMBE_SECOND();
            OMBE_SIZE(1.0f, 0.5f, 0.5f);
            break;
        case 17:
            OMBE_HIT(0, 0x4D);
            OMBE_SIZE(1.0f, 0.5f, 1.0f);
            break;
        case 33:
            OMBE_HIT(0xC8, 0x3E);
            OMBE_OFS(0.0f, 0.0f, 0.0f);
            OMBE_SIZE(7.0f, 2.0f, 25.0f);
            break;
        case 34:
            OMBE_HIT(0xC8, 0x3E);
            OMBE_OFS(0.0f, 0.0f, 0.0f);
            OMBE_SIZE(7.0f, 2.0f, 55.0f);
            break;
        case 35:
            func_001FD988((cDamageUnit *)self->give0, 1);
            self->give0->power = 0x78;
            self->give0->kind = 0x3E;
            OMBE_OFS(0.0f, 0.0f, 0.0f);
            OMBE_SIZE(5.0f, 2.0f, 5.0f);
            break;
        case 36:
            OMBE_HIT(0x78, 0x3E);
            OMBE_OFS(4.0f, 0.0f, 0.0f);
            OMBE_SIZE(6.0f, 2.0f, 8.0f);
            break;
        case 37:
            OMBE_HIT(0x50, 0x3E);
            OMBE_OFS(0.0f, 0.0f, 0.0f);
            OMBE_SIZE(3.0f, 2.0f, 3.0f);
            break;
        case 38:
            OMBE_HIT(0x50, 0x3E);
            OMBE_OFS(1.0f, 1.0f, 0.0f);
            OMBE_SIZE(4.0f, 2.0f, 4.0f);
            break;
        case 39:
        case 40:
            OMBE_HIT(0x64, 0x3E);
            OMBE_OFS(0.0f, 0.0f, 0.0f);
            OMBE_SIZE(8.0f, 2.0f, 10.0f);
            break;
        }
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give0, &ofs);
        ForwardEventToList_1FD820(self->give0, &size);
    }
    self->timer -= rate;
    if (self->timer <= 0.0f) {
        self->base.mode = 1;
    }
}

}
