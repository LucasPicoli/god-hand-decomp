/* cygnus-2.96 matched TU. */

/* cygnus-2.96 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/eeRegs.h"

__attribute__((section(".text.setD3_CHCR")))
void setD3_CHCR(unsigned int chcr) {
    DIntr();
    D_ENABLEW = D_ENABLER | 0x00010000;
    D3_CHCR = chcr;
    D_ENABLEW = D_ENABLER & 0xFFFEFFFF;
    EIntr();
}
