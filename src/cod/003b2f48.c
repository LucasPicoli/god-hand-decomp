/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/eeKernel.h"
#include "godhand/sif.h"

extern int   DeleteSema(int id);
extern int   WaitSema(int id);

__attribute__((section(".text.sceSifBindRpc")))
int sceSifBindRpc(sceSifClientData *cd, unsigned int sid, unsigned int mode)
{
    sceSifRpcPkt *p;
    struct SemaParam sp;

    cd->command = 0;
    cd->server = 0;
    p = _sceRpcGetPacket(&D_0077FF40);
    if (p == 0)
        return -1;
    cd->paddr = p;
    cd->pid = p->pid;
    p->u.bind.sid = sid;
    p->paddr = p;
    p->client = cd;
    if ((mode & 1) == 0) {
        sp.maxCount = 1;
        sp.option = (unsigned int)&D_00460060;
        sp.initCount = 0;
        cd->sema = CreateSema(&sp);
        if (cd->sema < 0) {
            func_003B2B70(p);
            return -3;
        }
        if (sceSifSendCmd(SIF_CMD_RPC_BIND, p, 64, 0, 0, 0) == 0) {
            func_003B2B70(p);
            DeleteSema(cd->sema);
            return -2;
        }
        WaitSema(cd->sema);
        DeleteSema(cd->sema);
        return 0;
    } else {
        cd->sema = -1;
        if (sceSifSendCmd(SIF_CMD_RPC_BIND, p, 64, 0, 0, 0) != 0)
            return 0;
        func_003B2B70(p);
        return -2;
    }
}
