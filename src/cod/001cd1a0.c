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
#include "godhand/player.h"
#include "godhand/sceVu0.h"

/* weapon ids with a stronger hit */
#define SPIN_KIND_A        0x3B9
#define SPIN_KIND_B        0x3BA

/* Length of v. The helper is our guess, as in 001329c0.c: with the expression written at the call,
 * 65 words differ (of 386); retail forms &dir again for each use (0x1CD358, 0x1CD3C0, 0x1CD448). */
static __inline__ float cVec_length(cVec *v)
{
    return __builtin_sqrtf(capVu0LengthSq(v));
}

/* A thrown weapon that rises while it closes in on the player, then falls. Step 0 turns it along
 * vel and sets 500 frames of life and 180 of rising. Step 1 spins child 0 by rate * 50 degrees and
 * moves the weapon toward the player's x and z, rate * 0.5 a frame, or puts it there when it is
 * nearer than that; it rises by rate up to 20 above the player, and the step goes to 2 when the
 * 180 frames run out. Step 2 plays the throw sound again. Step 3 spins child 0 and lowers the
 * weapon by rate * 0.5; a line hit moves it to the hit point and breaks it with a sound and an
 * effect. Step 3 also arms both hit volumes (the first by actor id) and breaks the weapon when its
 * life runs out. Steps 1 and 3 pass the position to func_00292F70. Any other step does nothing.
 * Row 14 of the phase table D_003BDE98 (function word at 0x3BDF0C). */
__attribute__((section(".text.func_001CD1A0")))
void func_001CD1A0(cOmWeapon *self)
{
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cGameObj *pl = Getplayer();
    cVec to;
    cVec from;
    cVec hit;
    int frame[4];   /* cOmBase_childAt's dead count store (0x1CD204) */
    cVec dir;
    CVEC_TEMPS;
    cParts *part;
    float len;
    float move;

    CVEC_ZERO(to);
    CVEC_COPY(from, self->base.pos);
    CVEC_ZERO(hit);
    part = cOmBase_childAt(&self->base, frame, 0);
    CVEC_ZERO(dir);
    switch (self->base.step) {
    case 0:
        /* the length is computed and never used, as in retail (0x1CD274); with
         * __builtin_sqrtf, 394 for 386 instructions */
        FPU_SQRT_S(len, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
        self->base.rot.x = 0.0f;
        self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
        self->life = 500.0f;
        self->base.unk568 = 1;
        self->base.rot.z = 0.0f;
        self->fallVel = 180.0f;     /* here the frames left to rise */
        self->base.unk531 = 2;
        /* (cObj *): the weapon starts with cObj's fields (cOmBase.h, cObjBase.h) */
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xA2, (cObj *)self, 0, 0, 0, 0);
        self->base.step++;
        /* fall through */
    case 1:
        if (part != 0)
            part->rot.x += rate * 0.87266463f;
        self->fallVel -= rate;
        if (self->fallVel <= 0.0f)
            self->base.step++;
        {
            /* units per frame. The local is our guess: with 0.5f in the product, 3 words differ
             * (of 386), &tmp_ in $s2 for retail's $s0 (0x1CD348) */
            float speed = 0.5f;

            CVEC_SUB(pl->pos, self->base.pos);
            dir.x = ret_.x;
            dir.z = ret_.z;
            dir.y = 0.0f;
            len = cVec_length(&dir);
            move = rate * speed;
            if (move < len) {
                cVec_unitOf(&tmp_, &dir);
                CVEC_COPY(ret_, &tmp_);
                cVec_copy3(&dir, &ret_);
                CVEC_MUL_SCALAR(dir, move);
                CVEC_ADD_TO(*self->base.pos, &dir);
            } else {
                self->base.pos->x = pl->pos->x;
                self->base.pos->z = pl->pos->z;
            }
        }
        self->base.pos->y += rate;
        {
            float top = pl->pos->y + 20.0f;
            if (top < self->base.pos->y)
                self->base.pos->y = top;
        }
        func_00292F70(&D_005864F0, self->base.pos);
        break;
    case 2:
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xA2, (cObj *)self, 0, 0, 0, 0);
        self->base.step++;
        /* fall through */
    case 3:
        if (part != 0)
            part->rot.x += rate * 0.87266463f;
        self->base.pos->y -= rate * 0.5f;
        cVec_copy3(&to, self->base.pos);
        if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
            cVec_copy3(self->base.pos, &hit);
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xA0, (cObj *)self, 0, 0, 0, 0);
            SetEffectPos(0x69, 0xC, 0, self->base.pos, 1.0f, -1);
            cOmWeapon_SetBreak(self);
        }
        if (self->give != 0) {
            /* (cDamageUnit *): a give starts with cDamageUnit's fields (cDamageGive.h) */
            func_001FD988((cDamageUnit *)self->give, 1);
            switch (self->base.actorId) {
            /* the held torch, as any other weapon; the label gives retail's < 0x3BA test
             * (0x1CD63C), and which id it names is our guess */
            case 0x3B7:
            default:
                self->give->kind = 0x37;
                self->give->power = 0x3C;
                break;
            case SPIN_KIND_A:
                self->give->kind = 0x3E;
                self->give->power = 0x50;
                break;
            case SPIN_KIND_B:
                self->give->kind = 0x3E;
                self->give->power = 0x64;
                break;
            }
            cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 1);
            cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give, self->giveNode, 0.3f);
            {   /* one load of self->give for both stores (0x1CD6A8) */
                cDamageGive *give = self->give;
                give->unk40 = -1;
                give->unk44 = 0;
            }
            cDamageGive_SetDmgGiveHitVec(self->give, &self->vel);
        }
        if (self->give2 != 0) {
            func_001FD988((cDamageUnit *)self->give2, 0);
            self->give2->kind = 0x2F;
            self->give2->power = 0x64;
            cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give2, 1);
            cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give2, self->giveNode, 0.5f);
            {   /* and of self->give2 (0x1CD710) */
                cDamageGive *give = self->give2;
                give->unk40 = -1;
                give->unk44 = 0;
            }
            cDamageGive_SetDmgGiveHitVec(self->give2, &self->vel);
        }
        func_00292F70(&D_005864F0, self->base.pos);
        self->life -= rate;
        if (self->life <= 0.0f) {
            cOmWeapon_SetBreak(self);
            SetEffectPos(0x69, 0xC, 0, self->base.pos, 1.0f, -1);
        }
        break;
    }
}
