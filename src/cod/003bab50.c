/* ee-2.9-991111 matched TU. */
#include "godhand/eeRegs.h"
#include "godhand/sceMpeg.h"

extern void func_003BA9F0(u_int chcr);
extern void setD3_CHCR_3BA978(u_int v);

__attribute__((section(".text.sceIpuRestartDMA")))
void sceIpuRestartDMA(sceIpuDMA *d)
{
    u_int c;
    u_int bp;
    u_int n;
    u_int madr;
    u_int qwc;

    c = d->ipubp;
    bp = c & 0x7F;
    n = ((c >> 16) & 0x3) + ((c >> 8) & 0xF);
    madr = d->d4madr - (n << 4);
    qwc  = d->d4qwc + n;
    if (d->d3madr != 0 && d->d3qwc != 0) {
        D3_MADR = d->d3madr;
        D3_QWC = d->d3qwc;
        setD3_CHCR_3BA978(d->d3chcr | 0x100);
    }
    while (IPU_BUSY) {
        ;
    }
    IPU_CMD = bp;
    while (IPU_BUSY) {
        ;
    }
    if (madr != 0 && qwc != 0) {
        D4_MADR = madr;
        D4_TADR = d->d4tadr;
        D4_QWC = qwc;
        func_003BA9F0(d->d4chcr | 0x100);
    }
}
