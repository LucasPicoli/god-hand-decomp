/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 matched TU. */

#include "godhand/timerCounter.h"

__attribute__((section(".text.InsertAlarm")))
void InsertAlarm(TimerCounter *a)
{
    TimerCounter *prev;
    TimerCounter *cur;
    unsigned long t;

    t = alarmDue(a);
    prev = 0;
    cur = D_003FBE90.head;
    while (cur != 0) {
        if (t < alarmDue(cur)) {
            break;
        }
        prev = cur;
        cur = prev->next;
    }
    a->prev = prev;
    a->next = cur;
    if (cur != 0) {
        cur->prev = a;
    }
    if (prev != 0) {
        prev->next = a;
    } else {
        D_003FBE90.head = a;
    }
}
