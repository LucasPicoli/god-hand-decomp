/* sn-2.95.3-136 matched TU. */

#include "godhand/vu0.h"
#include "godhand/eeRegs.h"

__attribute__((section(".text.sceGsSyncPath")))
int sceGsSyncPath(void) {
    unsigned int flags;
    unsigned int vi29;

    do {
        unsigned int t;
        t = D1_CHCR;
        flags = 0;
        if (t & 0x100) {
            flags = 1;
        }
        if (D2_CHCR & 0x100) {
            flags |= 2;
        }
        if (VIF1_STAT & 3) {
            flags |= 4;
        }
        VU0_CFC2_NI(vi29, 29);
        if (vi29 & 0x100) {
            flags |= 8;
        }
        if (GIF_STAT & 0xC00) {
            flags |= 0x10;
        }
    } while (flags != 0);

    return 0;
}
