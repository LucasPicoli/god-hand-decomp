#include "godhand/seqNode.h"

__attribute__((section(".text.func_0037C228")))
void func_0037C228(SeqNode *n, SeqCmd *c)
{
    n->fade.cur = 0x7F00;
    n->fade.target = 0;
    n->fade.step = 0;
    n->fade.count = 0;
    n->steVol = c->tbl.steVol;
    n->srdVol = c->tbl.srdVol;
    if (c->mask & SEQCMD_M_SEQUENCE)
        func_0037C6A0(n);
    n->plSteVol = c->plSteVol;
    n->plSrdVol = c->plSrdVol;
    SndMix_calcVoiceLevel(n);
}
