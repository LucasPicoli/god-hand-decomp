/* cygnus-2.96 matched TU. */
#include "godhand/MpvHandle.h"

extern MpvLibWork D_00766CE8;

__attribute__((section(".text.mpvlib_SetCondAll")))
void mpvlib_SetCondAll(int idx, int val) {
    int n = D_00766CE8.num;
    char *p = D_00766CE8.work;
    if (n > 0) {
        int off = idx * 4 + 0x190;
        do {
            if (*(int *)(p + 0x188) == 2) *(int *)(p + off) = val;
            p += 0x440;
        } while (--n);
    }
}
