/* sn-2.95.3-136 matched TU. */
/* 0x0037BC90, 520 bytes, sound debug menu: draws the TABLE PARAMETER part of the effect page. */

#include "godhand/menuCtl.h"
#include "godhand/fileBuf.h"
#include "godhand/globals.h"

/* Prints the heading, the picked entry (its value, minimum and maximum when enabled is 1,
 * NO-OPERATION when it is 0 or 2, nothing for any other value), the status and the two key lines.
 * The status is STOP when the slot's id is 0 and EXECUTE when it isn't; while sel is set it is NOW
 * CHANGING when bit 0x10 of unk00 is set, and blank when it is clear. */
__attribute__((section(".text.func_0037BC90")))
void func_0037BC90(MenuActObj *a)
{
    MenuValEnt *e = &D_003F26E8[a->row][a->col];
    /* retail keeps the address across the calls (0x37BCE4); indexed at the test, 128 for 130
     * instructions */
    MenuValSlot *slot = &a->slot[a->row];
    /* the text column, held as retail holds it (0x37BD14 lui $s2, 3 << 16); with 3 written at each
     * call the function is 123 for 130 instructions */
    int x = 3;

    func_002E0DE8(x, 0xF, 0xD, D_0045BF58);
    switch (e->enabled) {
    case 0:
    case 2:
        func_002E0DE8(x, 0x11, 8, D_0045BF70);
        break;
    case 1:
        func_002E0DE8(x, 0x11, 8, D_0045BF80, *e->val, *e->val);
        func_002E0DE8(x, 0x13, 8, D_0045BF98, e->min, e->min);
        func_002E0DE8(x, 0x14, 8, D_0045BFB0, e->max, e->max);
        break;
    }
    func_002E0DE8(x, 0x16, 8, D_0045BFC8);
    if (a->sel == 0) {
        if (slot->id == 0)
            func_002E0DE8(0xC, 0x16, 0xF, D_0045BFD8);
        else
            func_002E0DE8(0xC, 0x16, 0xC, D_0045BFE0);
    } else if (a->unk00 & 0x10) {
        func_002E0DE8(0xC, 0x16, 0xD, D_0045BFE8);
    }
    func_002E0DE8(x, 0x18, 8, D_0045BFF8);
    func_002E0DE8(x, 0x19, 8, D_0045C010);
}
