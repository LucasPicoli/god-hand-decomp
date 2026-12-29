/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"

/* ee-2.9-991111 — SCE libmpeg 3.0.2, mpc.o :: dmaRefImage */
#include <godhand/sync.h>
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

#define D9_CHCR (*(volatile unsigned int *)0x1000D400)
#define D9_QWC  (*(volatile unsigned int *)0x1000D420)
#define D9_TADR (*(volatile unsigned int *)0x1000D430)
#define D9_SADR (*(volatile unsigned int *)0x1000D480)

#define DMATAG(addr, id, qwc) \
    (((unsigned long long)((unsigned int)(addr) & 0x0FFFFFFF) << 32) | ((unsigned long long)(id) << 28) | (unsigned long long)(qwc))

__attribute__((section(".text.dmaRefImage")))
void dmaRefImage(MpegDec *c)
{
    int i, n, mb, mb2, oldstat;
    int d;
    int id0, id1;
    unsigned long long *tag;

    if (c->uncached_mode != 0)
        return;
    mb = c->mcSet;
    n = c->mc[mb].num;
    tag = (unsigned long long *)(((unsigned int)D_0077C680 & 0x0FFFFFFF) | 0x20000000);
    for (i = 0; i < n; i++) {
        id0 = 3;
        tag[0] = DMATAG(c->mc[mb].refA[i], id0, 0x30);
        d = c->mc[mb].refB[i];
        if (i == n - 1) id1 = 0; else id1 = 3;
        tag[2] = DMATAG(d, id1, 0x30);
        tag += 4;
    }
    oldstat = DIntr();
    GH_SYNC();
    mb2 = c->mcSet;
    D9_SADR = c->mc[mb2].refBuf;
    D9_TADR = (unsigned int)D_0077C680;
    D9_QWC  = 0;
    D9_CHCR = 0x105;
    if (oldstat == 0)
        return;
    EIntr();
}
