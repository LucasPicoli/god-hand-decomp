/* cygnus-2.96: IPU FIFO DMA restart. */

/* EE registers: IPU command and control, DMA channel 3 (from IPU), channel 4 (to IPU). */
#define IPU_CMD     (*(volatile unsigned int *)0x10002000)
#define IPU_CTRL    (*(volatile int *)0x10002010)
#define D3_MADR     (*(volatile unsigned int *)0x1000B010)
#define D3_QWC      (*(volatile unsigned int *)0x1000B020)
#define D4_MADR     (*(volatile unsigned int *)0x1000B410)
#define D4_QWC      (*(volatile unsigned int *)0x1000B420)
#define D4_TADR     (*(volatile unsigned int *)0x1000B430)
#include "godhand/sftim.h"

extern void WaitSema(int s);
extern void SignalSema(int s);
extern int getFIFOindex(ViBuf *vb, unsigned int p);
extern void setD3_CHCR(unsigned int v);
extern void func_00355880(unsigned int tag);

__attribute__((section(".text.viBufRestartDMA")))
int viBufRestartDMA(ViBuf *vb)
{
    unsigned int ctrl;
    unsigned int cur;
    unsigned int base;
    unsigned int madr;
    unsigned int qwc;
    unsigned int addr;
    unsigned int tag;
    unsigned int bp;
    int k;
    int ifc;
    int fp;
    int n;
    int sz;
    int id;
    int i0;
    int i1;

    WaitSema(vb->sema);
    /* (unsigned int): the DMA registers and tags take addresses as numbers */
    ctrl = vb->f38;
    cur = vb->f1C;
    ifc = (ctrl >> 8) & 0xF;
    fp = (ctrl >> 16) & 3;
    k = fp + ifc;
    madr = cur - k * 16;
    qwc = vb->f24 + k;
    bp = ctrl & 0x7F;
    addr = vb->f20;
    tag = vb->f28 | 0x100;
    if (madr < (unsigned int)vb->base) {
        sz = vb->nblk << 11;
        addr = vb->tagp & 0x0FFFFFFF;
        qwc = ((unsigned int)vb->base - madr) >> 4;
        madr += sz;
        if (cur == (unsigned int)vb->base || cur == (unsigned int)vb->base + sz)
            id = 0;
        else
            id = 3;
        tag = (vb->f28 & 0x0FFFFFFF) | (id << 28) | 0x100;
        if ((vb->nblk - vb->rd) % vb->nblk < 0 || (vb->nblk - vb->rd) % vb->nblk >= vb->rdofs) {
            vb->rd = vb->nblk - 1;
            vb->rdofs = vb->rdofs + 1;
        }
    } else {
        i0 = getFIFOindex(vb, cur);
        i1 = getFIFOindex(vb, madr);
        if (i0 != i1) {
            unsigned int a;
            int id2;
            unsigned int b;
            n = vb->nblk;
            base = (unsigned int)vb->base;
            a = base + (vb->f1C - base) % (unsigned int)(n << 11);
            b = base + (((vb->rd + vb->rdofs) % n) << 11);
            qwc = (base + (i0 << 11) - madr) >> 4;
            addr = ((i0 << 4) + vb->tagp) & 0x0FFFFFFF;
            id2 = 3;
            if (a == b)
                id2 = 0;
            tag = (vb->f28 & 0x0FFFFFFF) | (id2 << 28) | 0x100;
            if ((i1 + n - vb->rd) % n < 0 || (i1 + n - vb->rd) % n >= vb->rdofs) {
                vb->rd = i1;
                vb->rdofs = vb->rdofs + 1;
            }
        }
    }
    if (vb->f2C != 0 && vb->f30 != 0) {
        D3_MADR = vb->f2C;
        D3_QWC = vb->f30;
        setD3_CHCR(vb->f34 | 0x100);
    }
    while (IPU_CTRL < 0)
        ;
    IPU_CMD = bp;
    while (IPU_CTRL < 0)
        ;
    D4_MADR = madr;
    D4_TADR = addr;
    D4_QWC = qwc;
    if (vb->rdofs != 0)
        func_00355880(tag);
    IPU_CTRL = vb->f3C;
    vb->active = 1;
    SignalSema(vb->sema);
    return 1;
}
