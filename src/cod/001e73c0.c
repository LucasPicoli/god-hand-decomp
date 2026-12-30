/* sn-2.95.3-136 matched TU. */
#include "godhand/SlotUi.h"

__attribute__((section(".text.func_001E73C0")))
void func_001E73C0(SlotUi *self) {
    CustomIDWork *p;
    int i;

    p = self->bet;
    for (i = SLOTUI_BET_NUM - 1; i >= 0; i--) {
        CustomIDWork_Main(p);
        p++;
    }

    cIDBase_move(&self->id2);

    p = self->mark;
    for (i = SLOTUI_MARK_NUM - 1; i >= 0; i--) {
        CustomIDWork_Main(p);
        p++;
    }

    cIDBase_move(&self->id);
}
