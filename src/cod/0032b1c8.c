#include "godhand/globals.h"
#include "godhand/adxPly.h"

__attribute__((section(".text.adxt_SetLpFlg")))
void adxt_SetLpFlg(AdxPly *adxt, int flg)
{
    SjObj *sj;
    int n, pos, len;

    if (adxt == 0) {
        func_0033F130(D_00452560);
        return;
    }
    sj = adxt->sji;
    if (sj != 0)
        n = sj->vt->getNumData(sj, 1);
    else
        n = 0;
    if (adxt->pmode != 4 && adxt->lpflg == 1 && flg == 0) {
        pos = Obj3270_GetField_30(adxt->sjd) + n;
        n = ADXSJD_GetLpStartOfst(adxt->sjd);
        n = (n + 0x7FF) / 0x800 * 0x800;
        len = (GetVia4_Obj33C8_GetField_34_7878_327878(adxt->sjd) + 0x7FF) / 0x800 * 0x800 - n;
        if (len <= 0)
            adxt->lpPos = 0;
        else
            adxt->lpPos = (pos - n) / len * len + n;
    }
    adxt->lpflg = flg;
}
