/* sn-2.95.3-136 matched TU. */
#include "godhand/ScenarioStep.h"
#include "godhand/gameWork.h"
#include "godhand/bitWord.h"

/* Set the room-jump mode and the step kind. Our guess at a helper, for retail's load order (li 4
 * at 0x2BF444 before li 1). */
static __inline__ void ScenarioStep_setJump(ScenarioStep *self, int kind)
{
    self->mode = SCENARIOSTEP_MODE_JUMP;
    self->kind = kind;
}

/* Ends a scenario cursor's run step, unless bit 31 of flags5E8 is set (0x2BF42C). With bit 6 of
 * D_007474A0.flags set the record becomes step kind 4 with mode SCENARIOSTEP_MODE_JUMP, which goes
 * on to kind 5 (0x2BF550) and its room jump; otherwise it becomes kind 5 with mode unchanged.
 * step, unk02 and unk03 are cleared either way. */
__attribute__((section(".text.func_002BF420")))
void func_002BF420(ScenarioStep *self)
{
    if (GAME_SYS_WORDS.flags5E8 >= 0) {
        if (TestBitOf(D_007474A0.flags, 6)) {
            ScenarioStep_setJump(self, 4);
            self->unk03 = 0;
        } else {
            self->unk03 = 0;
            self->kind = 5;
        }
        self->unk02 = 0;
        self->step = 0;
    }
}
