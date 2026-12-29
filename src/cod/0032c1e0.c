/* cygnus-2.96: Sofdec stream setup (0x32BE10) and stream feed (0x32C1E0). */
#include "godhand/adxPly.h"
#include "godhand/adxsjd.h"

extern int ADXSJD_GetLpStartOfst(void *sj);
extern void Obj3270_SetField_3C(void *sj, int v);

__attribute__((section(".text.adxt_eos_entry")))
void adxt_eos_entry(char *self)
{
    AdxPly *adxt = (AdxPly *)self;      /* cast: the callback's argument */
    ADXStm *stm = adxt->stm;
    AdxSjd *sjd = adxt->sjd;
    int ofs;

    if (stm == 0 || sjd == 0) {
        return;
    }
    ofs = ADXSJD_GetLpStartOfst(sjd);
    if (adxt->pmode == 4) {
        ADXSTM_SetEos(adxt->stm, 0x7FFFFFFF);
    } else if (adxt->lpflg == 0) {
        if (Obj3270_GetField_30(adxt->sjd) >= adxt->lpPos) {
            Obj3270_SetField_3C(adxt->sjd, -1);
        }
        ADXSTM_SetEos(adxt->stm, 0x7FFFFFFF);
    } else {
        func_003280D8(stm, ofs / 2048);
    }
}

