/* sn-2.95.3-136 matched TU. */
#include "godhand/DispMgr.h"
#include "godhand/cCoreSave.h"
#include "godhand/cHeatSys.h"
#include "godhand/cOmScripted.h"
#include "godhand/cScenario.h"
#include "godhand/gameWork.h"
#include "godhand/menuKey.h"
#include "godhand/player.h"
#include "godhand/vu0.h"

/* The scripted sequence's task. Bring the cockpit displays back, hide the object and start the
 * camera move "A00" without waiting for it. The first time, give the reward: 120 heat while the
 * gauge isn't full, else 1000 gold, or 2000 when cCoreSave_getClearNum isn't 0. Then wait for
 * MENU_KEY_OK or MENU_KEY_BACK, show the object again, make the sequence ready to run again and end
 * the soft event and the task. */
__attribute__((section(".text.func_001A6AF8")))
void func_001A6AF8(cOmScripted *self)
{
    cVec pos;
    int *flags;

    /* the soft event set both (0x2C3AA8, 0x2C3A50): while they are set, most cockpit displays
     * are not updated (func_00140E58, 0x140E90) and not drawn (func_001410A8, 0x141530) */
    GAME_FLAG_WORDS.flags5D8 &= ~0x40000;
    GAME_FLAG_WORDS.flags5E0 &= ~0x2000000;
    /* through an int pointer: with self->base.objFlags |= instead, 3 words differ (of 120) */
    flags = &self->base.objFlags;
    *flags |= CMODEL_F_HIDDEN;
    cScenario_execUpCut(D_003C2F84, SCENARIO_NO_MESS, D_004273F8, 0, 1, 1);
    cTaskWork_sleep(D_003C2F84->task.cur, 10);
    if (self->rewarded == 0) {
        self->rewarded = 1;
        cTaskWork_sleep(D_003C2F84->task.cur, 20);
        if (D_005CB000.cur < D_005CB000.max) {
            cHeatSys_AddHeatGage(&D_005CB000, 1, 120.0f);
            cTaskWork_sleep(D_003C2F84->task.cur, 60);
        } else {
            int gold = cCoreSave_getClearNum(&D_00569B70) ? 2000 : 1000;

            cCoreSave_addGold(&D_00569B70, gold, 0);
            /* with CVEC_COPY(pos, self->base.pos) instead, 2 words differ (of 120) */
            VU0_LQC2_SQC2_MEM(4, &pos, self->base.pos);
            cCockGetPoint_setData(&Cockpit->getPoint, &pos, gold, self->base.id);
        }
    }
    while ((D_007474A0.trg & (MENU_KEY_OK | MENU_KEY_BACK)) == 0) {
        cTaskWork_sleep(D_003C2F84->task.cur, 1);
    }
    /* and here: with self->base.objFlags &= instead, 10 words differ (of 120) */
    flags = &self->base.objFlags;
    *flags &= ~CMODEL_F_HIDDEN;
    self->seqState = OMSCRIPTED_SEQ_READY;
    cScenario__endSoftEvent(D_003C2F84);
    cTaskWork_exit(D_003C2F84->task.cur);
}
