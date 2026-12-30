/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDObj.h"
#include "godhand/cModel.h"
#include "godhand/cSubScr.h"
#include "godhand/gameWork.h"

extern void func_00160D50(void *);

__attribute__((section(".text.func_00160B90")))
void func_00160B90(cSubScr *self)
{
    int *base;
    cIDObj *screen;
    short t;

    base = (int *)&D_00747A2C; /* (int *): base is an int * here, for its raw offsets */
    if (base[0] < 0) {
        return;
    }
    if (base[0x14] & 0x100000) {
        return;
    }
    func_00160D50(self);
    screen = Obj0000_Call_func_0015FD18_Field_48_161288(self);
    if (screen == 0) {
        return;
    }
    if (screen->unk59 != 0) {
        return;
    }
    t = self->open - 4;
    switch (t) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 6:
    case 10:
    case 13:
        CVCALL_FN(screen, 6, void (*)(void *))(CVCALL_THIS(screen, 6));
        break;
    }
}
