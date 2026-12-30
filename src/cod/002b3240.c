/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/stepObj.h"
#include "godhand/cMessDrawFontCode.h"

extern void func_002B45D0(void *self);
extern void func_002B45D8(void *self);
extern void ScriptRun_runDueCommands(void *self);
/* The manager that holds the frame length in 1/10 frames at 0xBDA. */
typedef struct FrameClock {
    char unk000[0xBDA];
    short frameLen;                     /* 0xBDA */
} FrameClock;

/* Runs the object's start step once, then its per-frame step; advances the timer by the frame length (times 10 while the fast mode is on and no wait is set). */
__attribute__((section(".text.StepObj_stepTimer")))
void StepObj_stepTimer(ScriptStepObj *self) {
    int add;

    switch (self->state) {
    case 0:
        func_002B45D0(self);
        self->state = self->state + 1;
    case 1:
        func_002B45D8(self);
    }
    /* (FrameClock *): the frame length is at 0xBDA in the message manager */
    add = (short)((float)((FrameClock *)D_003C23A4)->frameLen * self->rate);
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
