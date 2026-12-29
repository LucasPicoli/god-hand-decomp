/* cygnus-2.96: mwlSfdExecDecSvrPrep, clear the pending flag at +0x1AC once acknowledged, step, and set state 2
 * when the sound at +0x3C reports 4 or 6. */
#include "godhand/mwsfd.h"

extern int mwsfsvr_StartStream(char *self);
extern void mwsfsvr_StartPlayback(char *self);

__attribute__((section(".text.mwlSfdExecDecSvrPrep")))
void mwlSfdExecDecSvrPrep(char *self)
{
    int pending = *(int *)(self + 0x1AC);
    int snd = *(int *)(self + 0x3C);
    int st;

    if (pending == 1 && mwsfsvr_StartStream(self) == pending)
        *(int *)(self + 0x1AC) = 0;
    mwsfsvr_StartPlayback(self);
    st = SFD_GetHnStat((SftimHn *)snd);
    if (st == 4 || st == 6)
        *(int *)(self + 0x4) = 2;
}
