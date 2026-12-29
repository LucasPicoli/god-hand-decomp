/* ee-2.9-991111 matched TU. */

#include "godhand/eetypes.h"
#include "godhand/timerCounter.h"

__attribute__((section(".text.iStartTimerCounter")))
int iStartTimerCounter(int id)
{
    TimerCounter *t;
    long tm;
    int c;

    t = (TimerCounter *)(((u_int)id >> 10) << 6);
    if (id < 0 || (id & TC_ID_MASK) != t->id) {
        return TC_ERR_BAD_ID;
    }
    if (D_003FBE90.handling == id) {
        return TC_ERR_BUSY;
    }
    if (t->flags & TC_RUN) {
        return 1;
    }
    tm = iGetTimerSystemTime();
    t->time = tm;
    c = t->flags | TC_RUN;
    t->flags = c;
    if (c & TC_HANDLER) {
        InsertAlarm(t);
        SetNextComp(tm);
    }
    return 0;
}
