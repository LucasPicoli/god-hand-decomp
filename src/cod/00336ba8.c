#include "godhand/globals.h"
#include "godhand/adxPly.h"
#include "godhand/adxbObj.h"

extern void ADXT_Stop(AdxPly *adxt);
extern void func_00336CE0(AdxPly *adxt);
extern void PL2ENC_Init(int);
extern void PL2ENC_SetCbErr(void (*fn)(int, int), int arg);
extern void Forward33B658_325C60(void);
extern void Forward33B670_325C78(void);
extern void Forward33F130_336E70(int a0, int a1);
extern void PL2LINK_DetachDolbyProLogicII(void *a0);

__attribute__((section(".text.ADXT_AttachDolbyProLogicII")))
void ADXT_AttachDolbyProLogicII(AdxPly *adxt, int a1, int a2)
{
    ADX_BASIC *w;
    void *enc;

    if (adxt->maxnch < 2) {
        func_0033F130(D_00455290);
        return;
    }
    ADXT_Stop(adxt);
    func_00336CE0(adxt);
    PL2ENC_SetCbErr(Forward33F130_336E70, 0);
    PL2ENC_Init(0);
    w = adxt->sjd->adxb;
    Forward33B658_325C60();
    enc = func_00340538(a1, a2);
    if (enc == 0) {
        func_0033F130(D_004552D0);
        return;
    }
    PL2ENC_SetPos(enc, w->pl2posx, w->pl2posy);
    w->pl2enc = enc;
    D_003D1424 = PL2LINK_DetachDolbyProLogicII;
    D_003E9D4C = PL2LINK_Encode;
    D_003E9D50 = Forward3406D0_336E20;
    D_003CF9EC = Forward340A20_336E58;
    Forward33B670_325C78();
}
