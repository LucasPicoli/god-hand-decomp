#include "godhand/globals.h"
#include "godhand/adxPly.h"
extern int ADXSJD_GetDefPan(AdxSjd *sjd, int ch);
extern void Obj3260_Tramp_003387C8_D3F8(struct RnaObj *rna, int ch, int pan);

__attribute__((section(".text.adxt_SetOutPan")))
void adxt_SetOutPan(AdxPly *adxt, int ch, int pan)
{
    int base;
    int out;

    if (adxt == 0) {
        func_0033F130(D_004521C8);
        return;
    }
    if (adxt->useDef == 1) {
        base = ADXSJD_GetDefPan(adxt->sjd, ch);
        if (base == -128)
            base = 0;
    } else {
        base = 0;
    }
    if (D_003C7410 != 0) {
        out = 0;
    } else if (pan == -128) {
        if (Obj3270_GetVia4_0033CE98_77A0(adxt->sjd) == 2)
            out = ch == 0 ? -15 : 15;
        else
            out = 0;
        out += base;
    } else {
        out = pan + base;
    }
    adxt->outpan[ch] = pan;
    if (ch < adxt->maxnch)
        Obj3260_Tramp_003387C8_D3F8(adxt->rna, ch, out);
    else
        func_0033F130(D_004521F8);
}
