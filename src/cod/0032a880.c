/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/adxPly.h"

__attribute__((section(".text.adxt_GetOutPan")))
int adxt_GetOutPan(AdxPly *adxt, int ch)
{
    if (adxt == 0) {
        func_0033F130(D_00452228);
        return 0;
    }
    return adxt->outpan[ch];
}
