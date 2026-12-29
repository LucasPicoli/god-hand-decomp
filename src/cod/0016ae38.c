/* sn-2.95.3-136 */
#include "godhand/cSubScr.h"
#include "godhand/gameWork.h"
#include "godhand/cSnd.h"
#include "godhand/cSubScrShopMain.h"
#include "godhand/menuKey.h"

extern void func_0016BC78(void *a0);

/* Input step of the menu panel: moves the cursor through its 4 (or 2) entries,
 * opens the picked row, and runs the on/off toggle page. */
__attribute__((section(".text.func_0016AE38")))
void func_0016AE38(cSubScrShopMain *self)
{
    switch (self->obj.state) {
    case 0:
        break;
    case 1:
        if ((D_007474A0.trg & MENU_KEY_RIGHT) && !(D_007474A0.trg & MENU_KEY_OK)) {
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_MOVE, -1, -1, 0, 0);
            self->kind++;
        }
        if ((D_007474A0.trg & MENU_KEY_LEFT) && !(D_007474A0.trg & MENU_KEY_OK)) {
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_MOVE, -1, -1, 0, 0);
            self->kind--;
        }
        switch (D_003BD930->mode) {
        case 0:
            self->kind = self->kind < 0 ? 3 : self->kind < 4 ? self->kind : 0;
            break;
        case 1:
            self->kind = self->kind < 0 ? 1 : self->kind < 2 ? self->kind : 0;
            break;
        }
        if (D_007474A0.trg & MENU_KEY_OK) {
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_OK, -1, -1, 0, 0);
            if ((D_003BD930->mode == 0 && self->kind != 3)
                || (D_003BD930->mode == 1 && self->kind == 0)) {
                self->cursor = 0;
                self->obj.state = 2;
                self->scroll = 0;
            } else {
                self->obj.state = 7;
            }
        }
        if (D_007474A0.trg & MENU_KEY_BACK) {
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_BACK, -1, -1, 0, 0);
            self->obj.state = 7;
        }
        break;
    case 3:
        func_0016BC78(self);
        break;
    case 4:
        Obj0000_Set_Short_202(self);
        break;
    case 5:
        Obj0000_Set_Short_204(self);
        break;
    case 7:
        if (D_007474A0.rep & MENU_KEY_RIGHT) {
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_MOVE, -1, -1, 0, 0);
            self->answer ^= 1;
        }
        if (D_007474A0.rep & MENU_KEY_LEFT) {
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_MOVE, -1, -1, 0, 0);
            self->answer ^= 1;
        }
        if (D_007474A0.trg & MENU_KEY_OK) {
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_OK, -1, -1, 0, 0);
            self->obj.state = 0;
            self->obj.result = 10;
        }
        break;
    }
    if (D_007474A0.trg & MENU_KEY_CLOSE) {
        cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_BACK, -1, -1, 0, 0);
        self->obj.state = 7;
    }
}
