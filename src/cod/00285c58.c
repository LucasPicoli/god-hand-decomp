/* sn-2.95.3-136 matched TU. */
#include "godhand/cEma2.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/cDamageUnit.h"

/* Enemy hit reaction. Does nothing when hp is already 0 or less, when there is no take record,
 * when its hitFlags bit 0 is clear, or while the enemy still flashes from an earlier hit.
 * Otherwise it flashes for 3 frames, 15 for a hit kind outside 0x01-0x36 (or 0x24, 0x28); a hit of
 * those kinds, or from the player, sets flags bit 0x40 when unk15C0 is 0 or less. It takes five
 * times the hit's power off hp, plays the hit sound and the effect on child 4, and an attacker
 * with id 0x200-0x2FF makes the flash 8 frames. Then it goes to mode 2 (down) when hp runs out,
 * mode 1 (hurt) otherwise, at step 0 and phase 1 when seqFlags GAMEOBJ_MOTION_LOOP (0x2) is set
 * (for mode 1 also EMA2_F_SELF_HIT), else phase 0. Retail reads the attacker's actorId for the
 * 8-frame test without a null test (0x285DFC), so a hit with no attacker reads through a null
 * pointer there. self is a cEma2: func_002856C0, slot 0x448CF4 of cEma2's table D_00448CA0 (stored
 * by the constructor at 0x284A48), calls it at 0x285710 with its own self. */
__attribute__((section(".text.func_00285C58")))
void func_00285C58(cEma2 *self)
{
    cDamageTake *take;
    cGameObj *attacker;
    cOmBase *child;
    long flags;
    int setsGoto;
    int vital;
    int kind;
    int frame[3]; /* 12 bytes at sp+0x0 for cOmBase_childAt's dead store (sw at 0x285DC4) */

    if (self->base.hp <= 0)
        return;
    take = self->damageTake;
    if (take == 0)
        return;
    flags = (unsigned int)take->hitFlags; /* lwu + andi; testing hitFlags directly is 1 word off */
    if ((flags & 1) == 0 || 0.0f < self->base.hitFlash)
        return;
    attacker = take->attacker;
    setsGoto = 0;
    if (attacker != 0)
        setsGoto = attacker->actorId == ACTOR_PLAYER;
    self->base.hitFlash = 3.0f;
    kind = take->kind;
    switch (kind) {
    case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07: case 0x08:
    case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0D: case 0x0E: case 0x0F: case 0x10:
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
    case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20:
    case 0x21: case 0x22: case 0x23: case 0x25: case 0x26: case 0x27: case 0x29: case 0x2A:
    case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F: case 0x30: case 0x31: case 0x32:
    case 0x33: case 0x34: case 0x35: case 0x36:
        setsGoto = 1;
        break;
    default:
        self->base.hitFlash = 15.0f;
        break;
    }
    if (self->unk15C0 <= 0.0f && setsGoto)
        self->flags |= 0x40;
    vital = self->base.hp;
    vital -= self->damageTake->power * 5; /* retail reloads damageTake; take->power is 18 words off */
    if (vital <= 0)
        vital = 0;
    if (vital >= self->base.hpMax)
        self->base.hp = self->base.hpMax;
    else
        self->base.hp = vital;
    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xA, (cObj *)self, 0, 0, 0, 0);
    child = cOmBase_childAt((cOmBase *)self, frame, 4);
    if (child != 0)
        SetEffectPos(0x58, 0x10, 0, child->pos, 1.0f, -1);
    if (cGameObj_idInRange(attacker, 0x200, 0x300) & 0xFF) /* no null test, as retail */
        self->base.hitFlash = 8.0f;
    if (vital <= 0) {
        if (self->base.seqFlags & GAMEOBJ_MOTION_LOOP) {
            self->base.mode = 2;
            self->base.phase = 1;
            self->base.stepArg = 0;
        } else {
            self->base.stepArg = 0;
            self->base.mode = 2;
            self->base.phase = 0;
        }
    } else if ((self->flags & EMA2_F_SELF_HIT) || (self->base.seqFlags & GAMEOBJ_MOTION_LOOP)) {
        self->base.stepArg = 0;
        self->base.mode = 1;
        self->base.phase = 1;
    } else {
        self->base.stepArg = 0;
        self->base.mode = 1;
        self->base.phase = 0;
    }
    self->base.step = 0;
}
