/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/seqNode.h"

__attribute__((section(".text.func_00375050")))
int func_00375050(int handle, short fade) {
    SeqCmd *c;

    c = func_0037D170();
    if (c == 0) {
        return -1;
    }
    c->used = 1;
    c->owner = handle;
    c->slotId = 0;
    c->flags = SEQCMD_F_STOP;
    c->mask = 1;
    c->all = 0;
    c->arg = fade;
    c->link = -1;
    c->trkId = 0;
    c->plBitFlag = 0;
    c->plSteVol = 0;
    c->plSrdVol = 0;
    c->plStePan = 0;
    c->plDopPch = 0;
    return 0;
}
