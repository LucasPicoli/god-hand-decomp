/* sn-2.95.3-136 matched TU. */
#include "godhand/Slot1.h"
#include "godhand/CustomIDPanel.h"
#include "godhand/classFADE.h"
#include "godhand/cCoreSave.h"
#include "godhand/cScenario.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cSnd.h"
#include "godhand/cTaskWork.h"
#include "godhand/cVecType.h"
#include "godhand/MarkPanel.h"
#include "godhand/scrollLayer.h"
#include "godhand/gameWork.h"

#define SLOT1_BGM        0x31           /* the machine's music request */
#define SLOT1_FADE_TIME  15

/* Bit 0 of endFlag (the game is over), tested as a 64-bit value: retail loads it with lwu
 * (0x1E00A0). With while ((self->endFlag & 1) == 0), 2 words differ (of 268). */
static __inline__ long Slot1_isOver(const Slot1 *self)
{
    long flags = self->endFlag;

    return flags & 1;
}

/* Slot machine 1 task: fades into the machine, sets up the board, the panel and the camera,
 * runs the game until it ends, then fades back out and gives the scene back. */
__attribute__((section(".text.func_001DFDE0")))
void func_001DFDE0(Slot1 *self)
{
    cVec eye;
    cVec at;
    int gold;

    cScenario_startSoftEvent(D_003C2F84, 0);
    D_00747A78 &= ~0x02000000;
    cSnd_BattleBgmAllPause(&D_005FEE00, 20.0f);
    classFADE_start(&D_00747470, 0, 10, 0, 0, 0xFF000000, SLOT1_FADE_TIME);
    while ((D_00747470.state >> FADE_STATE_DONE_BIT & 1) == 0) {
        cTaskWork_sleep(D_003C2F84->task.cur, 1);
    }
    cSnd_BgmEventStart(&D_005FEE00, SLOT1_BGM, 0, 0);
    D_007474A0.unk569 = 1;
    self->endFlag = 0;
    self->state = 0;
    self->step = 0;
    self->phase = 0;
    self->markSel = 0;
    self->payMode = SLOT1_PAYMODE_ON;
    /* Slot1 keeps MarkPanel's layer ids and flags, so the casts view it as one */
    MarkPanel_setMark((MarkPanel *)self, 0, 0, 0);
    MarkPanel_setMark((MarkPanel *)self, 1, 0, 0);
    MarkPanel_setMark((MarkPanel *)self, 2, 0, 0);
    /* each of these three views the machine as its own Slot2Marks, hence the casts */
    Slot2_setMarkLayersAt464((struct Slot2Marks *)self, 0, 0);
    Slot2_setMarkLayersAt46C((struct Slot2Marks *)self, 0, 0);  /* its unit's view of self */
    Slot2_setMarkLayers((struct Slot2Marks *)self, 0, 0);  /* its unit's view of self */
    func_001E3D78(self, 0, 0);
    func_001E71B8(&self->ui, 0);
    /* the amount goes through a local: with the call written as the argument,
     * 99 words differ (of 268) */
    gold = cCoreSave_getGold(&D_00569B70);
    CustomIDWork_SetNumber(&self->ui.mark[0], gold);
    func_001E73C0(&self->ui);
    func_001E7440((char *)&self->ui); /* it is defined on char * */
    Scroll_showLayerBySelector((char *)self, 1); /* it is defined on char * */
    cVec_set4(&eye, 1.5f, 133.4301f, 505.6223f, 1.0f);
    cVec_set4(&at, 1.5f, 133.4301f, 90.8088f, 1.0f);
    func_001E32E8((int)self, &eye.x, &at.x); /* it is defined on int */
    classFADE_start(&D_00747470, 0, 10, 0, 0xFF000000, 0, SLOT1_FADE_TIME);
    /* the kill belongs to the loop's exit (0x1E0060-0x1E0078); with a while loop and the kill
     * after it, 273 for 268 instructions */
    for (;;) {
        if (D_00747470.state >> FADE_STATE_DONE_BIT & 1) {
            classFADE_kill(&D_00747470);
            break;
        }
        func_001E73C0(&self->ui);
        func_001E7440((char *)&self->ui); /* it is defined on char * */
        cTaskWork_sleep(D_003C2F84->task.cur, 1);
    }
    while (Slot1_isOver(self) == 0) {
        func_001E0210((int)self); /* it is defined on int */
        cTaskWork_sleep(D_003C2F84->task.cur, 1);
    }
    cSnd_BgmEventFade(&D_005FEE00, SLOT1_BGM, 15.0f, 0.0f, -1.0f);
    classFADE_start(&D_00747470, 0, 10, 0, 0, 0xFF000000, SLOT1_FADE_TIME);
    while ((D_00747470.state >> FADE_STATE_DONE_BIT & 1) == 0) {
        func_001E73C0(&self->ui);
        func_001E7440((char *)&self->ui); /* it is defined on char * */
        cTaskWork_sleep(D_003C2F84->task.cur, 1);
    }
    D_007474A0.unk569 = 2;
    cSnd_BgmFlaggedNodeKick(&D_005FEE00, 20.0f);
    SlotUi_release(&self->ui);
    cCoreSave_initAddGold(&D_00569B70);
    Scroll_showLayerBySelector((char *)self, 0); /* it is defined on char * */
    func_001E3388(self);
    classFADE_start(&D_00747470, 0, 10, 0, 0xFF000000, 0, SLOT1_FADE_TIME);
    cTaskWork_sleep(D_003C2F84->task.cur, SLOT1_FADE_TIME);
    classFADE_kill(&D_00747470);
    cSceAtManager_SetEnable_2C2950(&D_005FEA60, self->atId);
    cScenario__endSoftEvent(D_003C2F84);
    cTaskWork_exit(D_003C2F84->task.cur);
}
