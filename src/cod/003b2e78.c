/* ee-2.9-991111 matched TU. */
#include "godhand/sif.h"

extern void _alarm_bind(void *p);
extern void iSetTimerAlarm(int a, void (*f)(void *), void *p);

__attribute__((section(".text._request_bind")))
void _request_bind(void *packet, void *q)
{
    sceSifRpcPkt *cd = packet;
    sceSifRpcPkt *p;
    sceSifServeData *sd;

    p = _sceRpcGetFPacket(q);
    {
        sceSifRpcPkt *paddr = cd->paddr;
        sceSifClientData *client = cd->client;
        p->paddr = paddr;
        p->client = client;
    }
    p->u.bindEnd.fcode = SIF_CMD_RPC_BIND;
    sd = _search_svdata(cd->u.bind.sid, q);
    if (sd == 0) {
        p->u.bindEnd.server = 0;
        p->u.bindEnd.buff = 0;
    } else {
        p->u.bindEnd.server = sd;
        p->u.bindEnd.buff = sd->buff;
    }
    if (isceSifSendCmd(SIF_CMD_RPC_END, p, 0x40, 0, 0, 0) == 0) {
        iSetTimerAlarm(0x800, _alarm_bind, p);
    }
}
