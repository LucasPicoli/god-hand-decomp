/* sn-2.95.3-136 matched TU. */

#include "godhand/menuCtl.h"

/* Step the browser by one pad frame: pick, move the cursor, turn pages, step the slot and put the
 * page top under the cursor. */
__attribute__((section(".text.MenuBrowse_update")))
void MenuBrowse_update(MenuCtl *self, MenuPad *pad)
{
    int bit;
    FileBrowser *browser = self->browser;
    MenuCtl *me;
    unsigned int last;
    unsigned int n = browser->entries.finish - browser->entries.start;

    /* Retail keeps the count, the object and the page bit in second registers: the copies are separate variables here. */
    bit = MENUBROWSE_TRG_PAGE_UP;
    last = n;
    me = self;
    if (pad->press & MENUPAD_DECIDE) {
        func_0037E670(me);
        return;
    }
    if (pad->trg & MENUPAD_TRG_UP) {
        if (self->pick == 0) {
            me->pick = last - 1;
        } else {
            me->pick = self->pick - 1;
        }
    }
    if (pad->trg & MENUPAD_TRG_DOWN) {
        if (me->pick < last - 1) {
            self->pick = self->pick + 1;
        } else {
            me->pick = 0;
        }
    }
    if (n > MENUBROWSE_PAGE) {
        if (pad->trg & bit) {
            if (me->top >= MENUBROWSE_PAGE) {
                me->top = me->top - MENUBROWSE_PAGE;
            } else {
                self->top = (last - 1) / MENUBROWSE_PAGE * MENUBROWSE_PAGE;
            }
            self->pick = me->top;
        }
        if (pad->trg & (bit = MENUBROWSE_TRG_PAGE_DOWN)) {
            if (self->top < last / MENUBROWSE_PAGE * MENUBROWSE_PAGE) {
                self->top = self->top + MENUBROWSE_PAGE;
            } else {
                self->top = 0;
            }
            self->pick = self->top;
        }
    }
    if (pad->trg & MENUBROWSE_TRG_SLOT_UP) {
        if (me->slotNo == 0) {
            me->slotNo = MENUBROWSE_SLOT_MAX;
        } else {
            me->slotNo = me->slotNo - 1;
        }
    }
    if (pad->trg & MENUBROWSE_TRG_SLOT_DOWN) {
        if (self->slotNo < MENUBROWSE_SLOT_MAX) {
            self->slotNo = self->slotNo + 1;
        } else {
            me->slotNo = 0;
        }
    }
    me->top = self->pick / MENUBROWSE_PAGE * MENUBROWSE_PAGE;
}
