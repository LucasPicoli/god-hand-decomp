#include "godhand/seqNode.h"

extern void func_0037D680(SeqNode *self);

__attribute__((section(".text.func_0037C2A8")))
void func_0037C2A8(SeqNode *n, SeqCmd *c)
{
    n->stePan = c->tbl.stePan;
    n->angle = c->tbl.srdDir;
    n->plStePan = c->plStePan;
    func_0037D680(n);
}
