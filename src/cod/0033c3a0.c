/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"

/* compiler: cygnus-2.96 ; extra keys: c_flags_drop ["-f=-freorder-blocks"] */
__attribute__((section(".text.ADXB_CheckAc3")))
int ADXB_CheckAc3(Sint8 *ibuf) {
    Uint8 *p;
    p = (Uint8 *)ibuf; /* 0x77 and 0xB are compared as unsigned bytes */
    if (p[0] == 0xB) {
        if (p[1] == 0x77) {
            return 1;
        }
    }
    if (p[0] == 0x77) {
        if (p[1] == 0xB) {
            return 1;
        }
    }
    if (p[0x10] == 0xB) {
        if (p[0x11] == 0x77) {
            return 1;
        }
    }
    if (p[0x10] == 0x77) {
        if (p[0x11] == 0xB) {
            return 1;
        }
    }
    return 0;
}
