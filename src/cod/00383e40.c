/* sn-2.95.3-136: func_00383E40, pick the next menu step from the page's flags and the player that
 * is up. */
#include "godhand/menuCtl.h"

extern void func_00383EB0(MenuCtl *self, MenuPad *pad);
extern void MenuCtl2_toggleSndMute(MenuCtl *self, MenuPad *pad);

__attribute__((section(".text.func_00383E40")))
void func_00383E40(MenuCtl *self, MenuPad *pad)
{
    MenuPage *page = &self->page;

    if (page->flags & 1) {
        if (self->page.aix.ply != 0) {
            MenuCtl2_toggleSndMute(self, pad);
            return;
        }
    } else if (self->page.info.handle != 0) {
        func_00383EB0(self, pad);
        return;
    }
    if (page->flags & 2)
        MenuCtl2_toggleSndMute(self, pad);
    else
        func_00383EB0(self, pad);
}
