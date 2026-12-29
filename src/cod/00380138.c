/* sn-2.95.3-136 matched TU. */
/* 0x380138, file browser: the page shown when a folder can't be read. */
#include "godhand/menuCtl.h"
#include "godhand/StdStringInl.h"

extern void func_002E0DE8(int, int, int, const char *, ...);

__attribute__((section(".text.func_00380138")))
void func_00380138(MenuCtl *self, MenuPad *pad)
{
    if (pad->press & MENUPAD_CANCEL) {
        StdString_assign(&self->browser->path, &self->browser->prevPath);
        if (func_0037E8D8(self))
            self->state = 12;
        else
            self->state = 1;
    } else {
        func_002E0DE8(3, 0x14, 10, D_003F28C0[self->browser->status - 1]);
        func_002E0DE8(3, 0x15, 10, D_0045C328);
    }
}
