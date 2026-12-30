/* sn-2.95.3-136: func_0037A1F0, applies the per-mode position to the active sub-object and latches the
 * mode's flag byte. */
#include "godhand/menuCtl.h"

extern int SdeIssTblGet(int x, int y, void *obj);
extern int SdeSsqTblGet(int x, int y, void *obj);

__attribute__((section(".text.func_0037A1F0")))
void func_0037A1F0(MenuActObj *m)
{
    int mode = m->kind;
    int x = m->pick[mode];
    int y = m->pos[mode];

    switch (mode) {
    case 0:
        SdeIssTblGet(x, y, &m->se);
        break;
    case 1:
        SdeStrTblGet(x, y, &m->str);
        break;
    case 2:
        SdeSsqTblGet(x, y, &m->ssq);
        break;
    }
    m->idx = m->rowIdx[m->kind];
}
