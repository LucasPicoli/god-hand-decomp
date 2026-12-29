/* cygnus-2.96: adxt_StartAfs, ADX stream start by file id: look the file up in the AFS partition
 * and begin playback, or report the missing stream and enter the error state. */
#include "godhand/adxPly.h"
#include "godhand/adxf.h"
#include "godhand/globals.h"

__attribute__((section(".text.adxt_StartAfs")))
void adxt_StartAfs(AdxPly *adxt, int patid, int fid)
{
    char buf[0x10];
    void *dir;
    int ofst, nsct;

    if (adxt == 0) {
        func_0033F130(D_00452748);
        return;
    }
    ADXT_Stop(adxt);
    if (ADXF_GetFnameRangeEx(patid, fid, adxt->fnameBuf, &dir, &ofst, &nsct) != 0)
        return;
    if (adxt->stm == 0) {
        ADXERR_ItoA2(patid, fid, buf, 0x10);
        func_0033F1A8(D_00452778, buf);
        adxt->ercode = -1;
        adxt->stat = ADXT_STAT_ERROR;
        return;
    }
    adxt->fname = adxt->fnameBuf;
    adxt->dir = dir;
    adxt->fileOfst = ofst;
    adxt->fileNsct = nsct;
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->startReq = 1;
    adxt->pmode = ADXT_PMODE_AFS;
    ADXT_SetLnkSw(adxt, 0);
}
