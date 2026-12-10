/* sn-2.95.3-136 matched TU. */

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

/* 0x658: the second hit volume; cOmWeapon.h names 0x658 unk658, the field goes in when the header
 * is next edited */
#define COMWEAPON_GIVE2(self) (*(cDamageGive **)((char *)(self) + 0x658))

#define SPIN_KIND_A        0x3B9
#define SPIN_KIND_B        0x3BA

/* Spinning thrown weapon. 0: face along vel, life 150, play the throw sound.
 * 1: spin part 0 by rate * 50 degrees, move by vel; a wall hit breaks it
 * with a sound and an effect. Arm both hit volumes (the first by actor kind),
 * note the position for the enemy manager, and break when life runs out. */
__attribute__((section(".text.cOmWeapon_moveSpinThrow")))
void cOmWeapon_moveSpinThrow(cOmWeapon *self)
{
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cVec to;
    cVec from;
    cVec hit;
    int frame[4];   /* the child accessor's copy of partNum lands here */
    cVec step;
    cVec scaled;
    cOmBase *part;
    int cnt;

    CVEC_ZERO(to);
    CVEC_COPY(from, self->base.pos);
    CVEC_ZERO(hit);
    if ((frame[0] = cnt = self->base.partNum) != 0)
        part = self->base.children[0];
    else
        part = 0;
    switch (self->base.step) {
    case 0:
        {
            float len;

            /* the length is computed and never used, as in retail */
            FPU_SQRT_S(len, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
            self->base.rot.x = 0.0f;
        }
        self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
        self->life = 150.0f;
        self->base.unk568 = 1;
        self->base.unk531 = 2;
        self->base.rot.z = 0.0f;
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xA2, (cObj *)self, 0, 0, 0, 0);
        self->base.step++;
        /* fall through */
    case 1:
        if (part != 0)
            part->rot.x += rate * 0.87266463f;
        {
            cVec *pScaled = &scaled;

            CVEC_COPY(scaled, &self->vel);
            CVEC_MUL_SCALAR(scaled, rate);
            CVEC_COPY(step, pScaled);
        }
        CVEC_ADD_TO(*self->base.pos, &step);
        cVec_copy3(&to, self->base.pos);
        if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
            cVec_copy3(self->base.pos, &hit);
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xA0, (cObj *)self, 0, 0, 0, 0);
            SetEffectPos(0x69, 0xC, 0, self->base.pos, 1.0f, -1);
            cOmWeapon_SetBreak(self);
        }
        if (self->give != 0) {
            func_001FD988((cDamageUnit *)self->give, 1);
            switch (self->base.actorId) {
            case 0x3B7:     /* no weapon has this id; the label gives retail's < 0x3BA test */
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
            {
                cDamageGive *give = self->give;
                give->unk40 = -1;
                give->unk44 = 0;
            }
            cDamageGive_SetDmgGiveHitVec(self->give, &self->vel);
        }
        if (COMWEAPON_GIVE2(self) != 0) {
            func_001FD988((cDamageUnit *)COMWEAPON_GIVE2(self), 0);
            COMWEAPON_GIVE2(self)->kind = 0x2F;
            COMWEAPON_GIVE2(self)->power = 0x64;
            cDamageUnit_SetDamageCollActive((cDamageUnit *)COMWEAPON_GIVE2(self), 1);
            cDamageUnit_SetDamageCollRadius((cDamageUnit *)COMWEAPON_GIVE2(self), self->giveNode,
                                            0.5f);
            {
                cDamageGive *give = COMWEAPON_GIVE2(self);
                give->unk40 = -1;
                give->unk44 = 0;
            }
            cDamageGive_SetDmgGiveHitVec(COMWEAPON_GIVE2(self), &self->vel);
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
