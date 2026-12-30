#include "godhand/cRoomSave.h"
#include "godhand/gameWork.h"
#include "godhand/cEmSetParam.h"
#include "godhand/cScenario.h"

extern unsigned int D_00747A84;
extern void cTaskPool_killAll(void *);
extern void func_002BEBC8(void *, int);

__attribute__((section(".text.func_002C32F0")))
void func_002C32F0(cScenario *o)
{
    unsigned int i;

    cTaskPool_killAll(&o->task);
    D_00747A84 &= ~0x40000000;
    for (i = 0; i < 16; i++) {
        if ((int)i >= 0) {
            /* (cTaskWork *): works is bytes. (signed char *): retail ANDs with -2, not 0xFE */
            *(signed char *)&((cTaskWork *)o->task.works)[i].attr &= ~SCENARIO_TASK_SOFT_EVENT;
        }
    }
    o->script = D_003C26C0;
    while (o->script->room != ROOMSAVE_NO_PAGE && o->script->room != D_007474A0.room) {
        o->script++;
    }
    func_002BEBC8(&D_005E8658, D_007474A0.room);
}
