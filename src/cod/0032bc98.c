/* cygnus-2.96: adxt_StartFnameRange, starts a handle on a named file range: stops it, copies the
 * file name and sets the sector range, then kicks playback. */
#include "godhand/adxPly.h"
#include "godhand/criFs.h"
#include "godhand/globals.h"

__attribute__((section(".text.adxt_StartFnameRange")))
void adxt_StartFnameRange(AdxPly *adxt, const char *fname, int ofst, int nsct)
{
    if (adxt == 0 || fname == 0) {
        func_0033F130(D_004527A0);
        return;
    }
    ADXT_Stop(adxt);
    func_003A57C4(adxt->fnameBuf, fname);
    adxt->fname = adxt->fnameBuf;
    adxt->fileOfst = ofst;
    adxt->fileNsct = nsct;
    adxt->dir = 0;
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->startReq = 1;
    adxt->pmode = ADXT_PMODE_FNAME;
    ADXT_SetLnkSw(adxt, 0);
}
