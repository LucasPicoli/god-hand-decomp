/* cygnus-2.96: ADXB_ExecOneAdx, one ADX decode step. Asks getwrfunc for the write position and
 * starts the block decoder. When the pass has ended, runs the output through the Pro Logic II
 * encoder if there is one, wraps the ring and reports the pass to addwrfunc. */
#include "godhand/criSj.h"
#include "godhand/adxbObj.h"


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

/* One decode step of a stream, by its format (one it doesn't know decodes nothing), then the
 * decode callback when one is set. */
__attribute__((section(".text.ADXB_ExecHndl")))
void ADXB_ExecHndl(ADX_BASIC *adx)
{
    if (adx->fmttype == ADXB_FMT_ADX) {
        ADXB_ExecOneAdx(adx);
    } else if (adx->fmttype == ADXB_FMT_AHX) {
        ADXB_ExecOneAhx(adx);
    } else if (adx->fmttype == ADXB_FMT_SPSD) {
        func_0033DBD8(adx);
    } else if (adx->fmttype == ADXB_FMT_AIFF) {
        ADXB_ExecOneAiff(adx);
    } else if (adx->fmttype == ADXB_FMT_AU) {
        ADXB_ExecOneAu(adx);
    } else if (adx->fmttype == ADXB_FMT_WAV) {
        ADXB_ExecOneWav(adx);
    } else if (adx->fmttype == ADXB_FMT_AC3) {
        ADXB_ExecOneAc3(adx);
    }
    if (adx->decCb != 0) {
        adxb_dec_cb_proc(adx);
    }
}
