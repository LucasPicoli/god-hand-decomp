/* cygnus-2.96: htCiStopTr, stop a running stream: cancel its request, then poll until it leaves
 * state 2 (giving up with an error after 0x63FFF6 polls) and reset it. */
#include "godhand/globals.h"
#include "godhand/iopReq.h"
#include "godhand/criFs.h"

extern void func_00334008(HtCiHn *hn, char *msg);
extern void CdSrd_finishRead(void);
extern void htCiExecServer(void);
extern int func_00334A90(HtCiHn *hn);
extern void func_00333FD8(void);
extern void ADXPS2_PrintfErr(char *msg);

__attribute__((section(".text.htCiStopTr")))
void htCiStopTr(HtCiHn *hn)
{
    int n = 0;

    if (hn == 0) {
        func_00334008(hn, D_004549C0);
        return;
    }
    if ((unsigned char)hn->stat < 2)
        return;
    if (hn->req != 0)
        SRD_Break(hn->req);
    for (;;) {
        CdSrd_finishRead();
        htCiExecServer();
        func_00334A90(hn);
        if (hn->stat != 2)
            break;
        if (++n > 0x63FFF6) {
            ADXPS2_PrintfErr(D_004549D8);
            break;
        }
        func_00333FD8();
    }
    hn->stat = 0;
    hn->rdsct = 0;
}
