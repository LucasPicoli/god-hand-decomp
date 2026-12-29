/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/seqNode.h"


__attribute__((section(".text.func_0037C630")))
int func_0037C630(SeqCmd *c) {
    unsigned int k;
    SndBankExt *ext;

    ext = D_00773250[c->tbl.bank];
    k = (ext->ent->unk0B >> 2) & 3;
    if (k >= 2) return 0;
    if (D_0076A7A4 == 2) return (((c->tbl.flags >> 2) ^ 1) & 1);
    return (((c->tbl.flags >> 1) ^ 1) & 1);
}

__attribute__((section(".text.func_002DA940")))
float func_002DA940(float a, float b) {
    float d = a - b;
    if (d > 3.14159274f) return d - 6.28318548f;
    if (d < -3.14159274f) return d + 6.28318548f;
    return d;
}
