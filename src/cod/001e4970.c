/* sn-2.95.3-136 matched TU. */
#include "godhand/Slot2.h"
#include "godhand/SlotUi.h"
#include "godhand/CustomIDPanel.h"
#include "godhand/classFADE.h"
#include "godhand/cCoreSave.h"
#include "godhand/cScenario.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cSnd.h"
#include "godhand/cTaskWork.h"
#include "godhand/cVecType.h"
#include "godhand/gameWork.h"
#include "godhand/bitWord.h"

#define SLOT2_BGM        0x31           /* the machine's music request */
#define SLOT2_FADE_TIME  15

/* Slot machine 2 task: fades into the machine, sets up the panel and the camera,
 * runs the game until it ends, then fades back out and gives the scene back. */
__attribute__((section(".text.Slot2_Execute")))
void Slot2_Execute(Slot2 *self)
{
    cVec eye;
    cVec at;
    int gold;

    cScenario_startSoftEvent(D_003C2F84, 0);
    D_00747A78 &= ~GAMEFLAG_KEY_STOP;
    cSnd_BattleBgmAllPause(&D_005FEE00, 20.0f);
    classFADE_start(&D_00747470, 0, 10, 0, 0, 0xFF000000, SLOT2_FADE_TIME);
    while ((D_00747470.state >> FADE_STATE_DONE_BIT & 1) == 0) {
        cTaskWork_sleep(D_003C2F84->task.cur, 1);
    }
    cSnd_BgmEventStart(&D_005FEE00, SLOT2_BGM, 0, 0);
    D_007474A0.unk569 = 1;
    self->endFlag = 0;
    self->state = 0;
    self->step = 0;
    self->phase = 0;
    self->betLv = 0;
    Slot2_setLineMark(self, 0, 0);
    func_001E6C80(self, 0, 0);
    func_001E6D48(self, 0, 0);
    func_001E6E10(self, 0, 0);
    /* (SlotUi *): layer is the panel at 0x400; the field is still a char array */
    func_001E71B8((SlotUi *)self->layer, 1);
    /* gold: with the call written as the argument, 248 for 246 instructions */
    gold = cCoreSave_getGold(&D_00569B70);
    CustomIDWork_SetNumber(&((SlotUi *)self->layer)->mark[0], gold);
    Slot2_showMarkLayers(self, 1);
    cVec_set4(&eye, 1.5f, 113.59f, 505.7248f, 1.0f);
    cVec_set4(&at, 1.5f, 113.59f, 94.00560f, 1.0f);
    func_001E6870(self, &eye.x, &at.x);
    classFADE_start(&D_00747470, 0, 10, 0, 0xFF000000, 0, SLOT2_FADE_TIME);
    /* kill in the loop exit (0x1E4B98-0x1E4BB0); while and kill after: 251 for 246 */
    for (;;) {
        if (D_00747470.state >> FADE_STATE_DONE_BIT & 1) {
            classFADE_kill(&D_00747470);
            break;
        }
        func_001E73C0((SlotUi *)self->layer); /* (SlotUi *): as above */
        func_001E7440(self->layer);
        cTaskWork_sleep(D_003C2F84->task.cur, 1);
    }
    /* TestBit: retail loads endFlag with lwu (0x1E4BBC); with endFlag & 1, 2 words differ
     * (of 246) */
    while (!TestBit(&self->endFlag, SLOT2_END_OVER)) {
        Slot2_update(self);
        cTaskWork_sleep(D_003C2F84->task.cur, 1);
    }
    cSnd_BgmEventFade(&D_005FEE00, SLOT2_BGM, 15.0f, 0.0f, -1.0f);
    classFADE_start(&D_00747470, 0, 10, 0, 0, 0xFF000000, SLOT2_FADE_TIME);
    while ((D_00747470.state >> FADE_STATE_DONE_BIT & 1) == 0) {
        func_001E73C0((SlotUi *)self->layer); /* (SlotUi *): as above */
        func_001E7440(self->layer);
        cTaskWork_sleep(D_003C2F84->task.cur, 1);
    }
    D_007474A0.unk569 = 2;
    cSnd_BgmFlaggedNodeKick(&D_005FEE00, 20.0f);
    SlotUi_release((SlotUi *)self->layer); /* (SlotUi *): as above */
    cCoreSave_initAddGold(&D_00569B70);
    Slot2_showMarkLayers(self, 0);
    func_001E6910(self);
    classFADE_start(&D_00747470, 0, 10, 0, 0xFF000000, 0, SLOT2_FADE_TIME);
    cTaskWork_sleep(D_003C2F84->task.cur, SLOT2_FADE_TIME);
    classFADE_kill(&D_00747470);
    cSceAtManager_SetEnable_2C2950(&D_005FEA60, self->slotId);
    cScenario__endSoftEvent(D_003C2F84);
    cTaskWork_exit(D_003C2F84->task.cur);
}
