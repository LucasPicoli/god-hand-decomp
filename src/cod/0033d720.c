/* cygnus-2.96: ADXB decode step: report the parsed header and set up the decoder, then at the end of
 * the data apply the replay hook, flush and call the end callback. */
#include "godhand/adxbObj.h"

extern void Forward33B658_33E678(void);
extern void Forward33B670_33E690(void);

__attribute__((section(".text.ADXB_ExecOneAdx")))
void ADXB_ExecOneAdx(ADX_BASIC *adx)
{
    AdxDec *dec;
    int i;

    if (adx->stat == 1 && Obj33F8_GetWord_C_FA68(adx->xpd) == 0) {
        adx->getwrfunc(adx->getwrobj, &adx->dp.wpos, &adx->dp.nroom, &adx->dp.lp_nsmpl);
        ADXB_EvokeDecode(adx);
        adx->stat = 2;
    }
    if (adx->stat != 2)
        return;
    ADXPD_ExecHndl(adx->xpd);
    if (Obj33F8_GetWord_C_FA68(adx->xpd) != 3)
        return;
    if (adx->pl2enc != 0) {
        dec = adx->xpd;
        Forward33B658_33E678();
        for (i = 0; i < dec->ndecblk * 32; i++)
            D_003E9D4C(adx, dec->obufL[i], &dec->obufL[i], &dec->obufR[i]);
        Forward33B670_33E690();
    }
    ADXB_EndDecode(adx);
    ADXPD_Reset(adx->xpd);
    adx->addwrfunc(adx->addwrobj, adx->ndeclen, adx->ndecsmpl);
    adx->stat = 3;
}
