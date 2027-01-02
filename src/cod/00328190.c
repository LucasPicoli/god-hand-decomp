/* cygnus-2.96 */
#include "godhand/ADXStm.h"

__attribute__((section(".text.adxstm_start_sub")))
void adxstm_start_sub(ADXStm *self)
{
    int nsct = self->nsct;

    self->rdbytes = 0;
    self->retry = 0;
    if (nsct == 0)
        self->stat = ADXSTM_STAT_EOF;
    else
        self->stat = ADXSTM_STAT_BUSY;
    self->reading = 0;
    self->ck.data = 0;
    self->ck.len = 0;
    self->unk47 = 1;
}
