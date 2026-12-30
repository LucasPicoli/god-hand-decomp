#include "godhand/menuCtl.h"

__attribute__((section(".text.func_00379F00")))
int func_00379F00(MenuActObj *c)
{
    short max;
    short id;
    short pos;
    short old;
    short *pp;
    short *base;
    int btn;
    int step;

    max = 0;
    id = c->pick[c->kind];
    switch (c->kind) {
    case 0:
        max = (short)D_0076DF10[id].id;
        break;
    case 1:
        max = (short)D_0076E510[id].strNum;
        break;
    case 2:
        max = (short)D_0076EA50[id].num;
        break;
    }
    btn = c->trg;
    base = c->pos;
    pp = &base[c->kind];
    pos = *pp;
    old = pos;
    step = (c->hold & 8) ? 10 : 1;
    if (btn & 0x80000001)
        pos -= step;
    if (btn & 0x40000002)
        pos += step;
    if (pos < 0)
        pos = max - 1;
    if (pos >= max)
        pos = 0;
    if (pos != old) {
        *pp = pos;
        return 1;
    }
    return 0;
}
