/* ee-2.9-991111 matched TU. */

/* libkernl sifrpc.c */
#include "godhand/gp.h"
#include "godhand/globals.h"
#include "godhand/eeKernel.h"
#include "godhand/sif.h"

extern int   DeleteSema(int id);
extern int   WaitSema(int id);

__attribute__((section(".text.sceSifCallRpc")))
int sceSifCallRpc(sceSifClientData *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *recv, int rsize, void (*efunc)(void *), void *epara)
{
    sceSifRpcPkt *p;
    struct SemaParam sp;
    sceSifServeData *srv;

    p = _sceRpcGetPacket(&D_0077FF40);
    if (p == 0)
        return -1;
    cd->epara = epara;
    cd->pid = p->pid;
    cd->paddr = p;
    cd->efunc = efunc;
    cd->gp = GetGp();
    p->u.call.fno = fno;
    p->u.call.ssize = ssize;
    p->u.call.recv = recv;
    p->u.call.rsize = rsize;
    p->paddr = p;
    srv = cd->server;
    p->client = cd;
    p->u.call.server = srv;
    if ((mode & 2) == 0) {
        if (send == recv) {
            func_003B2850(send, (ssize < rsize) ? rsize : ssize);
        } else {
            if (ssize > 0)
                func_003B2850(send, ssize);
            if (rsize > 0)
                func_003B2850(recv, rsize);
        }
    }
    if (mode & 1) {
        if (efunc == 0) {
            p->u.call.rmode = 0;
        } else {
            p->u.call.rmode = 1;
        }
        cd->sema = -1;
        if (sceSifSendCmd(SIF_CMD_RPC_CALL, p, 64, send, cd->buff, ssize) != 0)
            return 0;
        func_003B2B70(p);
        return -2;
    } else {
        sp.initCount = 0;
        sp.option = (unsigned int)&D_00460070;
        sp.maxCount = 1;
        cd->sema = CreateSema(&sp);
        if (cd->sema < 0) {
            func_003B2B70(p);
            return -3;
        }
        p->u.call.rmode = 1;
        if (sceSifSendCmd(SIF_CMD_RPC_CALL, p, 64, send, cd->buff, ssize) == 0) {
            DeleteSema(cd->sema);
            func_003B2B70(p);
            return -2;
        }
        WaitSema(cd->sema);
        DeleteSema(cd->sema);
        return 0;
    }
}
