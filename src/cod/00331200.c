/* cygnus-2.96 matched TU. */
#include "godhand/criCbTbl.h"
#include "godhand/iopReq.h"

__attribute__((section(".text.SRD_ReqRdHst")))
int SRD_ReqRdHst(IopReq *srd, int h_fd, int h_skpos, unsigned long h_byte, void *h_buf)
{
    int ret;

    ret = 0;
    Forward33B568_33B688();
    if (srd->state == SRD_STAT_IDLE || srd->state == SRD_STAT_DONE || srd->state == SRD_STAT_ERR) {
        srd->devtype = 2;
        srd->state = SRD_STAT_REQ;
        srd->handle = h_fd;
        srd->h_buf = h_buf;
        srd->h_byte = h_byte;
        srd->h_skpos = h_skpos;
        srd->break_flg = 0;
        ret = 1;
    }
    Forward33B5C8_33B6B8();
    return ret;
}
