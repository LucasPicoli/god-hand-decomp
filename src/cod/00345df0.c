#include "godhand/mwsfd.h"
#include "godhand/globals.h"

extern int mwlSfdSleepDecSvr(void *h);
extern int SFD_Stop(int);
extern void MWSST_Stop(MwsfdSlot *slot);
extern void func_00349B60(int);
extern int func_00335950(int);

__attribute__((section(".text.func_00345DF0")))
void func_00345DF0(MwsfdHn *o)
{
    int sfd = (int)o->sfd;

    if (sfd == 0) {
        return;
    }
    mwlSfdSleepDecSvr(o);
    o->stat = 0;
    o->sfd = 0;
    if (SFD_Stop(sfd) != 0) {
        MWSFLIB_SetErrCode(-0x134);
        MWSFSVM_Error(D_00458068);
    }
    o->sfd = sfd;
    MWSST_Stop(&o->slot[0]);
    MWSST_Stop(&o->slot[1]);
    o->unk2CC = 0;
    if (o->stm != 0) {
        func_00349B60(o->stm);
    }
    if (o->lsc != 0) {
        func_00335950(o->lsc);
    }
    if (o->lpRestart == 0) {
        o->lpMode = 0;
        o->lpTime = -1;
        o->lpOn = 0;
        o->lpCount = 0;
        o->lpStat = 0;
        return;
    }
    o->lpStat = 2;
}
