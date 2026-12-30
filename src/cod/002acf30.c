/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDManager.h"

/* Give back the last run handed out if it is buf and its job was queued under tag. 1 when the
 * run was given back. arg is not read. */
__attribute__((section(".text.func_002ACF30")))
int func_002ACF30(cIDManager *self, void *buf, int tag, int arg)
{
    int last;
    int n;

    if (self->poolUsed == 0) return 0;
    last = self->jobNum - 1;
    if (self->job[last].tag != tag) return 0;
    n = self->job[last].bufNum;
    if (self->pool + (self->poolUsed - n) * CIDMGR_BUF_SIZE != buf) return 0;
    self->jobNum = last;
    /* retail loads bufNum into one register twice, the second time after the jobNum store
     * (0x2ACF6C, 0x2ACF8C) */
    n = self->job[last].bufNum;
    self->poolUsed -= n;
    return 1;
}
