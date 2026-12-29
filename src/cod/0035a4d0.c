/* cygnus-2.96 matched TU. */
#include "godhand/sftrnHn.h"

extern void SFTIM_InitTcode(void *a0);

__attribute__((section(".text.SFTIM_InitTtu")))
void SFTIM_InitTtu(int *a0, int a1)
{
    a0[0] = 0;
    SFTIM_InitTcode(a0 + 1);
    a0[9] = a1;
    a0[10] = 1;
}

__attribute__((section(".text.sftst_UpdateMovAve")))
int sftst_UpdateMovAve(SftrnHn *hn, int diff)
{
    int *pos = &hn->histPos;
    int slot = *pos;
    int r;
    hn->hist[slot % hn->cnt10] = diff;
    *pos = slot + 1;
    r = sftst_CalcMovAve(hn);
    hn->unk190[5] = r;
    hn->unk190[6] = r;
    return r;
}
