/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/stepObj.h"
#include "godhand/cMessDrawFontCode.h"

extern void func_002B45D0(void *self);
extern void func_002B45D8(void *self);
extern void ScriptRun_runDueCommands(void *self);

/* Runs the object's start step once, then its per-frame step; advances the timer
 * by the manager's 0xBDA times rate (times 10 while the fast mode is on and no wait is set). */
__attribute__((section(".text.StepObj_stepTimer")))
void StepObj_stepTimer(cMessageWin *self) {
    int add;

    switch (self->state) {
    case 0:
        func_002B45D0(self);
        self->state = self->state + 1;
    case 1:
        func_002B45D8(self);
    }
    add = (short)((float)D_003C23A4->unkBDA * self->rate);
    if ((D_007474A0.trg & 0x10000000) != 0) {
        self->flags |= 1;
    }
    if (self->wait == 0) {
        if ((self->flags & 1) != 0 || (D_007474A0.unk178 & D_003C3D48) != 0) {
            add = add * 10;
        }
    }
    self->timer = self->timer + add;
    ScriptRun_runDueCommands(self);
}
