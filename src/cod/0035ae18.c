/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

__attribute__((section(".text.SFTIM_ChkRegularTime")))
int SFTIM_ChkRegularTime(SftimHn *hn, int *time, int *unit) {
    int v = hn->stat;
    if (v == 4 || v == -4 || v == 6 || v == -6) return 1;
    *time = -1;
    *unit = 1;
    return 0;
}
