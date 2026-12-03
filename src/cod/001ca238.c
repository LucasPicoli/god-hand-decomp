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

extern void KillEffect(const cObj *owner, int id, int mode);

#define THROW_KIND_BIG     0x37E     /* actorId of the weapon with the big trail */
#define THROW_KIND_QUIET   0x3AE     /* actorId of the weapon that keeps its trail at the burst */
#define THROW_BURST_WAIT   30
#define THROW_HIT_KIND     0x37
#define THROW_HIT_POWER    10
#define THROW_HIT_RADIUS   0.3f

/* Thrown weapon steps. 0: start the trail effects (one, 0xBD/0x1F, for actor
 * 0x37E, two, 0x58/0x51 and 0x58/0x53, otherwise), set unk531 to 2 and face along vel.
 * 1: move by vel each frame, arm the hit volume and let the enemy manager
 * note where it is around the player (func_00292F70); a wall (the weapon
 * stops on it) or the end of its 90-frame life goes to 2; on a wall hit the
 * hit volume is still armed and life counts down that frame. 2: drop the trail
 * (but for actor 0x3AE), burst and play the sound. 3: after 30 frames, leave
 * the steps for mode 1. Other steps do nothing. */
__attribute__((section(".text.func_001CA238")))
void func_001CA238(cOmWeapon *self)
{
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cVec to;
    cVec from;
    cVec hit;
    cVec step;
    cVec scaled;

    CVEC_ZERO(to);
    CVEC_COPY(from, self->base.pos);
    CVEC_ZERO(hit);
    switch (self->base.step) {
    case 0:
        if (self->base.actorId == THROW_KIND_BIG) {
            SetEffect(0xBD, 0x1F, (cObj *)self, 0, 8, EFFECT_FOLLOW_OWNER);
        } else {
            SetEffect(0x58, 0x51, (cObj *)self, 0, 8, EFFECT_FOLLOW_OWNER);
            SetEffect(0x58, 0x53, (cObj *)self, 0, 8, EFFECT_FOLLOW_OWNER);
        }
        {
            float len;

            /* __builtin_sqrtf is a sqrtf call behind a NaN check here, 18 words off */
            FPU_SQRT_S(len, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
            self->base.rot.x = -capVu0Atan2(self->vel.y, len);
        }
        self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
        self->life = 90.0f;
        self->base.unk531 = 2;
        self->base.step++;
        self->base.rot.z = 0.0f;
        /* fall through */
    case 1:
        {
            cVec *pScaled = &scaled; /* bound before the copies, where retail takes the address; &scaled there is 2 words off */

            CVEC_COPY(scaled, &self->vel);
            CVEC_MUL_SCALAR(scaled, rate);
            CVEC_COPY(step, pScaled);
        }
        CVEC_ADD_TO(*self->base.pos, &step);
        cVec_copy3(&to, self->base.pos);
        if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
            cVec_copy3(self->base.pos, &hit);
            self->base.step = 2;
        }
        func_001FD988((cDamageUnit *)self->give, 1);
        self->give->kind = THROW_HIT_KIND;
        self->give->power = THROW_HIT_POWER;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 1);
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give, self->giveNode, THROW_HIT_RADIUS);
        {
            /* one load of the give pointer, as retail */
            cDamageGive *give = self->give;
            give->unk44 = 0xFF;
            give->unk40 = 0;
        }
        cDamageGive_SetDmgGiveHitVec(self->give, &self->vel);
        func_00292F70(&D_005864F0, self->base.pos);
        self->life -= rate;
        if (self->life <= 0.0f)
            self->base.step = 2;
        break;
    case 2:
        if (self->base.actorId != THROW_KIND_QUIET)
            KillEffect((cObj *)self, 8, 2);
        SetEffectPos(0x58, 0x52, 0, self->base.pos, 1.0f, -1);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x101, (cObj *)self, 0, 0, 0, 0);
        self->base.unk568 = THROW_BURST_WAIT;
        self->base.step++;
        /* fall through */
    case 3:
        if (--self->base.unk568 <= 0) {
            self->base.mode = 1;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    }
}
