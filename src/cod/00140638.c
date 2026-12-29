/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/TrackSet.h"
#include "godhand/cCoreSave.h"
#include "godhand/gameWork.h"

/* Slot i's display, 0 when the slot is empty. An accessor is our guess. */
static __inline__ TrackSlot *TrackSet_getSlot(const TrackSet *self, int i)
{
    return self->slotPtr[i];
}

/* Slot 0x41E574 of cCockMiddleBoss's method table; func_001410A8 also calls it directly (0x14154C).
 * Draw the first `count` slots, stopping at an empty one, then the display itself. Draw nothing
 * before the data is loaded and set up, while either game flag stops the displays or while the save
 * state's bit 0 is set. */
__attribute__((section(".text.func_00140638")))
void func_00140638(TrackSet *self)
{
    unsigned short i;

    if (self->data == 0) return;
    if (TestBitOf(GAMEWORK_AT(flags), GAMEWORK_HIDE_UI_BIT)) return;
    /* a mask, not < 0: retail loads it here and tests self->flags with it too (0x140674,
     * 0x140684) */
    if (GAMEWORK_AT(unk58C) & GAMEWORK_58C_BIT31) return;
    if ((self->flags & TRACKSET_READY) == 0) return;
    if (cCoreSave_getStateBit0(&D_00569B70) != 0) return;
    for (i = 0; i < self->count && TrackSet_getSlot(self, i) != 0; i++)
        cIDBase_trans(&TrackSet_getSlot(self, i)->base);
    cIDBase_trans(&self->base);
}
