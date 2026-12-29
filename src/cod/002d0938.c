/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"

/* flags5E4 is read with GAMEWORK_AT: retail loads it from its own address (0x2D0988), not through
 * D_007474A0's. */

/* Per-frame BGM update. Steps the nodes; with 0x10000000 in flagsAC, ends the BGM event once no
 * node is in state 5. While a cutscene or a type-4 soft event runs, fades out the nodes that have
 * started60 set, are not finished, and have func_00373A78 0, and sets f128 to -2 and f138 to 3.
 * Calls func_002D0EA0 when flagsAC has 0x200000 set, 0x100000 clear and neither of those system
 * flags is set. */
__attribute__((section(".text.cSnd_BgmControl")))
void cSnd_BgmControl(cSnd *self)
{
    cSndBgmNode *node;
    int running;

    for (node = self->bgmHead; node != 0; node = node->next)
        cSndBgmNode_StepState(node);

    if (self->flagsAC & 0x10000000) {
        cSndBgmNode *n;
        int found = 0;
        for (n = self->bgmHead; n != 0; n = n->next) {
            if (n->state == 5) {
                found = 1;
                break;
            }
        }
        if (!found)
            cSnd_BgmEventStop(self, 0);
    }

    /* Retail makes two tests (0x2D09D4, 0x2D09E4); both masks in one || become one test. The local
     * is our guess. */
    running = GAMEWORK_AT(flags5E4) & SYSFLAG_EVENT_RUNNING;
    if (running || (GAMEWORK_AT(flags5E4) & SYSFLAG_SOFT_EVENT4)) {
        for (node = self->bgmHead; node != 0; node = node->next) {
            if (node->state2 != CSND_BGM_NODE_FINISHED && node->started60
                && func_00373A78(node) == 0)
                cSndBgmNode_FadeOut(node, 30.0f);
        }
        self->f128 = -2;
        self->f138 = 3;
    }

    /* Retail makes these four tests one by one (0x2D0A5C, 0x2D0A68, 0x2D0A7C, 0x2D0A8C). */
    if (!(self->flagsAC & 0x200000))
        return;
    if (self->flagsAC & 0x100000)
        return;
    if (GAMEWORK_AT(flags5E4) & SYSFLAG_EVENT_RUNNING)
        return;
    if (GAMEWORK_AT(flags5E4) & SYSFLAG_SOFT_EVENT4)
        return;
    func_002D0EA0(self);
}
