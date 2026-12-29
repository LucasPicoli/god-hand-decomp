/* cygnus-2.96 matched TU. */
#include "godhand/seqNode.h"

__attribute__((section(".text.mwsfcre_SetupInnerPicUsrBuf")))
void mwsfcre_SetupInnerPicUsrBuf(void *a0, int a1, int a2, int a3) {
    int *v0 = (int *)((char *)a0 + 0x160);
    *(int *)((char *)a0 + 0x178) = (int)v0;
    v0[1] = a2;
    v0[2] = a3;
    v0[0] = a1;
}

__attribute__((section(".text.cmdParaPch")))
void cmdParaPch(SeqNode *n, SeqCmd *c, unsigned short m) {
    n->dopPch = c->tbl.dopPch;
    n->sub |= 0x4;
}
