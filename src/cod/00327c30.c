/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/ADXStm.h"
#include "godhand/sftim.h"

/* Take the first free stream of the D_003D04C0 entries from D_003D04BC on and set it
 * up on fd, not rt; 0 when none is free. */
__attribute__((section(".text.ADXSTMF_CreateCvfs")))
ADXStm *ADXSTMF_CreateCvfs(int *fd, int ofst, int size, SjObj *sj) {
    int i;
    ADXStm *e = 0;
    for (i = 0; i < D_003D04C0; i++) {
        e = &D_003D04D0[D_003D04BC + i];
        if (e->used == ADXSTM_FREE) break;
    }
    if (i == D_003D04C0) return 0;
    ADXSTMF_SetupHandleMember(e, fd, ofst, size, sj);
    e->rt = 0;
    return e;
}

/* Set ft's time from its time code, counted from the start record's (rec[0]), and copy its record
 * to the longest one (rec[1]) when its time is not below that. */
__attribute__((section(".text.sfmpv_CalcFrmTtu")))
void sfmpv_CalcFrmTtu(SftimHn *hn, SfdFrm *ft)
{
    SftimWork *tim = &hn->tim;
    int time, unit;
    int diff;

    SFTIM_Tc2Time(&ft->rec.tc, &time, &unit);
    diff = time - tim->rec[0].time;
    ft->rec.valid = 1;
    ft->rec.time = diff;
    ft->rec.unit = unit;
    if (diff >= tim->rec[1].time) {
        tim->rec[1] = ft->rec;
    }
}
