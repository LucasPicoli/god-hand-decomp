/* ee-2.9-991111 matched TU. */
#include "godhand/sif.h"

extern void  iSetTimerAlarm(int usec, void *handler, void *arg);
extern unsigned int _alarm_rdata(int id, int t, int c, void *rd);

__attribute__((section(".text._request_rdata")))
void _request_rdata(void *packet, void *q)
{
    sceSifRpcPkt *rq = packet;
    sceSifRpcPkt *p;
    unsigned int rec;
    sceSifRpcPkt *paddr;
    sceSifClientData *client;

    rec = rq->rec;
    if (rec & 4) {
        p = _sceRpcGetFPacket2(q, rec >> 16);
    } else {
        p = _sceRpcGetFPacket(q);
    }
    paddr = rq->paddr;
    client = rq->client;
    p->paddr = paddr;
    p->client = client;
    p->u.rdataEnd.fcode = SIF_CMD_RPC_RDATA;
    p->u.rdataEnd.src = rq->u.rdata.src;
    p->u.rdataEnd.dst = rq->u.rdata.dst;
    p->u.rdataEnd.size = rq->u.rdata.size;
    if (isceSifSendCmd(SIF_CMD_RPC_END, p, 64, rq->u.rdata.src, rq->u.rdata.dst,
                       rq->u.rdata.size) == 0) {
        iSetTimerAlarm(0x800, (void *)_alarm_rdata, p);
    }
}
