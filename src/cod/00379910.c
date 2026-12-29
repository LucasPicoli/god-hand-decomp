/* sn-2.95.3-136 matched TU. */
#include "godhand/menuCtl.h"
#include "godhand/fileBuf.h"
#include "godhand/globals.h"

/* Debug print of the current row's parameters: the value, its limits and its pad steps, or
 * its flag value, depending on the row's handler. */
__attribute__((section(".text.func_00379910")))
void func_00379910(MenuActObj *obj)
{
    MenuRowEnt *e = 0;
    short sv = 0;
    signed char cv = 0;
    /* The text's column and first row are variables: retail loads the 3 and then shifts it
     * (0x3799AC, 0x3799B4), which a constant argument never does, and keeps it in s2; the 0xF is
     * loaded ahead of the first call's string (0x3799B8). */
    int x = 3;
    int y = 0xF;

    switch (obj->kind) {
    case 0:
        e = &D_003F21E8[obj->idx];
        break;
    case 1:
        e = &D_003F2368[obj->idx];
        break;
    case 2:
        e = &D_003F24D0[obj->idx];
        break;
    }
    func_002E0DE8(x, y, 0xD, D_0045B768);
    switch (e->handler) {
    case 0:
        func_002E0DE8(x, y + 2, 8, D_0045B780);
        break;
    case 1:
        /* val is read at the width type gives, hence the casts here and in case 2.
         * type is tested again for the call: with each call inside its load's arm,
         * 159 for 171 instructions */
        if (e->type == 0)
            cv = *(signed char *)e->val;
        else
            sv = *(short *)e->val;  /* width by type */
        if (e->type == 0)
            func_002E0DE8(x, y + 2, 8, D_0045B790, cv, cv);
        else
            func_002E0DE8(x, y + 2, 8, D_0045B790, sv, sv);
        func_002E0DE8(x, y + 4, 8, D_0045B7A8, e->min, e->min);
        func_002E0DE8(x, y + 5, 8, D_0045B7C0, e->max, e->max);
        func_002E0DE8(x, y + 7, 0xD, D_0045B7D8);
        func_002E0DE8(x, y + 9, 8, D_0045B7F0, e->step, e->step);
        func_002E0DE8(x, y + 10, 8, D_0045B808, e->stepR1, e->stepR1);
        func_002E0DE8(x, y + 11, 8, D_0045B820);
        break;
    case 2:
        if (e->type == 3 || e->type == 5)
            func_002E0DE8(x, y + 2, 8, D_0045B838, *(unsigned char *)e->val);  /* width by type */
        else
            func_002E0DE8(x, y + 2, 8, D_0045B850, *(unsigned short *)e->val);  /* width by type */
        break;
    }
}
