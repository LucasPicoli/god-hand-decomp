/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/eeRegs.h"

/* clone */



__attribute__((section(".text.setD4_CHCR")))
void setD4_CHCR(int a0) {
    int r = DIntr();
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = a0;
    D_ENABLEW = D_ENABLER & 0xFFFEFFFF;
    if (r != 0) {
        EIntr();
    }
}
