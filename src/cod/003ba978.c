/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/eeRegs.h"

/* clone */



__attribute__((section(".text.setD3_CHCR_3BA978")))
void setD3_CHCR_3BA978(int a0) {
    int r = DIntr();
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = a0;
    D_ENABLEW = D_ENABLER & 0xFFFEFFFF;
    if (r != 0) {
        EIntr();
    }
}
