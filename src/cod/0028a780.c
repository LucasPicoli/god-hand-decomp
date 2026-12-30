/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cModelFn.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/motion.h"
#include "godhand/cSnd.h"
#include "godhand/rand.h"
#include "godhand/cDamageGive.h"

/* Step 0 starts one of two motions of the pack at random (slots 0x80/0x84 or 0x88/0x8C),
 * plays sound 0x5C and arms a 10-frame turn. Step 1 turns toward the attacker of give[0] while
 * the countdown runs and clears the state bytes when the motion ends.
 * Enemies other than 0x2A7 and 0x2AB make a first pick with no break, so the second replaces
 * it. Retail keeps only the first pick's Rnd() and & 1 (0x28A7C4..0x28A7CC) before the second
 * pair (0x28A7D0..0x28A7D8), so the first pick was in the original; which slots it chose is our
 * guess. */
__attribute__((section(".text.func_0028A780")))
void func_0028A780(cEm00 *self)
{
    switch (self->step) {
    case 0: {
        int motA;
        int motB;

        switch (self->emNo) {
        default:
            if (Rnd() & 1) {
                EM_MOTION_PAIR(self, motA, motB, 0x80, 0x84);
            } else {
                EM_MOTION_PAIR(self, motA, motB, 0x88, 0x8C);
            }
            /* no break */
        case 0x2A7:
        case 0x2AB:
            if (Rnd() & 1) {
                EM_MOTION_PAIR(self, motA, motB, 0x80, 0x84);
            } else {
                EM_MOTION_PAIR(self, motA, motB, 0x88, 0x8C);
            }
            break;
        }
        func_002A8578(self, motA, motB, 5, 0.0f, 0, 0);
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x5C, (struct cObj *)self, 0, 0, 0, 0);
        self->timerA = 10;
        self->step++;
    }
    case 1:
        if (self->timerA != 0) {
            self->timerA--;
            if (self->give[0].give->attacker != 0)
                cGameObj_SetTgtTurn((cGameObj *)self, self->give[0].give->attacker->pos,
                    self->speedRate * 0.3926991f);
        }
        if (moveMotion(self) != 0) {
            self->mode = 0;
            self->phase = 0;
            self->step = 0;
            self->stepArg = 0;
        }
        cModel_calcNullPart((struct cModel *)self);
        Add_nullspeed((cObjBase *)self);
        break;
    }
}
