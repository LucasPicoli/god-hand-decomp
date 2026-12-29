/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/sif.h"

__attribute__((section(".text.sceSifRegisterRpc")))
void sceSifRegisterRpc(sceSifServeData *sd, unsigned int command,
                   sceSifRpcFunc func, void *buff,
                   sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *qd)
{
    sceSifServeData *p;
    sceSifServeData *s;

    DIntr();
    sd->command = command;
    sd->func = func;
    sd->buff = buff;
    sd->cfunc = cfunc;
    sd->cbuff = cbuff;
    sd->next = 0;
    sd->link = 0;
    sd->base = qd;
    p = qd->link;
    if (p == 0) {
        qd->link = sd;
    } else {
        s = p;
        while (s->link != 0) {
            s = s->link;
        }
        s->link = sd;
    }
    EIntr();
}
