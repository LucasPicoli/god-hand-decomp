/* cygnus-2.96: func_0032E150, returns the sample count of a playing AIX file: the
 * demultiplexer's total, or the first track's. */
#include "godhand/globals.h"
#include "godhand/criAix.h"
extern int AIXSJD_GetTotalNumSmpl(void *dec);
extern int func_0032A4A8(AdxPly *adxt);

__attribute__((section(".text.func_0032E150")))
int func_0032E150(AixpHn *hn)
{
    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452D78);
        return -1;
    }
    if (hn->stat >= AIXP_STAT_PREP && hn->stat <= AIXP_STAT_PLAYEND) {
        switch (func_0032F570(hn->dmx)) {
        case 0:
            return AIXSJD_GetTotalNumSmpl(hn->dmx);
        case 1:
            return func_0032A4A8(hn->adxt[0]);
        }
    }
    return 0;
}
