/* sn-2.95.3-136 matched TU. */

#include "godhand/cScenario.h"
#include "godhand/cActionButton.h"
#include "godhand/cIDBase.h"

extern void cScenario_upCutTask(void);
extern void cActionButtonEnt_reset(void *ent);
extern void TimedButton_tick(void *ent);

/* cScenario_execUpCutData: remember the close-up cut parameters, then run the cut as its own task
 * (marked as a soft-event task) or inline when asTask is not 1. */
__attribute__((section(".text.cScenario_execUpCutData")))
void cScenario_execUpCutData(cScenario *self, int no, int camData, int asTask,
                             unsigned char arg, int slot)
{
    self->upCutNo = no;
    self->upCutCam = camData;
    self->upCutArg = arg;
    self->upCutAsTask = asTask;
    if (asTask == 1) {
        slot = cScenario_taskExec_2C3890(self, (void *)cScenario_upCutTask, slot);
        if (slot >= 0) {
            cTaskWork *e = (cTaskWork *)(slot * TASKMGR_WORK_SIZE + (int)self->task.works);
            e->attr = e->attr | SCENARIO_TASK_SOFT_EVENT;
        }
        /* A no-op pair: slot stays live past the test, so the result is copied into its register as retail does. */
        slot++;
        slot--;
    } else {
        cScenario_upCutTask();
    }
}

/* Eight 0x50-byte icon slots from 0x90, each a cIDBase with a scale and a flag
 * after it. A struct-array spelling scored 17/39; only the offset arithmetic matches. */
#define ICON_SLOT_COUNT   8
#define ICON_SLOT_SIZE    0x50
#define ICON_SLOT_BASE    0x090   /* cIDBase of slot 0 */
#define ICON_SLOT_SCALE   0x0D0   /* float, slot 0 */
#define ICON_SLOT_SHOWN   0x0D4   /* short, slot 0 */



/* Initialise the eight icon slots: cIDBase_initialize(slot, 1, 0x12), scale 0.00724635, shown. */
__attribute__((section(".text.IconSlots_initialize")))
void IconSlots_initialize(char *self) {
    unsigned short i;
    int off;

    for (i = 0; i < ICON_SLOT_COUNT; i++) {
        off = i * ICON_SLOT_SIZE;
        /* (cIDBaseObj *): the cIDBaseObj at off + ICON_SLOT_BASE */
        cIDBase_initialize((cIDBaseObj *)(self + (off + ICON_SLOT_BASE)), 1, 0x12);
        *(float *)(off + (int)self + ICON_SLOT_SCALE) = 0.00724635f;
        /* A no-op pair on off: the row address is formed in v0 and copied to s0, as retail does. */
        off++;
        off--;
        *(short *)(off + (int)self + ICON_SLOT_SHOWN) = 1;
    }
}

#define ACTBTN_ENT_NUM     8
#define ACTBTN_ENT_MASK    0x201        /* bit 0: in use, bit 9: already closing */




/* Entry is in use and not closing. */
static __inline__ unsigned char ActBtnEnt_isLive(cActionButtonEnt *e)
{
    return (e->flags & ACTBTN_ENT_MASK) == ACTBTN_ENT_USED;
}

/* Walk the eight prompt entries: tick a live entry of the default kind, reset any other live one. */
__attribute__((section(".text.cActionButton_updateEntries")))
void cActionButton_updateEntries(cActionButton *self)
{
    unsigned int i;

    for (i = 0; i < ACTBTN_ENT_NUM; i++) {
        if (ActBtnEnt_isLive(&self->ent[i]) == 1) {
            if (self->ent[i].kind != ACTBTN_DEFAULT_KIND)
                cActionButtonEnt_reset(&self->ent[i]);
            else
                TimedButton_tick(&self->ent[i]);
        }
    }
}
