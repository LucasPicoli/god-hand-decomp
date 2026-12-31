/* ee-2.9-991111 matched TU. */
#include "godhand/criStm.h"
#include "godhand/sif.h"

/* Copy list's n transfers, add one that sends the 16 bytes of D_00460040 to the IOP's command
 * buffer (end of transfer, interrupting the IOP), and start them all with SifSetDma, or with
 * isceSifSetDma when intr is nonzero. Returns the DMA id, or 0 without sending when n is 32 or
 * more. */
__attribute__((section(".text.func_003B2080")))
unsigned int func_003B2080(sceSifDmaData *list, int n, int intr)
{
    SifDmaWords dma[32]; /* as sceSifDmaData, 16 words differ (of 50) */

    if (n < 32) {
        func_003A5148(dma, list, n * sizeof(sceSifDmaData));
        dma[n].data = (unsigned int)D_00460040;        /* the address as a word */
        dma[n].addr = (unsigned int)D_0077E518.iopbuf; /* the address as a word */
        dma[n].size = 0x10;
        dma[n].mode = SIF_DMA_INT_O | SIF_DMA_ERT;
        n++;
        /* SifDmaWords is sceSifDmaData's layout */
        if (intr == 0)
            return SifSetDma((sceSifDmaData *)dma, n);
        return isceSifSetDma((sceSifDmaData *)dma, n);
    }
    return 0;
}
