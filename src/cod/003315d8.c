/* cygnus-2.96 matched TU. */
#include "godhand/iopReq.h"
#include "godhand/eeKernelFn.h"
#include "godhand/criCbTbl.h"

extern char D_00453EE8[];

/* While D_003D845C is set and req is reading, reads func_003999D0's result into D_003D8494, with
 * D_003D8464 at 1 during the call (and between Forward33B568_33B6A0 and Forward33B5C8_33B6D0 when
 * D_003D8458 is 1). A result other than 0, -1 and 0x20 is stored in req->err and printed, and gives
 * 1; everything else gives 0. */
__attribute__((section(".text.func_003315D8")))
int func_003315D8(IopReq *req)
{
    int err;

    if (D_003D845C == 0) {
        return 0;
    }
    if (req->state != SRD_STAT_READ) {
        return 0;
    }

    D_003D8464 = 1;
    if (D_003D8458 == 1) {
        Forward33B568_33B6A0();
        SRD_SetHistory(0x1400);
        err = func_003999D0();
        SRD_SetHistory(0x1401);
        Forward33B5C8_33B6D0();
    } else {
        SRD_SetHistory(0x1500);
        err = func_003999D0();
        SRD_SetHistory(0x1501);
    }

    D_003D8494 = err;
    D_003D8464 = 0;

    if (err != 0 && err != -1 && err != 0x20) {
        req->err = err;
        func_003B1F28(D_00453EE8, err);
        return 1;
    }
    return 0;
}
