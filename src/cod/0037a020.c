/* sn-2.95.3-136: func_0037A020, moves the current column's selection up/down on pad bits 0x20000000/0x10000000; returns 1 if it changed. */
#include "godhand/menuCtl.h"

extern short SdeTblTestBlkNoCheck(MenuActObj *o, short idx, int dir);

__attribute__((section(".text.func_0037A020")))
int func_0037A020(MenuActObj *o)
{
    short old = o->pick[o->kind];
    short v = old;

    if (o->press & 0x20000000)
        v = SdeTblTestBlkNoCheck(o, old - 1, -1);
    if (o->press & 0x10000000)
        v = SdeTblTestBlkNoCheck(o, old + 1, 1);
    if (v != old) {
        o->pick[o->kind] = v;
        o->pos[o->kind] = 0;
        return 1;
    }
    return 0;
}
