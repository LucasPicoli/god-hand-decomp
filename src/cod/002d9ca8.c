/* sn-2.95.3-136 matched TU. */

#include "godhand/gameWork.h"

/* compiler: sn-2.95.3-136 ; extra keys: none */


__attribute__((section(".text.func_002D9CA8")))
void func_002D9CA8(int *a0) {
    int f;
    long t;
    if ((GAMEWORK_AT(flags5D8) & 0x2000) != 0) {
        return;
    }
    t = GAMEWORK_AT(flags);
    if ((((unsigned long)t >> 3) & 1UL) == 1UL) {
        return;
    }
    f = GAMEWORK_AT(flags5E4);
    if ((f & 0x2000000) != 0) {
        return;
    }
    if (D_007474A0.room == 0x21) {
        return;
    }
    if ((D_007474A0.debugFlags & 0x800) != 0) {
        if ((f & 0x8000000) != 0) {
            return;
        }
    }
    if (D_007474A0.unk569 == 1) {
        if ((D_007474A0.frame & 1) == 0) {
            return;
        }
    }
    a0[1] = a0[1] + 1;
}
