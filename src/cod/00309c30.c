/* sn-2.95.3-136 matched TU. */
#include "godhand/tim2.h"

__attribute__((section(".text.Tim2CalcBufWidth")))
int Tim2CalcBufWidth(unsigned int psm, int width) {
    switch (psm) {
    case 0:
    case 1:
    case 2:
    case 0xA:
    case 0x1B:
    case 0x24:
    case 0x2C:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x3A:
        return (width + 0x3F) / 0x40;
    case 0x13:
    case 0x14:
        width = (width + 0x3F) / 0x40;
        return width + (width & 1);
    default:
        return 0;
    }
}
