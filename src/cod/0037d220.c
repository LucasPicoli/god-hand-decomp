/* sn-2.95.3-136 matched TU. */
#include "godhand/seqNode.h"

__attribute__((section(".text.func_0037D220")))
SeqCmd *func_0037D220(unsigned char mask, short bank) {
    SeqCmd *c = D_0076B9C0;
    SeqCmd *end = D_0076B9C0 + SEQCMD_NUM;
    do {
        if (c->used != 0) {
            if ((c->flags & SEQCMD_F_STOP) == 0) {
                if ((c->mask & mask) != 0) {
                    if (c->tbl.bank == bank) return c;
                }
            }
        }
        c++;
        /* (int): a signed address compare, as retail makes */
    } while ((int)c < (int)end);
    return 0;
}
