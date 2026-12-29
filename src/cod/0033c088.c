/* cygnus-2.96 matched TU. */

#include "godhand/adxPly.h"
#include "godhand/newlibString.h"

__attribute__((section(".text.ADXAMP_Start")))
void ADXAMP_Start(AdxAmp *amp)
{
    SjChunk ck;
    int i;
    SjObj *sj;
    int n;

    for (i = 0; i < amp->maxnch; i++) {
        amp->unk14[i] = 0;
    }
    amp->unk2C = 0;
    {
        for (i = 0; i < amp->maxnch; i++) {
            sj = amp->sji[i];
            sj->vt->reset(sj);
            n = sj->vt->getNumData(sj, SJ_LANE_FREE);
            sj->vt->getChunk(sj, SJ_LANE_FREE, n, &ck);
            func_003A52F0(ck.data, 0, ck.len);
            sj->vt->ungetChunk(sj, SJ_LANE_FREE, &ck);
        }
    }
    {
        for (i = 0; i < amp->maxnch; i++) {
            sj = amp->sjo[i];
            sj->vt->reset(sj);
            n = sj->vt->getNumData(sj, SJ_LANE_FREE);
            sj->vt->getChunk(sj, SJ_LANE_FREE, n, &ck);
            func_003A52F0(ck.data, 0, ck.len);
            sj->vt->ungetChunk(sj, SJ_LANE_FREE, &ck);
        }
    }
    amp->stat = 2;
}
