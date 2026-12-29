#include "godhand/menuCtl.h"

extern int func_00374AE0(int id);

__attribute__((section(".text.func_0037B808")))
int func_0037B808(MenuValAct *a)
{
    int row = a->row;
    MenuValEnt *e = &D_003F26E8[row][a->col];
    short v, old, step;

    if (e->enabled == 0) return 0;
    old = v = *e->val;
    if (a->flags & 8)
        step = e->step2;
    else
        step = e->step;
    if (a->pad & 0x8000) v -= step;
    if (a->pad & 0x2000) v += step;
    if (v < e->min) v = e->max;
    if ((short)e->max < v) v = e->min;
    if (v != old) {
        *e->val = v;
        a->sel = 1;
        a->slot[row].handle = func_00374AE0(a->slot[row].id);
        return 1;
    }
    return 0;
}
