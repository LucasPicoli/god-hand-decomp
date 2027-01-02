/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* The clock a caller supplies, as time and unit. Each read adds how far the clock went since the
 * last one to total, allowing for one wrap past extClockArg1; nothing is added on the first read
 * (lastPos -5) or while the time doesn't run. *time gets the total and *unit the clock's unit; with
 * no clock set, -2 and 1.
 * Returns the clock's result, or 0 when it isn't read: no clock is set, or the handle has no time
 * in its state, and then *time is -1 and *unit 1. */
__attribute__((section(".text.sftim_GetTimeExtClock")))
int sftim_GetTimeExtClock(SftimHn *hn, int *time, int *unit)
{
    SftimWork *tim;
    int pos;
    int posUnit;
    int r;
    int d;

    if (SFTIM_ChkRegularTime(hn, time, unit) == 0)
        return 0;
    tim = &hn->tim;
    if (tim->extClockFn == 0) {
        *time = -2;
        *unit = 1;
        return 0;
    }
    r = tim->extClockFn(tim->extClockArg2, &pos, &posUnit);
    if (sftim_IsTimeIncre(hn) != 0 && tim->lastPos != -5) {
        d = pos - tim->lastPos;
        if (d < 0)
            d += tim->extClockArg1 + 1;
        tim->total += d;
    }
    tim->lastPos = pos;
    tim->lastTick = posUnit;
    *time = tim->total;
    *unit = tim->lastTick;
    return r;
}
