/* cygnus-2.96: stream/SFD/sound singletons. */
#include "godhand/adxbObj.h"
#include "godhand/globals.h"

extern void func_0033F130(const char *msg);

__attribute__((section(".text.func_0033CE98")))
int func_0033CE98(ADX_BASIC *adxb)
{
    if (adxb->nch == 1 && adxb->pl2enc != 0) {
        return 2;
    }
    if (adxb == 0) {
        func_0033F130(D_004568D0);
        return -1;
    }
    return adxb->nch;
}
