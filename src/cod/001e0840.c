/* sn-2.95.3-136 matched TU. */

#include "godhand/Slot1.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/padWork.h"
#include "godhand/rand.h"
#include "godhand/scrollLayer.h"
#include "godhand/vu0.h"

#define SLOT1_REEL_GAP      5       /* frames between two reel starts */
#define SLOT1_SLIP_BONUS    2       /* slipMax while one of the three marks is lit, and else */
#define SLOT1_SLIP_FREE     0x15
#define SLOT1_STATE_RUN     2

/* The helpers are our guess. */

/* Count the timer down; 1 once it has run out. */
static __inline__ unsigned char Slot1_wait(Slot1 *self)
{
    if (self->timer != 0) {
        self->timer--;
        return 0;
    }
    return 1;
}

/* Bit b of a flag word; retail loads the word with lwu and shifts it with dsra (0x1E0940,
 * 0x1E0944). With unsigned char as the return type, 9 words differ (of 282). */
static __inline__ long ckFlag(unsigned int flag, int b)
{
    return ((long)flag >> b) & 1;
}

/* 0 once in n times. With the remainder taken in place, 9 words differ (of 282). */
static __inline__ unsigned int drawOdds(unsigned int n)
{
    return irand() % n;
}

static __inline__ void Slot1Reel_setState(Slot1Reel *reel, int state)
{
    reel->state = state;
    reel->step = 0;
    reel->phase = 0;
}

static __inline__ void Slot1_setSlip(Slot1 *self, int slip)
{
    self->reel[0].slipMax = slip;
    self->reel[1].slipMax = slip;
    self->reel[2].slipMax = slip;
}

/* Draw the bonus of this game and light its mark, then start the three reels one after another
 * and wait until all of them turn. */
__attribute__((section(".text.func_001E0840")))
void func_001E0840(Slot1 *self)
{
    switch (self->step) {
    case 0: {
        int odds[SLOT1_BONUS_NUM] = { self->bonusOdds[0], self->bonusOdds[1],
                                      self->bonusOdds[2], self->bonusOdds[3] };
        Slot1BonusTbl tbl = D_0042B718;
        unsigned int i;

        if (self->payMode == SLOT1_PAYMODE_ON) {
            for (i = 0; i < SLOT1_BONUS_NUM; i++) {
                int n = odds[i];

                if (ckFlag(self->endFlag, SLOT1_END_HALF)) {
                    n /= 2;
                }
                if (drawOdds(n) == 0) {
                    if (tbl.kind[i] == 0 || tbl.kind[i] == 8 || tbl.kind[i] == 1) {
                        self->payMode = tbl.kind[i];
                        classPAD_WORK_Pad_act_set(D_005E8140, 0x3FF0000,
                                                  (10 << D_007474A0.frameShift) << 16);
                    } else {
                        self->payMode = tbl.kind[(irand() & 3) + 3];
                    }
                    break;
                }
            }
            switch (self->payMode) {
            case 0:
                Slot1_setSlip(self, SLOT1_SLIP_BONUS);
                displayScrollLayer(self->layer[0x19], 1);
                displayScrollLayer(self->layer[0x1B], 0);
                displayScrollLayer(self->layer[0x1D], 0);
                break;
            case 1:
                Slot1_setSlip(self, SLOT1_SLIP_BONUS);
                displayScrollLayer(self->layer[0x1B], 1);
                displayScrollLayer(self->layer[0x19], 0);
                displayScrollLayer(self->layer[0x1D], 0);
                break;
            case 8:
                Slot1_setSlip(self, SLOT1_SLIP_BONUS);
                displayScrollLayer(self->layer[0x1D], 1);
                displayScrollLayer(self->layer[0x19], 0);
                displayScrollLayer(self->layer[0x1B], 0);
                break;
            case SLOT1_PAYMODE_ON:
                break;
            default:
                Slot1_setSlip(self, SLOT1_SLIP_FREE);
                break;
            }
        }
        {
            /* Retail forms the panel's address (0x1E0924); through self, 283 instructions for
             * 282. */
            Slot2Panel *panel = &self->panel;

            panel->state = SLOT1_STATE_RUN;
            panel->step = 0;
            panel->phase = 0;
        }
        self->step++;
        /* fall through */
    }
    case 1:
        if (ckFlag(self->panel.doneFlag, 0)) {
            cVec pos;
            Slot1Reel *reel;

            VU0_SQC2_VF0(&pos, 0);
            /* Retail forms the reel's address here but loads the flag from self (0x1E0B20,
             * 0x1E0B50); read through reel for the three reels, 280 instructions for 282. */
            reel = &self->reel[0];
            func_001E8E48(reel, &pos);
            self->spinSeId = cSnd_SeCall(&D_005FEE00, 2, 1, &pos.x, 0, 0);
            if (ckFlag(self->reel[0].doneFlag, 0)) {
                Slot1Reel_setState(reel, SLOT1_STATE_RUN);
            }
            self->timer = SLOT1_REEL_GAP;
            self->step++;
        }
        break;
    case 2:
        if (Slot1_wait(self)) {
            Slot1Reel *reel = &self->reel[1];

            if (ckFlag(self->reel[1].doneFlag, 0)) {
                Slot1Reel_setState(reel, SLOT1_STATE_RUN);
            }
            self->timer = SLOT1_REEL_GAP;
            self->step++;
        }
        break;
    case 3:
        if (Slot1_wait(self)) {
            Slot1Reel *reel = &self->reel[2];

            if (ckFlag(self->reel[2].doneFlag, 0)) {
                Slot1Reel_setState(reel, SLOT1_STATE_RUN);
            }
            self->step++;
        }
        break;
    case 4:
        if (ckFlag(self->reel[0].doneFlag, 1) && ckFlag(self->reel[1].doneFlag, 1)
            && ckFlag(self->reel[2].doneFlag, 1)) {
            self->state = SLOT1_STATE_RUN;
            self->step = 0;
            self->phase = 0;
        }
        break;
    }
}
