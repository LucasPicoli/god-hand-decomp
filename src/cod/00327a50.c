/* cygnus-2.96 matched TU. */
#include "godhand/Obj3290Pool.h"

/* Inside the CRI lock pair, set stm up to read size bytes of fd from sector ofst
 * into sj: the source, stat 1, not reading, at most 0x200 sectors a read and no
 * limit; nsct and nsct2 the size in sectors rounded up, cursct 0; when sj is set,
 * ndata0, ndata1 and ndata2 its free bytes (lane 0) plus its data (lane 1), and
 * when sj is 0 none of them; then used = ADXSTM_USED and unk44 = 0. */
__attribute__((section(".text.ADXSTMF_SetupHandleMember")))
void ADXSTMF_SetupHandleMember(ADXStm *stm, int *fd, int ofst, int size, SjObj *sj)
{
    int nsct;
    int n;

    Obj3290_Tramp_0033E678_9028();
    stm->fd = fd;
    stm->ofst = ofst;
    stm->sj = sj;
    stm->size = size;
    stm->stat = 1;
    stm->reading = 0;
    stm->sctsize = 0x200;               /* most sectors per read; adxstmf_stat_exec clamps to it */
    stm->limit = ADXSTM_NO_LIMIT;
    nsct = size / ADXSTM_SECTOR_SIZE;
    nsct += (size - nsct * ADXSTM_SECTOR_SIZE) > 0;
    stm->nsct = nsct;
    stm->nsct2 = nsct;
    stm->cursct = 0;
    if (sj != 0) {
        n = sj->vt->getNumData(sj, 0);
        n += sj->vt->getNumData(sj, 1);
        /* Retail's store order; field order makes 3 words differ. */
        stm->ndata2 = n;
        stm->ndata0 = n;
        stm->ndata1 = n;
    }
    stm->used = ADXSTM_USED;
    stm->unk44 = 0;
    Obj3290_Tramp_0033E690_9040();
}
