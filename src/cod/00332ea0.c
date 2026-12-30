/* cygnus-2.96: CD file handle read request: clamp the sector count to what is left of the file, issue
 * SRD_ReqRdCd and, in blocking mode, wait for it and advance the offset. */
#include "godhand/globals.h"
#include "godhand/iopReq.h"
#include "godhand/eeKernelFn.h"
#include "godhand/criFs.h"
extern char D_00454458[];
extern void func_00332808(DvCiHn *hn, char *msg);
extern int sceCdSync(int mode);
extern void CdSrd_finishRead(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

__attribute__((section(".text.dvCiReqRd")))
int dvCiReqRd(DvCiHn *hn, int nsct, void *buf)
{
    IopReq *srd;
    int ret;

    if (hn == 0) {
        func_00332808(hn, D_00454458);
        return 0;
    }
    if (nsct < 0) {
        func_00332808(hn, D_00454470);
        return 0;
    }
    if (buf == 0) {
        func_00332808(hn, D_00454490);
        return 0;
    }
    if (hn->stat == 2)
        return 0;
    if (nsct == 0) {
        hn->stat = 1;
        return 0;
    }
    srd = SRD_Create();
    hn->req = srd;
    if (srd == 0)
        return 0;
    hn->mode.trycount = D_003D9DD0[0];
    hn->mode.spindlctrl = D_003D9DD0[1];
    hn->mode.datapattern = D_003D9DD0[2];
    hn->buf = buf;
    hn->rqsct = MIN(nsct, hn->fsct - hn->ofs);
    func_003B0640(buf, (char *)buf + hn->rqsct * 2048 - 1);
    if (SRD_ReqRdDvd(hn->req, hn->file.lsn + hn->ofs, hn->rqsct, hn->buf,
                     &hn->mode) == 0) {
        SRD_Destroy(hn->req);
        return 0;
    }
    if (D_003D9DD4 == 1) {
        sceCdSync(0);
        SRD_WaitForExecServer();
        CdSrd_finishRead();
        SRD_WaitComplete(hn->req);
        SRD_Destroy(hn->req);
        hn->req = 0;
        hn->rdsct = nsct;
        hn->stat = 1;
        ret = hn->rqsct;
        hn->ofs += ret;
    } else {
        hn->stat = 2;
        ret = hn->rqsct;
    }
    return ret;
}
