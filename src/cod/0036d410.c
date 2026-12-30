/* cygnus-2.96 matched TU. */

#include "godhand/M2vHn.h"

__attribute__((section(".text.m2vlib_SearchFreeHn")))
void *m2vlib_SearchFreeHn(void) {
    int n = D_0076A590.count;
    char *p = D_0076A590.work;
    int i;
    for (i = 0; i < n; i++) {
        if (*(int *)p == 1) return p;
        p += 0x640;
    }
    return 0;
}
