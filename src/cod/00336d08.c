/* cygnus-2.96: ADXT_SetOutPos, sets the position of the Pro Logic II encoder of a handle with two
 * channels. */
#include "godhand/globals.h"
#include "godhand/adxPly.h"
#include "godhand/adxbObj.h"

__attribute__((section(".text.ADXT_SetOutPos")))
void ADXT_SetOutPos(AdxPly *adxt, int x, int y)
{
    ADX_BASIC *c;
    void *enc;

    if (adxt == 0) {
        func_0033F130(D_00455308);
        return;
    }
    c = adxt->sjd->adxb;
    enc = c->pl2enc;
    if (adxt->maxnch < 2 || enc == 0) {
        func_0033F130(D_00455330);
        return;
    }
    PL2ENC_SetPos(enc, x, y);
    c->pl2posx = x;
    c->pl2posy = y;
}
