/* ee-2.9-991111 matched TU. */
#include "godhand/eetypes.h"
#include "godhand/timerCounter.h"

extern int func_003B7400(int id, int time, void *handler, void *arg);   /* iSetTimerHandler */

__attribute__((section(".text.iSetTimerAlarm")))
int iSetTimerAlarm(int time, void *fn, void *common)
{
    Alarm *p;
    int id;

    if (fn == 0) {
        return 0x80000016;
    }
    p = AllocAlarm();
    if (p == 0) {
        return 0x80008005;
    }
    id = iAllocTimerCounter();
    if (id < 0) {
        FreeAlarm(p);
        return id;
    }
    p->fn = fn;
    p->arg = common;
    p->id = id;
    func_003B7400(id, time, AlarmHandler, p);
    iStartTimerCounter(id);
    return (((u_int)p << 4) | (id & 0xFE)) | 1;
}
