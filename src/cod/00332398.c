/* cygnus-2.96: IOP transfer pump: hand a finished receive to its callback, then fill the buffer and
 * start the next DMA to the IOP. */
#include "godhand/globals.h"
#include "godhand/eeKernelFn.h"
#include "godhand/IopXfer.h"

extern int func_003B2148(sceSifDmaData *dma, int n);

__attribute__((section(".text.DTX_ExecHndl")))
void DTX_ExecHndl(IopXfer *x)
{
    D_003D84B8++;
    if (x->state == 1 && x->count < x->hdr->seq) {
        func_003B0640(x->buf, x->size + x->buf - 1);
        x->recv(x->recvArg, x->buf, x->size);
        x->count = x->hdr->seq;
        x->state = 0;
    }
    if ((*(int *)x & 0xFFFF00) != 0x10000) {
        return;
    }
    if (D_003D84AC != 1) {
        return;
    }
    x->fill(x->fillArg, x->buf, x->size);
    x->count++;
    x->hdr->seq = x->count;
    SyncDCache(x->buf, x->buf + x->size - 1);
    func_003B0640(x->buf, x->buf + x->size + 0x3F);
    /* (unsigned int), (void *): the address is masked as a word; dest is an IOP address */
    x->dma.data = (void *)((unsigned int)x->buf & 0x0FFFFFFF);
    x->dma.addr = (void *)x->dest;
    x->dma.size = x->dsize;
    x->dma.mode = 0;
    while ((x->id = func_003B2148(&x->dma, 1)) == 0) {
    }
    x->state = 1;
}
