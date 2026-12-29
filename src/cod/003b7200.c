/* ee-2.9-991111 matched TU. */
/* 0x003B7200, 112 bytes, libkernel: take a timer counter record off the free list, give it the
 * next serial and return the counter's id, or TC_ERR_NO_COUNTER when the list is empty. */
#include "godhand/timerCounter.h"

__attribute__((section(".text.iAllocTimerCounter")))
int iAllocTimerCounter(void)
{
    TimerCounter *t = D_003FBE90.free;

    if (t == 0) {
        return TC_ERR_NO_COUNTER;
    }
    D_003FBE90.free = t->next;
    D_003FBE90.used++;
    t->flags = 0;
    t->handler = 0;
    t->elapsed = 0;
    D_003FBE90.serial++;
    t->id = ((D_003FBE90.serial << 1) & 0x3FE) | 1;
    /* serial and id are read back after their stores: volatile, see timerCounter.h */
    return (int)t << 4 | t->id;    /* cast: the id carries the record's address */
}
