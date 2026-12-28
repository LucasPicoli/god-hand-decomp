/* sn-2.95.3-136 matched TU. */
#include "godhand/seqNode.h"

/* Take a channel for the sound e, from its poly + 1 channels starting at chNo: a free one
 * (0x37CF3C), else the oldest of the lowest priority there, which is stopped (0x37D034). 0 when e's
 * priority is below that one, or equal to it without SNDSE_FLAG_TAKE_SAME, or when poly is negative
 * and there is no channel to stop (0x37D028). */
__attribute__((section(".text.SdeVmngOpenForIss")))
SeqLink *SdeVmngOpenForIss(SndSeParam *e)
{
    SeqLink *ch;
    SeqLink *oldest;
    int i;
    unsigned int age;
    signed char prio;

    for (i = 0; i <= e->poly; i++) {
        ch = &D_0076C8C0[e->chNo + i];
        if (ch->flags == 0)
            return ch;
    }
    prio = 0x7F;
    for (i = 0; i <= e->poly; i++) {
        ch = &D_0076C8C0[e->chNo + i];
        if (ch->prio <= prio)           /* 2 words differ with < (0x37CF94, 0x37CF9C) */
            prio = ch->prio;
    }
    if (e->prioNo < prio)
        return 0;
    if (prio == e->prioNo && !(e->flags & SNDSE_FLAG_TAKE_SAME))
        return 0;
    oldest = 0;
    age = 0;
    for (i = 0; i <= e->poly; i++) {
        ch = &D_0076C8C0[e->chNo + i];
        if (ch->prio == prio && ch->age >= age) {
            oldest = ch;
            age = ch->age;
        }
    }
    if (oldest == 0)
        return 0;
    func_0037D8B8(oldest->node, -1);
    return oldest;
}
