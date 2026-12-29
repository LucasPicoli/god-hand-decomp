/* cygnus-2.96 matched TU. */
#include "godhand/adxm.h"
#include "godhand/globals.h"
#include "godhand/eeKernel.h"
#include "godhand/sftim.h"

extern void adxm_mwidle_proc(void);


__attribute__((section(".text.adxm_SetupMwIdleThrd")))
void adxm_SetupMwIdleThrd(void) {
    struct ThreadParam param;
    param.entry = adxm_mwidle_proc;
    param.stack = D_003CB9D0;
    param.stackSize = 0x2000;
    param.initPriority = D_003CF9D8;
    param.gpReg = D_00468CF0;
    D_003C814C = CreateThread(&param);
    D_003C814C;
    StartThread_3B0BA8(D_003C814C, 0);
    ChangeThreadPriority(D_003C814C, D_003C80B0.g);
    adxm_SuspendThread(D_003C814C);
    D_003C814C;
}

__attribute__((section(".text.SFTIM_IsVideoTerm")))
int SFTIM_IsVideoTerm(SftimHn *hn) {
    int now, nowUnit;
    int nDec, unit, time, r;
    SftimWork *tim;

    nDec = hn->errInf.nDec;
    tim = &hn->tim;
    time = tim->frmTime;
    unit = tim->frmUnit;
    if (nDec == 0) return 1;
    if (time == -5) return 0;
    SFTIM_GetTime(hn, &now, &nowUnit);
    r = UTY_CmpTime(time + unit * 2000 / 59940, unit, now, nowUnit);
    return r != 0;
}
