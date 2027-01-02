/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/eetypes.h"
#include "godhand/timerCounter.h"

extern int SetTimerHandler(int id, int time, void *handler, void *arg);   /* SetTimerHandler */
extern int StartTimerCounter(int id);

__attribute__((section(".text.SetTimerAlarm")))
int SetTimerAlarm(int time, void *fn, void *common)
{
    Alarm *p;
    int id;
    int intr;

    if (fn == 0) {
        return 0x80000016;
    }
    intr = DIntr();
    p = AllocAlarm();
    if (p == 0) {
        if (intr) EIntr();
        return 0x80008005;
    }
    id = AllocTimerCounter();
    if (id < 0) {
        FreeAlarm(p);
        if (intr) EIntr();
        return id;
    }
    p->fn = fn;
    p->arg = common;
    p->id = id;
    SetTimerHandler(id, time, AlarmHandler, p);
    StartTimerCounter(id);
    if (intr) EIntr();
    return (((u_int)p << 4) | (id & 0xFE)) | 1;
}
