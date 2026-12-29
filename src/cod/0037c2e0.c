#include "godhand/seqNode.h"

__attribute__((section(".text.vregPchSet")))
void vregPchSet(SeqNode *n, SeqCmd *c)
{
    n->rndPch = SdeVregRndPchGet(&c->tbl);
    n->dopPch = c->tbl.dopPch;
    n->plDopPch = c->plDopPch;
    SdeVregOutPchCalc(n);
}
