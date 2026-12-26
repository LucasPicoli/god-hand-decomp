/* cygnus-2.96 matched TU. */

#include "godhand/criDtr.h"

extern int SifDmaStat(int id);

__attribute__((section(".text.DTR_Stop")))
void DTR_Stop(DtrObj *dtr)
{
    dtr->stat = 0;
    if (dtr->trnflg == 1) {
        while (SifDmaStat(dtr->dmaId) >= 0) {
        }
        dtr->src->vt->putChunk(dtr->src, SJ_LANE_FREE, &dtr->srcCk);
        dtr->srcCk.data = 0;
        dtr->srcCk.len = 0;
        dtr->dst->vt->putChunk(dtr->dst, SJ_LANE_FULL, &dtr->dstCk);
        dtr->dstCk.data = 0;
        dtr->trnflg = 0;
        dtr->dstCk.len = 0;
        dtr->total += dtr->srcCk.len;
    }
}
