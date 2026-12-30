/* cygnus-2.96 matched TU. */
#include "godhand/MpvHandle.h"

extern MpvLibWork D_00766CE8;

__attribute__((section(".text.mpvlib_SearchFreeHn")))
void *mpvlib_SearchFreeHn(void) {
    int n = D_00766CE8.num;
    char *p = D_00766CE8.work;
    int i;
    for (i = 0; i < n; i++) {
        if (*(int *)(p + 0x188) == 1) return p;
        p += 0x440;
    }
    return 0;
}
