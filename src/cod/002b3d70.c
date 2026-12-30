/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/cEvent.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/menuKey.h"
#include "godhand/stepObj.h"

#define STEPOBJ_WAITING_BIT     7       /* flags; the name is our guess */

/* A wait step. Phase 0 waits for hold to clear, sets flag 0x80, clears count and runs on into
 * phase 1. Phase 1 adds 1 to count and D_003C2550, and does nothing more while bit 4 of flags5E4
 * is set. With wait == 1 the step ends once D_003C2550 reaches 90; otherwise it ends while a
 * D_003C3D48 button is held or on a press of MENU_KEY_OK. At the end it resets D_003C2550, clears
 * flags 0x80 and 1, moves on to the next command (func_002B4768), sets mode 2 and state, sub and
 * the byte at 0x0F to 0, and clears the cut entry if an event is running. */
__attribute__((section(".text.func_002B3D70")))
void func_002B3D70(ScriptStepObj *self)
{
    switch (self->state) {
    case 0:
        if (self->hold != 0)
            return;
        SetBit(&self->flags, STEPOBJ_WAITING_BIT);
        self->count = 0;
        self->state++;
        /* fall through */
    case 1:
        self->count++;
        D_003C2550++;
        if (TestBitOf(GAMEWORK_AT(flags5E4), 4))
            return;
        if (self->wait == 1) {
            if (D_003C2550 < 90)
                return;
        } else {
            if ((D_007474A0.unk178 & D_003C3D48) == 0 &&
                (D_007474A0.trg & MENU_KEY_OK) == 0)
                return;
        }
        D_003C2550 = 0;
        ClrBit(&self->flags, STEPOBJ_WAITING_BIT);
        ClrBit(&self->flags, 0);
        func_002B4768(self, &self->cmdTime, &self->cmd);
        self->mode = 2;
        self->state = 0;
        self->sub = 0;
        self->unk0F = 0;
        if (GAMEWORK_AT(flags5E4) & SYSFLAG_EVENT_RUNNING)
            cEvent_clearCutEntry(&D_00586AF0);
    }
}
