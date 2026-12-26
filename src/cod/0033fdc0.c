/* cygnus-2.96: CRI stream DMA transfer kick. */
#include "godhand/criDtr.h"
#include "godhand/criSj.h"
#include "godhand/globals.h"

extern void ADXPS2_PrintfErr(const char *fmt, ...);
extern void SJ_SplitChunk(SjChunk *in, int n, SjChunk *out, SjChunk *rest);
extern void SyncDCache(void *start, void *end);
extern int func_003B2148(IopXferDma *dma, int ch);

__attribute__((section(".text.DTR_ExecHndl")))
void DTR_ExecHndl(DtrObj *x)
{
    SjChunk b0;
    SjChunk t0;
    SjChunk b1;
    SjChunk t1;
    int n;

    if (x->stat != 1)
        return;
    if (x->trnflg == 1) {
        x->src->vt->putChunk(x->src, SJ_LANE_FREE, &x->srcCk);
        x->srcCk.data = 0;
        x->srcCk.len = 0;
        x->dst->vt->putChunk(x->dst, SJ_LANE_FULL, &x->dstCk);
        x->dstCk.data = 0;
        x->dstCk.len = 0;
        /* Retail reads len after clearing it: total gains 0 and the check below never fires. */
        x->total += x->srcCk.len;
        x->trnflg = 0;
        if (x->srcCk.len != 0) {
            ADXPS2_PrintfErr(D_00456A10);
            for (;;)
                ;
        }
    }
    if (x->trnflg != 0)
        return;
    x->src->vt->getChunk(x->src, SJ_LANE_FULL, 0x7FFFFFFF, &b0);
    x->dst->vt->getChunk(x->dst, SJ_LANE_FREE, 0x7FFFFFFF, &b1);
    n = b1.len;
    if (b0.len < n)
        n = b0.len;
    n = (n / x->unit) * x->unit;
    SJ_SplitChunk(&b0, n, &b0, &t0);
    x->src->vt->ungetChunk(x->src, SJ_LANE_FULL, &t0);
    SJ_SplitChunk(&b1, n, &b1, &t1);
    x->dst->vt->ungetChunk(x->dst, SJ_LANE_FREE, &t1);
    if (n <= 0)
        return;
    if (b0.len & 0x3F) {
        ADXPS2_PrintfErr(D_00456A30);
        ADXPS2_PrintfErr(D_00456A58, b0.data, b1.data, b0.len);
        for (;;)
            ;
    }
    if ((int)b0.data & 0x3F) {
        ADXPS2_PrintfErr(D_00456A88);
        ADXPS2_PrintfErr(D_00456A58, b0.data, b1.data, b0.len);
        for (;;)
            ;
    }
    if ((int)b1.data & 0x3F) {
        ADXPS2_PrintfErr(D_00456AB0);
        ADXPS2_PrintfErr(D_00456A58, b0.data, b1.data, b0.len);
        for (;;)
            ;
    }
    SyncDCache(b0.data, b0.data + b0.len - 1);
    /* (int): the DMA packet holds both addresses as words. */
    x->dma.data = (int)b0.data & 0x0FFFFFFF;
    x->dma.addr = (int)b1.data;     /* (int): as above */
    x->dma.size = b0.len;
    x->dma.mode = 0;
    x->dmaId = func_003B2148(&x->dma, 1);
    if (x->dmaId == 0) {
        x->src->vt->ungetChunk(x->src, SJ_LANE_FULL, &b0);
        x->dst->vt->ungetChunk(x->dst, SJ_LANE_FREE, &b1);
        return;
    }
    x->srcCk = b0;
    x->dstCk = b1;
    x->trnflg = 1;
}
