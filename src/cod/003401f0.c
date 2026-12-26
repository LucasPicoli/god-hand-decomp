/* cygnus-2.96 matched TU. */
#include "godhand/criDtr.h"
#include "godhand/criStm.h"

extern char D_00456B00[];       /* "i:%d DTR_MAX_OBJ:%d\n" */
extern void *memset(void *dst, int c, unsigned int n);
extern void Forward33B658_3389F8(void);
extern void Forward33B670_338A10(void);

/* Takes a free object to move data from src to dst; logs and returns 0 when all are used.
 * Indexing the pool each time is what matches: stepping dtr, 14 words differ (of 59). The
 * stores after memset: in field order, 60 for 59 instructions. */
__attribute__((section(".text.DTR_Create")))
DtrObj *DTR_Create(SjObj *src, SjObj *dst)
{
    DtrObj *dtr;
    int i;

    Forward33B658_3389F8();
    for (i = 0; i < DTR_MAX_OBJ; i++) {
        dtr = &D_003EBC20[i];
        if (dtr->used == 0)
            break;
    }
    if (i == DTR_MAX_OBJ) {
        ADXPS2_PrintfErr(D_00456B00, i, DTR_MAX_OBJ);
        dtr = 0;
    } else {
        /* memset, not func_003A52F0: both link to 0x3A52F0 (SLUS_215.03.lcf:261), but only the name
         * the compiler knows matches; the other is 58 for 59 instructions. */
        memset(dtr, 0, sizeof(DtrObj));
        dtr->stat = 0;
        dtr->unit = 0x40;
        dtr->src = src;
        dtr->dst = dst;
        dtr->trnflg = 0;
        dtr->srcLane = SJ_LANE_FULL;
        dtr->used = 1;
        dtr->dstLane = SJ_LANE_FREE;
    }
    Forward33B670_338A10();
    return dtr;
}
