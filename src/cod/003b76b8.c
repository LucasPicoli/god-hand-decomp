/* ee-2.9-991111 matched TU. */
#include "godhand/timerCounter.h"

__attribute__((section(".text._InitAlarm")))
int _InitAlarm(void) {
    int i;
    D_00784040 = D_00783C40;
    for (i = 63; i >= 0; i--) {
        D_00783C40[i].next = &D_00783C40[i + 1];
    }
    D_00783C40[63].next = 0;
    return 0;
}
