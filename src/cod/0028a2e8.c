/* sn-2.95.3-136 matched TU. */
#include "godhand/cEma5.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/cModel.h"
#include "godhand/cOmBase.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/vu0.h"

extern struct cGameObj *func_00291010(cEmManage *self, cVec *pos, float dir, float range, float angle, void *skip, int mode, int arg4);

/* Takes the hit in damageTake. It returns at once when hp is 0 or less, when
 * there is no take record, when the take's hitFlags bit 0 is clear, or while
 * the enemy still flashes. A hit from the player sets bit 0x40 in the
 * flag word when func_00291010 finds nothing within 10 around the enemy.
 * Then it loses five times the hit's power in hp, plays the hit sound and the
 * effect on child 4, flashes for 3 frames and goes to mode 2 when hp runs out,
 * mode 1 otherwise. */
__attribute__((section(".text.func_0028A2E8")))
void func_0028A2E8(cEma5 *self)
{
    cDamageTake *take;
    int hp;
    cOmBase *part;

    if (self->base.hp <= 0)
        return;
    take = self->damageTake;
    if (take == 0)
        return;
    {
        long f = (unsigned int)take->hitFlags; /* lwu + andi; testing hitFlags directly is 1 word off */
        if (!(f & 1))
            return;
    }
    if (self->base.hitFlash > 0.0f)
        return;
    if (take->attacker != 0 && take->attacker->actorId == ACTOR_PLAYER) {
        cVec pos;
        VU0_LQC2(4, self->base.pos, 0);
        VU0_SQC2_MEM(4, &pos, 0);
        if (func_00291010(&D_005864F0, &pos, self->base.rot.y, 10.0f, 3.1415927f, 0, 1, 0) == 0) {
            self->flags |= 0x40;   /* unnamed bit, see cEma5.flags */
        }
    }
    hp = self->base.hp;
    hp -= self->damageTake->power * 5; /* retail reloads damageTake; take->power is 14 words off */
    if (hp <= 0)
        hp = 0;
    if (hp >= self->base.hpMax)
        self->base.hp = self->base.hpMax;
    else
        self->base.hp = hp;
    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 10, (cObj *)&self->base, 0, 0, 0, 0);
    {
        /* 12 bytes at sp+0x0 for cOmBase_childAt's dead store (sw at 0x28A424); at function scope 14 words off */
        int frame[3];
        part = cOmBase_childAt((cOmBase *)&self->base, frame, 4);
    }
    if (part != 0) {
        SetEffectPos(0x58, 0x10, 0, part->pos, 1.0f, -1);
    }
    self->base.hitFlash = 3.0f;
    if (hp <= 0) {
        self->base.mode = 2;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
    } else {
        self->base.mode = 1;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
}
