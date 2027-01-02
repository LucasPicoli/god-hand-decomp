/* cygnus-2.96 matched TU. */
#include "godhand/sfdSys.h"
#include "godhand/sfmpsDec.h"

__attribute__((section(".text.sfmps_SetMpsRaw")))
void sfmps_SetMpsRaw(SftimHn *hn, MpsDec *mps, const unsigned char *src, int len) {
    int buf[8];
    char *s0;
    char *p;
    char *q;
    int n;

    s0 = (char *)sfmps_GetHd(hn);
    if (s0 == 0) {
        return;
    }
    if (*(int *)s0 != 0) {
        return;
    }
    MPS_GetLastSysHd(mps, (int)buf);
    n = (len < 0xB1) ? len : 0xB0;
    p = s0 + 0x30;
    if (buf[3] > 0) {
        *(int *)(p + 0x160) = n;
        q = p;
    } else if (buf[2] > 0) {
        *(int *)(p + 0x164) = n;
        q = s0 + 0xE0;
    } else {
        return;
    }
    MEM_Copy(q, src, n);
}
