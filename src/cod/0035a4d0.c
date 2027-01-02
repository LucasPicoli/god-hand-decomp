/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

__attribute__((section(".text.SFTIM_InitTtu")))
void SFTIM_InitTtu(SftimRec *rec, int time)
{
    rec->valid = 0;
    SFTIM_InitTcode(&rec->tc);
    rec->time = time;
    rec->unit = 1;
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
