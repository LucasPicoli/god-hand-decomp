/* sn-2.95.3-136 matched TU. */
/* call_loop_pad: retail pads the two-exit room-table loop with a nop (0x2BEC14); without it, 57
 * for 58 instructions. */
#include "godhand/cRoomSave.h"
#include "godhand/gameWork.h"
#include "godhand/criStm.h"

/* Takes the room's row of the table D_003C26C0, or the row that ends it, and points the room save
 * at that row's page, or clears the spare page and points at it when the page is ROOMSAVE_NO_PAGE.
 * self->page records the page number. Page 0 is cleared here unless bit 0x4000000 of D_00747A24
 * is set. */
__attribute__((section(".text.func_002BEBC8")))
void func_002BEBC8(cRoomSave *self, unsigned short room)
{
    cRoomSaveRow *row = D_003C26C0;

    while (row->room != ROOMSAVE_NO_PAGE && row->room != room) {
        row++;
    }
    if (row->page == ROOMSAVE_NO_PAGE) {
        func_003A52F0(&self->spare, 0, sizeof(cRoomSaveData));
        self->data = &self->spare;
    } else {
        self->data = &D_005E9CB8[row->page];
    }
    self->page = row->page;
    if (self->page == 0 && !(D_00747A24 & 0x4000000)) {
        func_003A52F0(self->data, 0, sizeof(cRoomSaveData));
    }
}
