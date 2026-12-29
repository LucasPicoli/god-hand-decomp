/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 */
#include "godhand/gp.h"
#include "godhand/sceSnprintf.h"
#include "godhand/eeKernel.h"
#include "godhand/sif.h"

__attribute__((section(".text._request_end")))
void _request_end(void *packet, void *data)
{
    sceSifRpcPkt *pkt = packet;
    sceSifClientData *c;

    switch (pkt->u.bindEnd.fcode) {
    case SIF_CMD_RPC_CALL:
        c = pkt->client;
        if (c->efunc != 0) {
            void *oldgp = SetGp(c->gp);
            c->efunc(c->epara);
            SetGp(oldgp);
            c = pkt->client;
        }
        break;
    case SIF_CMD_RPC_BIND:
        c = pkt->client;
        c->server = pkt->u.bindEnd.server;
        c->buff = pkt->u.bindEnd.buff;
        break;
    case 0x8000000B:
    default:
        c = pkt->client;
        break;
    }
    if (c->sema >= 0)
        iSignalSema(c->sema);
    func_003B2B70(c->paddr);
    c->paddr = 0;
}

/* ee-2.9-991111 */

__attribute__((section(".text.ftoi")))
int ftoi(unsigned long d)
{
    long e;

    e = (long)((d << 1) >> 53);
    e = e - 0x433;
    if (e < -0x35)
        return 0;
    if (e >= 0xD)
        return 0x270F;
    d = (d << 12) >> 12;
    d = d | ((unsigned long)0x8000 << 37);
    if (e < 0) {
        e = -e;
        d = d >> (e - 2);
        if ((d & 3) == 3)
            d = (d >> 2) + 1;
        else
            d = d >> 2;
    } else {
        d = d << e;
    }
    return (int)d;
}
