/* sn-2.95.3-136 matched TU. */
/* func_001846D8: cOl40's part damage. Counts the timers of parts 1 to 6 down. When volume 0
 * takes a hit, puts the object's hit points back to D_00422F70[0] (capped at hpMax) and part
 * 0's current and maximum to the same value, keeps the volume's power as the hit strength
 * (doubled while D_005CB010 is set) and shakes the object.
 * Then each of parts 1 to 6 whose volume has hitFlags bit 0 set and whose timer is 0 loses
 * that much, restarts its timer (15 for volume 0's attack kinds 0x1A to 0x27, else 3) and,
 * for parts 1 to 4, plays: while unk65B is clear, the part's effect and sounds 0x10F (bank 2)
 * and 0xA (bank 0); once it is set, sound 0x117 (bank 2) only. */
#include "godhand/cOl40.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/cEm00.h"             /* D_005CB010 */
#include "godhand/gameWork.h"

/* No header prototype: many files declare it themselves. */
extern int cOmBase_checkDamage(cOmBase *self, cDamageTake *take);

/* The body of setHpClamped in 001f9cb0.c, on a cOmBase. Written in place with D_00422F70[0]
 * at both uses, 34 words differ (of 210). */
static __inline__ void cOmBase_setHpClamped(cOmBase *p, int hp)
{
    if (hp >= p->hpMax)
        p->hp = p->hpMax;
    else
        p->hp = hp;
}

/* The idx < 7 test is retail's (0x184838); written in the loop instead of here,
 * 8 words differ. */
static __inline__ void cOl40_subPartHp(cOl40 *self, unsigned int idx, short d)
{
    if (idx < 7) {
        self->partHp[idx] -= d;
        if (self->partHp[idx] < 0)
            self->partHp[idx] = 0;
    }
}

/* Part damage: count the part timers down, then apply this frame's hits to the whole object and
 * to parts 1 to 6. */
__attribute__((section(".text.func_001846D8")))
void func_001846D8(cOl40 *self)
{
    cObj *obj = (cObj *)self;         /* upcast: cOl40 starts with cObj's fields */
    unsigned int i;
    unsigned int j;
    int d;

    for (j = 1; j < 7; j++) {
        if (0.0f < self->partTimer[j]) {
            self->partTimer[j] -= self->base.speedRate * D_007474A0.timeScale;
            if (self->partTimer[j] < 0.0f)
                self->partTimer[j] = 0.0f;
        }
    }
    if (self->take[0] == 0)
        return;
    if (cOmBase_checkDamage(&self->base, self->take[0]) == 0)
        return;
    cOmBase_setHpClamped(&self->base, D_00422F70[0]);
    cOl40_setPartHp(self, 0, D_00422F70[0]);
    d = self->take[0]->power; /* stored straight from power, 1 word differs */
    self->damage = d;
    if (D_005CB010)
        self->damage = d * 2;
    /* (float): it takes the strength as a float */
    func_00186598(self, (float)self->damage);
    for (i = 1; i < 7; i++) {
        if (self->take[i] == 0)
            continue;
        if (self->partTimer[i] != 0.0f)
            continue;
        {
            /* lwu + andi (0x18482C), as 0028a2e8.c reads it; tested directly, 1 word differs */
            long hf = self->take[i]->hitFlags;

            if ((hf & 1) == 0)
                continue;
        }
        cOl40_subPartHp(self, i, self->damage);
        /* Each arm stores the timer itself: with both setting a float local that is stored
         * after the switch, 7 words differ (of 210). */
        switch (self->take[0]->kind) {
        case 0x1A ... 0x27:
            self->partTimer[i] = 15.0f;
            break;
        default:
            self->partTimer[i] = 3.0f;
            break;
        }
        switch (i) {
        case 1:
            if (self->unk65B[1] == 0) {
                SetEffect(0x298, 0xD, obj, 0, -1, EFFECT_FOLLOW_OWNER);
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x10F, obj, 0, 0, 0, 0);
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xA, obj, 0, 0, 0, 0);
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x117, obj, 0, 0, 0, 0);
            }
            break;
        case 2:
            if (self->unk65B[2] == 0) {
                SetEffect(0x298, 0xE, obj, 0, -1, EFFECT_FOLLOW_OWNER);
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x10F, obj, 0, 0, 0, 0);
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xA, obj, 0, 0, 0, 0);
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x117, obj, 0, 0, 0, 0);
            }
            break;
        case 3:
            if (self->unk65B[3] == 0) {
                SetEffect(0x298, 0x10, obj, 0, -1, EFFECT_FOLLOW_OWNER);
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x10F, obj, 0, 0, 0, 0);
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xA, obj, 0, 0, 0, 0);
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x117, obj, 0, 0, 0, 0);
            }
            break;
        case 4:
            if (self->unk65B[4] == 0) {
                SetEffect(0x298, 0xF, obj, 0, -1, EFFECT_FOLLOW_OWNER);
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x10F, obj, 0, 0, 0, 0);
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xA, obj, 0, 0, 0, 0);
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x117, obj, 0, 0, 0, 0);
            }
            break;
        }
    }
}
