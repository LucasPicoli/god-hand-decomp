/* sn-2.95.3-136 matched TU. */

#include "godhand/Slot2.h"
#include "godhand/cSnd.h"
#include "godhand/rand.h"

/* The helpers are our guess. */

/* Count the timer down; 1 once it has run out. */
static __inline__ unsigned char Slot2_wait(Slot2 *self)
{
    if (self->timer != 0) {
        self->timer--;
        return 0;
    }
    return 1;
}

/* Bit b of a reel's doneFlag; retail loads the word with lwu and shifts it with dsra (0x1E565C,
 * 0x1E5660). With int as the return type, 296 instructions for 284. */
static __inline__ unsigned char ckDone(unsigned int flag, int b)
{
    return ((long)flag >> b) & 1;
}

/* 9 means no prize line was drawn. Retail tests line ^ 9 (0x1E55F4); with the comparison written
 * in place, 278 instructions for 284. */
static __inline__ int isPrizeLine(int line)
{
    return line != 9;
}

/* Mode first: with line first, 6 words differ (of 284). */
static __inline__ void Slot2Reel_setStop(Slot2Reel *reel, int mode, int line)
{
    reel->stopMode = mode;
    reel->target = line;
}

static __inline__ void Slot2Reel_setState(Slot2Reel *reel, int state)
{
    reel->state = state;
    reel->step = 0;
    reel->phase = 0;
}

/* Draw the prize line and the reel pattern, then stop the three reels a second apart and wait
 * until all of them stand still. */
__attribute__((section(".text.Slot2_StopReels")))
void Slot2_StopReels(Slot2 *self)
{
    switch (self->step) {
    case 0: {
        /* A struct: as int draw[4], 73 words differ (of 284). */
        Slot2DrawOdds draw = { { self->drawOdds[0], self->drawOdds[1], self->drawOdds[2],
                                 self->drawOdds[3] } };
        Slot2LineTbl tbl = D_0042B938;
        int i;

        self->jackpotLine = 9;
        /* sizeof makes the test unsigned (0x1E55A4 sltiu); i < 3 is signed (0x1E554C slti). */
        for (i = 0; i < sizeof(draw.odds) / sizeof(draw.odds[0]); i++) {
            /* (int): retail converts the random float to an int (cvt.w.s 0x1E553C). */
            if ((int)frand(0.0f, draw.odds[i]) == 0) {
                if (i < 3) {
                    self->jackpotLine = tbl.line[i];
                } else {
                    self->jackpotLine = tbl.line[irand() % 4 + 3];
                }
                self->pattern = irand() % 5;
                break;
            }
        }
        self->timer = 60;
        self->step++;
        /* fall through */
    }
    case 1:
        if (!Slot2_wait(self)) {
            return;
        }
        if (isPrizeLine(self->jackpotLine)) {
            switch (self->pattern) {
            case 0:
                Slot2Reel_setStop(&self->reel[0], 1, self->jackpotLine);
                break;
            case 1:
            case 3:
                Slot2Reel_setStop(&self->reel[0], 0, self->jackpotLine);
                break;
            case 2:
            case 4:
                Slot2Reel_setStop(&self->reel[0], 2, self->jackpotLine);
                break;
            }
        }
        {
            /* Retail forms the reel's address here but loads the flag from self (0x1E5654,
             * 0x1E565C); read through reel for the three reels, 3 words differ (of 284). */
            Slot2Reel *reel = &self->reel[0];

            if (ckDone(self->reel[0].doneFlag, 1)) {
                Slot2Reel_setState(reel, 4);
            }
        }
        self->timer = 60;
        self->step++;
        break;
    case 2:
        if (!Slot2_wait(self)) {
            return;
        }
        if (isPrizeLine(self->jackpotLine)) {
            switch (self->pattern) {
            case 1:
                Slot2Reel_setStop(&self->reel[1], 0, self->jackpotLine);
                break;
            case 2:
                Slot2Reel_setStop(&self->reel[1], 2, self->jackpotLine);
                break;
            case 0:
            case 3:
            case 4:
                Slot2Reel_setStop(&self->reel[1], 1, self->jackpotLine);
                break;
            }
        }
        {
            Slot2Reel *reel = &self->reel[1];

            if (ckDone(self->reel[1].doneFlag, 1)) {
                Slot2Reel_setState(reel, 4);
            }
        }
        self->timer = 60;
        self->step++;
        break;
    case 3:
        if (!Slot2_wait(self)) {
            return;
        }
        if (isPrizeLine(self->jackpotLine)) {
            switch (self->pattern) {
            case 0:
                Slot2Reel_setStop(&self->reel[2], 1, self->jackpotLine);
                break;
            case 2:
            case 3:
                Slot2Reel_setStop(&self->reel[2], 2, self->jackpotLine);
                break;
            case 1:
            case 4:
                Slot2Reel_setStop(&self->reel[2], 0, self->jackpotLine);
                break;
            }
        } else {
            self->reel[2].exclude[0] = self->reel[1].result[0];
            self->reel[2].exclude[1] = self->reel[1].result[1];
            self->reel[2].exclude[2] = self->reel[1].result[2];
        }
        {
            Slot2Reel *reel = &self->reel[2];

            if (ckDone(self->reel[2].doneFlag, 1)) {
                Slot2Reel_setState(reel, 4);
            }
        }
        self->step++;
        break;
    case 4:
        if (ckDone(self->reel[0].doneFlag, 2) && ckDone(self->reel[1].doneFlag, 2)
            && ckDone(self->reel[2].doneFlag, 2)) {
            cSnd_SeStop(&D_005FEE00, self->seId[0]);
            self->step++;
        }
        break;
    case 5:
        self->state = 3;
        self->step = 0;
        self->phase = 0;
        break;
    }
}
