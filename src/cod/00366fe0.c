/* cygnus-2.96: mpsdec_DecOneHd, hands the program stream header under p to its parser by start code
 * (pack, system or packet header) and stores the start code kind; returns 1 for pack and system headers. */
#include "godhand/MpsDec.h"

__attribute__((section(".text.mpsdec_DecOneHd")))
int mpsdec_DecOneHd(MpsDec *d, unsigned char *p, int unused, int *len, int *kind)
{
    int ret;
    int k;

    *len = 0;
    k = MPS_CheckDelim(p);
    *kind = k;
    ret = 0;
    switch (k) {
    case MPS_DELIM_PACK:
        ret = 1;
        mpsdec_DecPackHd(d, p, len);
        break;
    case MPS_DELIM_SYSHDR:
        ret = 1;
        mpsdec_DecSysHd(d, p, len);
        break;
    case MPS_DELIM_PES:
        mpsdec_DecPketHd(d, p, len, d->pktLenBytes);
        /* Retail reads the stream id's low byte (lbu at 0x3670C4); the int read: 1 instruction differs. */
        if (d->pktCb != 0)
            d->pktCb(d->pktCbObj, (unsigned char)d->pkt.streamId, d->pkt.pts);
        break;
    }
    return ret;
}
