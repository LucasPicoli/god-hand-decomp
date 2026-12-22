/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmWeapon.h"
#include "godhand/cDamageGive.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/effectPos.h"
#include "godhand/cCamera.h"
#include "godhand/player.h"
#include "godhand/pl00.h"
#include "godhand/sceVu0.h"

/* A weapon flying along vel.
 * Step 0: fallVel 10 (0 for kind 0x3AF). Kinds 0x36D, 0x377, 0x378, 0x3AA and 0x3AB pitch along
 * vel, fly 1.5 times faster, set stepArg and set fallVel 999 (0x1CBB90, 0x1CBBE8); 0x37C
 * pitches the same way, sets stepArg and fallVel 999 and starts effect 0x68 (0x1CBC30,
 * 0x1CBC3C); the rest face along vel with stepArg 0 (0x1CBB70). Then life 90 and step 1.
 * Step 1: a sound by kind every fifth call, every 10,000th with stepArg set (0x1CBC6C..
 * 0x1CBC94); part 0 spins about x, or about z for the pitched kinds with stepArg set; the weapon
 * moves by vel * rate.
 * - A hit on the move (ChkLine, 0x1CBED0) puts it 0.8 back from the hit along -vel (0x1CBFB0).
 *   A line up from 0.5 under it to 0.5 over it (0x1CC0A8) that hits sets overhead and puts y
 *   0.5 under the hit; a line down (0x1CC158) that hits keeps y at least 0.3 over it. Then a
 *   hit sound by kind and cOmWeapon_setFall (0x1CC24C), whose upward fallSpeed 0.065 becomes
 *   -0.013 when overhead is set (0x1CC26C). Kind 0x37C instead plays sound 2, goes to step 2
 *   and starts effect 0x12 (0x1CC370).
 * - No hit: the water check (0x1CC270); fallVel counts down by rate, and once it is spent vel.y
 *   drops by rate * 0.013 (0x1CC2A0).
 *   Once the hit volume has struck something (give->attacker, 0x1CC2C0), kinds 0x363 and 0x3B7
 *   play sound 0x137, and the weapon breaks, or kind 0x37C goes to step 2 as above. Otherwise
 *   the volume is armed with a power by kind from the player's unk600 (0x1CC3D8), and the
 *   weapon returns to mode 1 when life runs out.
 * Step 2 (0x1CC56C): life 2, then step 3: the volume armed with radius 8 and power 80 times the
 * player's unk600 until life runs out. */
__attribute__((section(".text.func_001CBA28")))
void func_001CBA28(cOmWeapon *self)
{
    /* Getplayer returns a cGameObj * (player.h:31); retail reads pl00's unk600 (0x1CC400) */
    pl00 *pl = (pl00 *)Getplayer();
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cVec to;
    cVec from;
    cVec hit;
    int frame[4];   /* retail stores partNum here and never reads it (0x1CBA90) */
    cVec back;
    CVEC_TEMPS;
    cOmBase *part;

    CVEC_ZERO(to);
    CVEC_COPY(from, self->base.pos);
    CVEC_ZERO(hit);
    part = cOmBase_childAt(&self->base, frame, 0);
    CVEC_ZERO(back);
    switch (self->base.step) {
    case 0:
        {
            float len;

            self->fallVel = 10.0f;
            if (self->base.actorId == 0x3AF)
                self->fallVel = 0.0f;
            FPU_SQRT_S(len, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
            switch (self->base.actorId) {
            default:
                self->base.rot.x = 0.0f;
                self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
                self->base.rot.z = 0.0f;
                self->base.stepArg = 0;
                break;
            case 0x36D:
            case 0x377:
            case 0x378:
            case 0x3AA:
            case 0x3AB:
                self->base.rot.x = -capVu0Atan2(self->vel.y, len);
                self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
                self->base.rot.z = 0.0f;
                CVEC_MUL_SCALAR(self->vel, 1.5f);
                self->base.stepArg = 1;
                self->fallVel = 999.0f;
                break;
            case 0x37C:
                self->base.rot.x = -capVu0Atan2(self->vel.y, len);
                self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
                self->base.rot.z = 0.0f;
                self->base.stepArg = 1;
                self->fallVel = 999.0f;
                /* (cObj *): the weapon starts with cObj's fields (cOmBase.h:37, cObjBase.h:104) */
                SetEffect(0, 0x68, (cObj *)self, 0, 8, EFFECT_FOLLOW_OWNER);
                break;
            }
        }
        self->base.unk568 = 1;
        self->life = 90.0f;
        self->base.unk531 = 2;
        self->base.step++;
        /* fall through */
    case 1:
        if (self->base.unk568 > 0) {
            self->base.unk568--;
        } else {
            /* two stores: a ?: is 9 words off */
            if (self->base.stepArg != 0)
                self->base.unk568 = 9999;
            else
                self->base.unk568 = 4;
            switch (self->base.actorId) {
            case 0x361:     /* no code of its own; the label gives retail's table base (0x1CBC9C) */
            default:
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x12F, (cObj *)self, 0, 0, 0, 0);
                break;
            case 0x362:
            case 0x375:
            case 0x3A8:
            case 0x3A9:
            case 0x3AD:
            case 0x3AE:
            case 0x3B4:
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x130, (cObj *)self, 0, 0, 0, 0);
                break;
            case 0x3B7:
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x23, (cObj *)self, 0, 0, 0, 0);
                break;
            case 0x3AF:
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xD5, (cObj *)self, 0, 0, 0, 0);
                break;
            case 0x36D:
            case 0x377:
            case 0x378:
            case 0x3AA:
            case 0x3AB:
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x12F, (cObj *)self, 0, 0, 0, 0);
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x132, (cObj *)self, 0, 0, 0, 0);
                break;
            }
        }
        if (self->base.stepArg == 0) {
            if (part != 0) {
                part->rot.x += rate * 0.87266463f;
                part->rot.x = Adjust_theta(part->rot.x);
            }
        } else {
            switch (self->base.actorId) {
            case 0x36D:
            case 0x377:
            case 0x378:
            case 0x3AA:
            case 0x3AB:
                if (part != 0) {
                    part->rot.z += rate * 0.87266463f;
                    part->rot.z = Adjust_theta(part->rot.z);
                }
                break;
            }
        }
        {
            /* &tmp_ bound before the copy, as in 001ccde0.c:67; &tmp_ by name is 17 words off */
            cVec *t = &tmp_;

            CVEC_COPY(tmp_, &self->vel);
            CVEC_MUL_SCALAR(tmp_, rate);
            CVEC_COPY(ret_, t);
        }
        CVEC_ADD_TO(*self->base.pos, &ret_);
        cVec_copy3(&to, self->base.pos);
        if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
            int overhead = 0;

            {
                /* loaded before the copy (0x1CBEE0); the literal in the macro is 5 words off */
                float k = -1.0f;

                CVEC_COPY(tmp_, &self->vel);
                CVEC_MUL_SCALAR(tmp_, k);
                CVEC_COPY(ret_, &tmp_);
            }
            cVec_copy3(&back, &ret_);
            cVec_unitOf(&tmp_, &back);
            CVEC_COPY(ret_, &tmp_);
            cVec_copy3(&back, &ret_);
            {
                /* the sum's &back, bound before the scale (0x1CBF98): 15 words off without */
                cVec *b = &back;

                CVEC_MUL_SCALAR(back, 0.8f);
                CVEC_ADD(&hit, b);
            }
            CVEC_PUT(self->base.pos, ret_);
            cVec_copy3(&to, self->base.pos);
            cVec_copy3(&from, self->base.pos);
            from.y -= 0.5f;
            to.y += 0.5f;
            if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
                overhead = 1;
                self->base.pos->y = hit.y - 0.5f;
            }
            cVec_copy3(&to, self->base.pos);
            cVec_copy3(&from, self->base.pos);
            from.y += 0.5f;
            to.y -= 0.5f;
            if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
                float y = hit.y + 0.3f;

                if (self->base.pos->y < y)
                    self->base.pos->y = y;
            }
            switch (self->base.actorId) {
            case 0x361:     /* no code of its own; the label gives retail's table base (0x1CC198) */
            default:
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x115, (cObj *)self, 0, 0, 0, 0);
                break;
            case 0x362:
            case 0x36D:
            case 0x375:
            case 0x377:
            case 0x378:
            case 0x3A8:
            case 0x3A9:
            case 0x3AA:
            case 0x3AB:
            case 0x3AD:
            case 0x3AE:
            case 0x3B4:
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x116, (cObj *)self, 0, 0, 0, 0);
                break;
            case 0x363:
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x11E, (cObj *)self, 0, 0, 0, 0);
                break;
            case 0x380:
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xEA, (cObj *)self, 0, 0, 0, 0);
                break;
            case 0x3AF:
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xD4, (cObj *)self, 0, 0, 0, 0);
                break;
            case 0x3B7:
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x27, (cObj *)self, 0, 0, 0, 0);
                break;
            case 0x37C:
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 2, (cObj *)self, 0, 0, 0, 0);
                self->base.step = 2;
                SetEffectPos(0, 0x12, 0, self->base.pos, 1.0f, -1);
                return;
            }
            cOmWeapon_setFall(self);
            if (overhead)
                self->fallSpeed = -0.013f;
            return;
        }
        LineObj_checkWaterHit(self);
        if (self->fallVel > 0.0f)
            self->fallVel -= rate;
        else
            self->vel.y -= rate * 0.013f;
        if (self->give->attacker != 0) {
            if (self->base.actorId == 0x363 || self->base.actorId == 0x3B7)
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x137, (cObj *)self, 0, 0, 0, 0);
            if (self->base.actorId != 0x37C) {
                cOmWeapon_SetBreak(self);
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 2, (cObj *)self, 0, 0, 0, 0);
                self->base.step = 2;
                SetEffectPos(0, 0x12, 0, self->base.pos, 1.0f, -1);
            }
            return;
        }
        /* (cDamageUnit *): the give starts with cDamageUnit's fields (cDamageGive.h:20) */
        func_001FD988((cDamageUnit *)self->give, 0);
        self->give->kind = 0x33;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give, self->giveNode, 0.8f);
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 1);
        /* one load of give for both stores (0x1CC3C4, 0x1CC3C8); through self->give each time
         * gives 785 for 783 instructions */
        {
            cDamageGive *give = self->give;
            give->unk40 = -1;
            give->unk44 = 0;
        }
        cDamageGive_SetDmgGiveHitVec(self->give, &self->vel);
        switch (self->base.actorId) {
        case 0x361:     /* no code of its own; the label gives retail's table base (0x1CC3D8) */
        default:
            self->give->power = pl->unk600 * 70.0f;
            /* here, in each case below and in step 3: one load of give for both stores (0x1CC54C,
             * 0x1CC550); through self->give each time gives 786 for 783 instructions */
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x111;
                give->unk40 = 0;
            }
            break;
        case 0x362:
        case 0x37B:
        case 0x390:
        case 0x3A9:
            self->give->power = pl->unk600 * 53.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x112;
                give->unk40 = 0;
            }
            break;
        case 0x3A8:
            self->give->power = pl->unk600 * 105.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x112;
                give->unk40 = 0;
            }
            break;
        case 0x3AD:
        case 0x3AE:
        case 0x3B4:
            self->give->power = pl->unk600 * 105.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x112;
                give->unk40 = 0;
            }
            break;
        case 0x3AA:
        case 0x3AB:
            self->give->power = pl->unk600 * 70.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0xF0;
                give->unk40 = 0;
            }
            break;
        case 0x36D:
            self->give->power = pl->unk600 * 175.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0xF0;
                give->unk40 = 0;
            }
            break;
        case 0x375:
        case 0x377:
        case 0x378:
            self->give->power = pl->unk600 * 175.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0xF0;
                give->unk40 = 0;
            }
            break;
        case 0x363:
            self->give->power = pl->unk600 * 88.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x11D;
                give->unk40 = 0;
            }
            break;
        case 0x3B7:
            self->give->power = pl->unk600 * 70.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x11D;
                give->unk40 = 0;
            }
            break;
        case 0x380:
            self->give->power = pl->unk600 * 14.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x11D;
                give->unk40 = 0;
            }
            break;
        case 0x368:
            self->give->power = pl->unk600 * 105.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x111;
                give->unk40 = 0;
            }
            break;
        case 0x379:
            self->give->kind = 0x35;
            self->give->power = pl->unk600 * 105.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x12B;
                give->unk40 = 0;
            }
            break;
        case 0x3AF:
            self->give->kind = 0x32;
            self->give->power = 3;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x11D;
                give->unk40 = 0;
            }
            break;
        case 0x37C:
            self->give->power = pl->unk600 * 500.0f;
            {
                cDamageGive *give = self->give;
                give->unk44 = 0x123;
                give->unk40 = 0;
            }
            break;
        }
        self->life -= rate;
        if (self->life <= 0.0f) {
            self->base.stepArg = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.mode = 1;
        }
        break;
    case 2:
        self->life = 2.0f;
        self->base.step++;
        /* fall through */
    case 3:
        func_001FD988((cDamageUnit *)self->give, 0);
        self->give->kind = 0x33;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give, self->giveNode, 8.0f);
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 1);
        /* one load of give for both stores (0x1CC5C8, 0x1CC5CC), as above */
        {
            cDamageGive *give = self->give;
            give->unk40 = -1;
            give->unk44 = 0;
        }
        cDamageGive_SetDmgGiveHitVec(self->give, &self->vel);
        self->give->power = pl->unk600 * 80.0f;
        {
            cDamageGive *give = self->give;
            give->unk44 = 0x123;
            give->unk40 = 0;
        }
        self->life -= rate;
        if (self->life <= 0.0f) {
            self->base.stepArg = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.mode = 1;
        }
        break;
    }
}
