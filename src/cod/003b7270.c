/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/timerCounter.h"

__attribute__((section(".text.AllocTimerCounter")))
int AllocTimerCounter(void) {
    int a = DIntr();
    int b = iAllocTimerCounter();
    if (a != 0) {
        EIntr();
    }
    return b;
}
