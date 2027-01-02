/* sn-2.95.3-136 matched TU. */

#include "godhand/Slot2.h"
#include "godhand/cCamera.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/turnObj.h"

#define REEL_ROWS      3
#define REEL_SYM_ANY   9                            /* no symbol asked for, or none banned */
#define REEL_UNIT      (360.0f / SLOT2_STRIP_NUM)   /* degrees per symbol */
#define REEL_RUN_TIME  30                           /* frames the reel gains speed */
#define DEG2RAD        0.017453292f
#define RAD2DEG        57.295776f
#define REEL_READY     0x1                          /* doneFlag bits */
#define REEL_SPUN      0x2
#define REEL_STOPPED   0x4

/* The helpers are our guess. */

/* (TurnObj *): a reel starts with the fields of one, and retail passes the reel to its functions
 * (0x1E8880, 0x1E8918, 0x1E8938). */
static __inline__ TurnObj *Slot2Reel_turn(Slot2Reel *self)
{
    return (TurnObj *)self;
}

/* i taken back into the strip once it has passed the end. */
static __inline__ int reelWrap(int i)
{
    if (i >= SLOT2_STRIP_NUM) {
        i -= SLOT2_STRIP_NUM;
    }
    return i;
}

/* The place after i. As reelWrap(i + 1), 26 words differ (of 349). */
static __inline__ int reelNext(int i)
{
    i++;
    if (i >= SLOT2_STRIP_NUM) {
        i -= SLOT2_STRIP_NUM;
    }
    return i;
}

/* The place before i. */
static __inline__ int reelPrev(int i)
{
    i--;
    if (i < 0) {
        i += SLOT2_STRIP_NUM;
    }
    return i;
}

/* Symbol i of the strip: retail copies the strip's address twice before the middle row's loop
 * (0x1E8A34, 0x1E8A38). With self->strip[i] in place, 8 words differ (of 349). */
static __inline__ int reelSym(const Slot2Reel *self, int i)
{
    return self->strip[i];
}

/* Banned symbol i. With self->exclude[i] in place, 21 words differ (of 349). */
static __inline__ int reelBan(const Slot2Reel *self, int i)
{
    return self->exclude[i];
}

/* Whether symbol i is one the reel may not stop on. */
static __inline__ int reelIsBanned(const Slot2Reel *self, int i)
{
    int j;
    int found = 0;

    for (j = 0; j < REEL_ROWS; j++) {
        if (reelBan(self, j) == reelSym(self, i)) {
            found = 1;
            break;
        }
    }
    return found;
}

/* Count the timer down; 1 once it has run out. */
static __inline__ unsigned char Slot2Reel_wait(Slot2Reel *self)
{
    if (self->timer != 0) {
        self->timer--;
        return 0;
    }
    return 1;
}

/* One frame of a reel, if it has a model. State 0 resets it. State 2 gains speed for a while.
 * State 4 picks the stop, from the symbol after the one in view on: the first that brings target to
 * the bottom, middle or top row (stopMode 2, 1, 0) or, with no target, the first that shows no
 * banned symbol on any row. State 5 turns on until the stop is within one frame's turn, then sets
 * the model to it. The other states wait. */
__attribute__((section(".text.func_001E8830")))
void func_001E8830(Slot2Reel *self)
{
    int n;
    float cur;
    float left;

    if (self->model == 0) {
        return;
    }
    switch (self->state) {
    case 0:
        self->doneFlag = 0;
        cObj_setFloatAndVec(Slot2Reel_turn(self), 0.0f);
        self->target = REEL_SYM_ANY;
        self->stopMode = 0;
        self->exclude[0] = REEL_SYM_ANY;
        self->exclude[1] = REEL_SYM_ANY;
        self->exclude[2] = REEL_SYM_ANY;
        self->result[0] = REEL_SYM_ANY;
        self->result[1] = REEL_SYM_ANY;
        self->result[2] = REEL_SYM_ANY;
        self->doneFlag |= REEL_READY;
        self->timer = REEL_RUN_TIME;
        self->state = 1;
        self->step = 0;
        self->phase = 0;
        break;
    case 1:
        break;
    case 2:
        if (Slot2Reel_wait(self)) {
            self->state = 3;
            self->doneFlag |= REEL_SPUN;
            self->step = 0;
            self->phase = 0;
        } else {
            TurnObj_addAngleClamped(Slot2Reel_turn(self), DEG2RAD / 2.0f, self->angleMax);
        }
        break;
    case 3:
        break;
    case 4:
        /* (int): retail loads -3 with one addiu (0x1E892C); unsigned it takes lui and ori, and the
         * function 352 instructions for 349. */
        self->doneFlag = (int)self->doneFlag & ~REEL_SPUN;
        /* (int): the place the angle falls in (cvt.w.s at 0x1E8960) */
        n = reelNext((int)(func_001E9078(Slot2Reel_turn(self)) / REEL_UNIT));
        if (self->target != REEL_SYM_ANY) {
            switch (self->stopMode) {
            case 0:
                while (reelSym(self, reelNext(n)) != self->target) {
                    n++;
                    n = reelWrap(n);
                }
                break;
            case 1:
                while (reelSym(self, n) != self->target) {
                    n++;
                    n = reelWrap(n);
                }
                break;
            case 2:
                while (reelSym(self, reelPrev(n)) != self->target) {
                    n++;
                    n = reelWrap(n);
                }
                break;
            }
            /* in both arms, as retail converts n in both (0x1E8AD0, 0x1E8C58) */
            self->stopDeg = n * REEL_UNIT;
        } else {
            /* Retail wraps n for the middle row too (0x1E8B7C to 0x1E8B84), though n never passes
             * the end here; with plain n, 352 instructions for 349. */
            while (reelIsBanned(self, reelNext(n))
                   || reelIsBanned(self, reelWrap(n))
                   || reelIsBanned(self, reelPrev(n))) {
                n++;
                n = reelWrap(n);
            }
            self->stopDeg = n * REEL_UNIT;
        }
        self->result[0] = reelSym(self, reelNext(n));
        self->result[1] = reelSym(self, n);
        self->result[2] = reelSym(self, reelPrev(n));
        /* fall through */
    case 5:
        cur = func_001E9078(Slot2Reel_turn(self));
        if (0.0f <= self->stopDeg - cur) {
            left = self->stopDeg - cur;
        } else {
            left = self->stopDeg + 360.0f - cur;
        }
        if (left <= self->angle * RAD2DEG) {
            cObj_setFloatAndVec(Slot2Reel_turn(self), 0.0f);
            self->model->rot.x = Adjust_theta(self->stopDeg * DEG2RAD);
            cParts_setRotationOrder(self->model, 4);
            cModel_calcParts(self->model);
            self->state = 6;
            self->doneFlag |= REEL_STOPPED;
            self->step = 0;
            self->phase = 0;
        }
        break;
    case 6:
        break;
    }
    Ring_pickByAngle(self);
}
