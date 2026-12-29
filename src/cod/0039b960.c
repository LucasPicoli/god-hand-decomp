/* ee-2.9-991111 matched TU. */
/* SCE libmpeg: _doCSC2, IPU colour conversion of a whole picture. */
#include "godhand/eeKernel.h"
#include "godhand/sceMpeg.h"

#define IPU_CMD     (*(volatile unsigned int *)0x10002000)  /* cast: a register */
#define IPU_CTRL    (*(volatile int *)0x10002010)  /* cast: a register */
#define D3_CHCR     (*(volatile unsigned int *)0x1000B000)  /* cast: a register */
#define D3_MADR     (*(volatile unsigned int *)0x1000B010)  /* cast: a register */
#define D3_QWC      (*(volatile unsigned int *)0x1000B020)  /* cast: a register */
#define D_STAT      (*(volatile unsigned int *)0x1000E010)  /* cast: a register */

#define IPU_CMD_CSC     0x70000000
#define DMA_CH_IPU_FROM 3

/* Colour-convert mbCount macroblocks into buf in 1023-macroblock commands,
 * the channel 3 handler starting each next one, and report a transfer the
 * handler found left over. */
__attribute__((section(".text._doCSC2")))
void _doCSC2(MpegDec *dec, unsigned int buf, int mbCount)
{
    MpegCbData cb;
    MpegCscWork w;
    int hid;
    int oldstat;
    /* quadwords per command; its own local, as in MpegCsc_run (0039bb20.c): written at the store,
     * 6 words differ (of 112) */
    unsigned int qwc = 1023 << 6;

    w.total = mbCount / 1023 + 1;
    w.rem = mbCount;
    w.madr = (buf + 0xFFC00) & 0x0FFFFFFF;
    w.err = 0;
    w.n = 0;
    while (IPU_CTRL < 0)
        ;
    /* cast: _ch3dmaCSC takes its argument as the MpegCscWork it is */
    hid = AddDmacHandler2(DMA_CH_IPU_FROM, (int (*)(int, void *))_ch3dmaCSC, 0, &w);
    D_STAT = 8;
    func_003B0810(DMA_CH_IPU_FROM);
    oldstat = DIntr();
    D3_MADR = buf & 0x0FFFFFFF;
    D3_QWC = qwc;
    D3_CHCR = 0x100;
    if (oldstat)
        EIntr();
    IPU_CMD = IPU_CMD_CSC | 1023;
    cb.type = 4;
    _sceMpegDispatchMpegCallback(dec->mp, &cb.type);
    while (w.n < w.total)
        ;
    if (w.err)
        _sceMpegError(dec, D_0045E5F8);
    while (IPU_CTRL < 0)
        ;
    func_003B07A8(DMA_CH_IPU_FROM);
    RemoveDmacHandler(DMA_CH_IPU_FROM, hid);
}
