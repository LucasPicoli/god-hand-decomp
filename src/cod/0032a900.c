/* cygnus-2.96: adxt_SetOutBalance, clamp the balance to -15..15 and pass it to the output
 * (-0x80 while D_003C7410 mutes). */
#include "godhand/globals.h"
#include "godhand/adxPly.h"

extern void Obj3260_Tramp_00338818_D410(struct RnaObj *rna, int pan);

__attribute__((section(".text.adxt_SetOutBalance")))
void adxt_SetOutBalance(AdxPly *adxt, int pan)
{
    if (adxt == 0) {
        func_0033F130(D_00452258);
        return;
    }
    if (pan < -15)
        adxt->outBalance = -15;
    else if (pan > 15)
        adxt->outBalance = 15;
    else
        adxt->outBalance = pan;
    if (D_003C7410 == 0)
        Obj3260_Tramp_00338818_D410(adxt->rna, adxt->outBalance);
    else
        Obj3260_Tramp_00338818_D410(adxt->rna, -0x80);
}
