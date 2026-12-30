/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmb3.h"
#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/gameWork.h"
#include "godhand/cSnd.h"
#include "godhand/rand.h"

#define BLADE_CHILD     8               /* the child body that grows and shrinks */
#define BLADE_SIZE_MIN  0.2f
#define BLADE_SIZE_STEP 0.1f
#define SE_BLADE        0xAB

/* Spinning blade on a path: speed up to speedMax, then grow the blade child
 * to full size (its damage units switch on), wait waitBase plus
 * min(Rnd(), 6) * 10 frames (Rnd() is 0..255, so usually 60 more), then
 * shrink it (damage units off at the smallest size) and slow down; at a stop
 * the sound ends and the mode goes back to 0. Walks the path every frame.
 * The (cDamageUnit *) casts: a give starts with cDamageUnit's head. */
__attribute__((section(".text.func_001B4528")))
void func_001B4528(cOmb3 *self)
{
    /* cOmBase_childAt's dead count store at sp+0 (sw at 0x1B4650 and five
     * more); frame[1]: 68 words off. */
    int frame[3];
    int roll;
    int n;

    switch (self->base.phase) {
    case 0:
        self->speed = 0.0f;
        roll = Rnd();
        /* Rnd() is 0..255, so roll >= 0 is redundant, but retail tests it
         * (movn at 0x1B4594): 0 first, then the roll when it isn't negative;
         * clamping the roll up to 0 instead: 30 words off. */
        n = 0;
        if (roll >= 0) {
            n = roll;
        }
        if (n >= 6) {
            n = 6;
        }
        self->base.step = 2;
        self->base.phase = 1;
        self->wait = self->waitBase + (float)(n * 10);
        /* (cObj *): an upcast */
        self->se = cSnd_SeCall_2CBA48(&D_005FEE00, 2, SE_BLADE, (cObj *)self, 0, 0, 0, 0);
        /* fall through: the first frame already speeds up */
    case 1:
        self->speed += self->accel * cEmManage_GetSpeedRate(&D_005864F0) * D_007474A0.timeScale;
        if (self->speedMax <= self->speed) {
            cOmBase_childAt(&self->base, frame, BLADE_CHILD)->scale.x +=
                cEmManage_GetSpeedRate(&D_005864F0) * BLADE_SIZE_STEP * D_007474A0.timeScale;
            if (cOmBase_childAt(&self->base, frame, BLADE_CHILD)->scale.x > 1.0f) {
                cOmBase_childAt(&self->base, frame, BLADE_CHILD)->scale.x = 1.0f;
                if (self->hitA != 0) {
                    cDamageUnit_SetDamageCollActive((cDamageUnit *)self->hitA, 1);
                }
                if (self->hitB != 0) {
                    cDamageUnit_SetDamageCollActive((cDamageUnit *)self->hitB, 1);
                }
                self->base.phase = 2;
            }
            self->speed = self->speedMax;
        }
        break;
    case 2:
        if (self->wait <= 0.0f) {
            self->base.phase = 3;
            self->base.step = 3;
        } else {
            self->wait -= cEmManage_GetSpeedRate(&D_005864F0) * D_007474A0.timeScale;
        }
        break;
    case 3:
        cOmBase_childAt(&self->base, frame, BLADE_CHILD)->scale.x -= BLADE_SIZE_STEP;
        if (cOmBase_childAt(&self->base, frame, BLADE_CHILD)->scale.x < BLADE_SIZE_MIN) {
            cOmBase_childAt(&self->base, frame, BLADE_CHILD)->scale.x = BLADE_SIZE_MIN;
            if (self->hitA != 0) {
                cDamageUnit_SetDamageCollActive((cDamageUnit *)self->hitA, 0);
            }
            if (self->hitB != 0) {
                cDamageUnit_SetDamageCollActive((cDamageUnit *)self->hitB, 0);
            }
        }
        self->speed -= self->decel;
        if (self->speed <= 0.0f) {
            cSnd_SeStop(&D_005FEE00, self->se);
            self->speed = 0.0f;
            self->se = 0;
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
        }
        break;
    }
    func_001B51B0(self);
}
