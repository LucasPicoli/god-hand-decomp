/* cygnus-2.96 matched TU. */
#include "godhand/adxPly.h"
#include "godhand/lsc.h"

__attribute__((section(".text.func_0032D0F8")))
int func_0032D0F8(AdxPly *adxt)
{
    LSC_OBJ *lsc;
    void *stm;
    if (adxt == 0) return 0;
    if (adxt->stm == 0) {
        lsc = adxt->lsc;
        if (lsc == 0) return 0;
        stm = lsc->fp;
        if (stm != 0) return func_00328F30(stm);
        return 0;
    }
    return func_00328F30(adxt->stm);
}
