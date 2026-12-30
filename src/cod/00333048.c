#include "godhand/globals.h"
#include "godhand/iopReq.h"
#include "godhand/criStm.h"
#include "godhand/criFs.h"
extern char D_00454458[];
extern void func_00332808(DvCiHn *, char *);
extern void CdSrd_finishRead(void);
extern void dvCiExecServer(void);
extern int func_00333130(DvCiHn *);

__attribute__((section(".text.dvCiStopTr")))
void dvCiStopTr(DvCiHn *o)
{
    int n;

    n = 0;
    if (o == 0) {
        func_00332808(o, D_00454458);
        return;
    }
    if ((unsigned char)o->stat < 2) {
        return;
    }
    if (o->req != 0) {
        SRD_Break(o->req);
    }
    for (;;) {
        CdSrd_finishRead();
        dvCiExecServer();
        func_00333130(o);
        if (o->stat != 2) {
            break;
        }
        n++;
        if (n > 0x9FFFF) {
            ADXPS2_PrintfErr(D_004544B8);
            break;
        }
    }
    o->stat = 0;
    o->rdsct = 0;
}
