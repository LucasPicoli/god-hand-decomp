/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/lsc.h"

extern void Forward33B658_335CE8(Sint32 *crs);
extern void Forward33B670_335D00(Sint32 *crs);

__attribute__((section(".text.LSC_Create")))
LSC_OBJ *LSC_Create(SjObj *sj)
{
    LSC_OBJ *lsc;
    Sint32 crs;
    Sint32 i;

    if (sj == 0) {
        LSC_CallErrFunc(D_00454BB8);
        return 0;
    }
    Forward33B658_335CE8(&crs);
    lsc = (LSC_OBJ *)lsc_Alloc();
    if (lsc == 0) {
        LSC_CallErrFunc(D_00454BE8);
        goto unlock;
    }
    lsc->stat = LSC_ST_STOP;
    lsc->sj = sj;
    lsc->bsize = sj->vt->getNumData(sj, SJ_LANE_FREE) + sj->vt->getNumData(sj, SJ_LANE_FULL);
    lsc->bufmin = lsc->bsize * 8 / 10;
    for (i = LSC_SINFO_NUM - 1; i >= 0; i--) {
        lsc->sinfo[i].stat = LSC_SI_QUEUED;
    }
    lsc->used = 1;
unlock:
    Forward33B670_335D00(&crs);
    return lsc;
}
