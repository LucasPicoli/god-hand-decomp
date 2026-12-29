/* ee-2.9-991111 matched TU. */
#include "godhand/eetypes.h"
#include "godhand/timerCounter.h"

__attribute__((section(".text.AlarmHandler")))
unsigned long AlarmHandler(int id, unsigned long schedule, unsigned long actual, Alarm *a)
{
    unsigned long r;

    r = a->fn((((u_int)a << 4) | (id & 0xFE)) | 1, schedule, actual, a->arg);
    if (r == 0) {
        a->next = D_00784040;
        D_00784040 = a;
        a->id = 0;
        return -1;
    }
    return r;
}
