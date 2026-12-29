/* cygnus-2.96: sets the stream parameters between the lock/unlock trampolines. */
#include "godhand/Obj3290Pool.h"

__attribute__((section(".text.adxstm_BindFileNw")))
void adxstm_BindFileNw(ADXStm *stm, char *fname, void *dir, int ofst, int nsct)
{
    Obj3290_Tramp_0033E678_9028();
    stm->ofst = ofst;
    stm->size = nsct << ADXSTM_SECTOR_SHIFT;
    stm->nsct = nsct;
    stm->fname = fname;
    stm->dir = dir;
    stm->openReq = 1;
    Obj3290_Tramp_0033E690_9040();
}
