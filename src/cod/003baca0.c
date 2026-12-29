/* ee-2.9-991111 matched TU. */
#include "godhand/eeRegs.h"

/* compiler: ee-2.9-991111 ; extra keys: none */
__attribute__((section(".text.sceIpuSync")))
int sceIpuSync(int mode) {
    int r;
    r = 0;
    switch (mode) {
    case 0:
        while (IPU_BUSY) ;
        r = 0;
        break;
    case 1:
        r = IPU_CTRL >> 31;
        break;
    }
    return r;
}
