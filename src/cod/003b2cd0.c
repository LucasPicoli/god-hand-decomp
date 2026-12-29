/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/timerCounter.h"
#include "godhand/sif.h"
#include "godhand/eeRegs.h"

extern void  sceSifExecRequest(void *sd);
extern void  SleepThread(void);

__attribute__((section(".text.sceSifCheckStatRpc")))
int sceSifCheckStatRpc(sceSifClientData *cd)
{
    sceSifRpcPkt *p;

    p = cd->paddr;
    if (p == 0)
        goto zero;
    if (cd->pid != p->pid)
        goto zero;
    if (p->rec & 1)
        goto one;
zero:
    return 0;
one:
    return 1;
}

__attribute__((section(".text._alarm_rdata")))
unsigned int _alarm_rdata(int id, int t, int c, sceSifRpcPkt *p)
{
    return isceSifSendCmd(SIF_CMD_RPC_END, p, 64, p->u.rdataEnd.src, p->u.rdataEnd.dst,
                          p->u.rdataEnd.size) ? 0 : 0x800;
}

__attribute__((section(".text._alarm_bind")))
unsigned int _alarm_bind(int id, int t, int c, void *rd)
{
    return isceSifSendCmd(SIF_CMD_RPC_END, rd, 64, 0, 0, 0) ? 0 : 0x800;
}

__attribute__((section(".text.sceSifRpcLoop")))
void sceSifRpcLoop(void *qd)
{
    void *sd;

    for (;;) {
        while ((sd = sceSifGetNextRequest(qd)) != 0) {
            sceSifExecRequest(sd);
        }
        SleepThread();
    }
}

/* ee-2.9-991111 matched TU. */





__attribute__((section(".text.SetTimerHandler")))
void *SetTimerHandler(void *a, void *b, void *c, void *d)
{
    int state;
    void *r;

    state = DIntr();
    r = func_003B7400(a, b, c, d);
    if (state != 0) {
        EIntr();
    }
    return r;
}

/* ee-2.9-991111 matched TU. */







__attribute__((section(".text.StartTimerSystemTime")))
int StartTimerSystemTime(void)
{
    int state;
    int mode;

    state = DIntr();
    mode = T2_MODE;
    if (mode & 0x80) {
        if (state != 0) {
            EIntr();
        }
        return 1;
    }
    SetT2_B0001010_3B6A10((mode & 0xFFFFF3FF) | 0x80);
    SetNextComp(iGetTimerSystemTime());
    if (state != 0) {
        EIntr();
    }
    return 0;
}
