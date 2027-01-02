/* sn-2.95.3-136: func_001AC980, breakable gimmick phase update: run the handler of the current
 * phase entry, regenerate one guard point every 5 frames, and on a new hit (when not locked)
 * take its damage from the guard, breaking it at zero, with a hit sound. */

#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/cSnd.h"
#include "godhand/emPhaseTable.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cGameObj.h"
#include "godhand/cOmFadeProp.h"

__attribute__((section(".text.func_001AC980")))
void func_001AC980(cOmFadeProp *self)
{
    cDamageTake *hit;
    int n;
    int m;
    int c;
    unsigned long t;

    EM_PHASE_RUN(&D_003BDC40, self, self->base.phase);

    c = --self->regenWait;
    if (c <= 0) {
        self->regenWait = 5;
        n = self->base.hp + 1;
        if (n >= self->base.hpMax)
            self->base.hp = self->base.hpMax;
        else
            self->base.hp = n;
    }
    if (self->triggered == 0) {
        hit = self->take;
        if (hit != 0) {
            t = hit->hitFlags;
            t &= 1;
            if (t != 0) {
            int d = hit->power;

            m = self->base.hp;
            m -= d;
            self->base.hitFlash = 3.0f;
            if (m >= self->base.hpMax)
                self->base.hp = self->base.hpMax;
            else
                self->base.hp = m;
            self->damageTaken += d;
            if (self->base.hp <= 0) {
                self->base.mode = 1;
                self->base.phase = 0;
                self->base.step = 0;
                self->base.stepArg = 0;
            } else {
                self->unk610 = 8;
                self->unk614 = self->base.pos->y;
            }
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 10, (cObj *)self, 0, 0, 0, 0);
            }
        }
    }
    func_001AC370(self);
    if (self->active == 1)
        func_001B7EE0(self, 2.0f);
}

/* Phase 0 handler (D_003BDC40): go to phase 1 once the damage taken reaches 0x29. */
__attribute__((section(".text.Obj0000_Set_Byte_2F5_If_Field_618_GE_29")))
void Obj0000_Set_Byte_2F5_If_Field_618_GE_29(cOmFadeProp *self)
{
    if (self->damageTaken >= 0x29) {
        self->base.phase = 1;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
}
