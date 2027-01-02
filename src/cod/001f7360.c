/* sn-2.95.3-136 matched TU. */
#include "godhand/cActionButton.h"
#include "godhand/cScenario.h"
#include "godhand/cSceAtManager.h"
#include "godhand/gameWork.h"
#include "godhand/padWork.h"

/* Retail holds the bit in a register set outside the loop (0x1F73EC). With |= in place 145
 * instructions for 147. The helper is our guess. */
static __inline__ void cSceAtUnit_setFrameFlag(cSceAtUnit *unit, unsigned int flag)
{
    unit->frameFlags |= flag;
}

/* One frame of the action prompts. While flags5E0 bit 0x100000 is set the prompt is taken off and
 * the entries updated; else, while flags5D8 bit 0x400000 is set, nothing. Otherwise the prompt is
 * taken off, the first entry the player can use handled by its kind, and the entries updated. Kinds
 * 0 to 2 show their prompt and, when its button is pressed and the entry has a handler: 0 calls it;
 * 1 clears the pad and starts it as a script task; 2 clears the pad, marks the trigger unit as
 * handled, calls it and turns a one-time unit off. 3 steps the entry's command list. */
__attribute__((section(".text.func_001F7360")))
void func_001F7360(cActionButton *self)
{
    cActionButtonEnt *ent;
    cActionButtonEnt *next;
    cSceAtUnit *unit;

    if (GAMEWORK_AT(flags5E0) & 0x100000) {
        Obj0000_Clear_Byte_D_003BD6E8_1380_94_Bit0_1F75B0(self);
        cActionButton_updateEntries(self);
        return;
    }
    if (GAMEWORK_AT(flags5D8) & 0x400000) {
        return;
    }
    Obj0000_Clear_Byte_D_003BD6E8_1380_94_Bit0_1F75B0(self);
    ent = (cActionButtonEnt *)self->head; /* cast: the list's head has an entry's layout */
    if (ent != 0) {
        do {
            if (ent->unk0C == 1 && ent->life != 0x31 && func_001F7050(ent)) {
                switch (ent->kind) {
                case 0:
                    func_001F7680(self, ent);
                    if (func_001F6FA8(ent) == 1 && ent->unk10 != 0) {
                        ent->unk10(ent->unk14);
                    }
                    break;
                case 1:
                    func_001F7680(self, ent);
                    if (func_001F6FA8(ent) == 1 && ent->unk10 != 0) {
                        func_0031B410(D_005E8140, &D_007474A0.unk178);
                        D_007474A0.padBtn = 0;
                        /* (void *): unk14 holds the handler's argument as an int */
                        cScenario_taskExec_2C38D8(SCENARIO_REF.scenario, ent->unk10,
                                                  (void *)ent->unk14, -1);
                    }
                    break;
                case 2:
                    func_001F7680(self, ent);
                    if (func_001F6FA8(ent) == 1 && ent->unk10 != 0) {
                        func_0031B410(D_005E8140, &D_007474A0.unk178);
                        D_007474A0.padBtn = 0;
                        unit = (cSceAtUnit *)ent->unk14; /* cast: as above, here a unit */
                        cSceAtUnit_setFrameFlag(unit, SCEAT_FRAME_HANDLED);
                        ent->unk10(ent->unk14);
                        if (unit->hitKind & SCEAT_HIT_ONCE) {
                            cSceAtManager_SetDisableById(&D_005FEA60, unit->id);
                        }
                    }
                    break;
                case 3:
                    AnimNode_stepPlayback(ent);
                    break;
                }
                break;
            }
            /* next: retail tests the pointer as loaded and then moves it (0x1F7570, 0x1F7574) */
            next = ent->next;
            ent = next;
        } while (next != 0);
    }
    cActionButton_updateEntries(self);
}
