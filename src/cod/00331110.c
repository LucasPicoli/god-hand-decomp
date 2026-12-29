/* cygnus-2.96 matched TU. */
#include "godhand/criCbTbl.h"
#include "godhand/iopReq.h"

extern int sceCdSync(int mode);

__attribute__((section(".text.SRD_ReqRdDvd")))
int SRD_ReqRdDvd(IopReq *srd, unsigned int lsn, unsigned int nsct, void *buf, sceCdRMode *mode)
{
    int ret;
    int busy;

    ret = 0;
    SRD_SetHistory(0x1200);
    busy = sceCdSync(1);
    SRD_SetHistory(0x1201);
    if (busy == 1) {
        return 0;
    }
    Forward33B568_33B688();
    if (srd->state == SRD_STAT_IDLE || srd->state == SRD_STAT_DONE || srd->state == SRD_STAT_ERR) {
        srd->devtype = 1;
        srd->state = SRD_STAT_REQ;
        srd->d_lsn = lsn;
        srd->d_mode = *mode;
        srd->d_sct = nsct;
        srd->d_buf = buf;
        srd->break_flg = 0;
        ret = 1;
    }
    Forward33B5C8_33B6B8();
    return ret;
}
