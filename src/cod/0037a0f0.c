/* sn-2.95.3-136: SdeTblTestBlkNoCheck, steps idx by dir (wrapping) through the current column's list until it
 * hits an enabled entry; returns that index, or -1 if none is enabled. */
#include "godhand/menuCtl.h"

__attribute__((section(".text.SdeTblTestBlkNoCheck")))
short SdeTblTestBlkNoCheck(MenuActObj *o, short idx, short dir)
{
    short n = o->count[o->kind];
    short i;

    for (i = 0; i < n; i++) {
        if (idx <= -1)
            idx = n - 1;
        if (idx >= n)
            idx = 0;
        switch (o->kind) {
        case 0:
            if (D_0076DF10[idx].id != 0)
                return idx;
            break;
        case 1:
            if (D_0076E510[idx].strNum != 0)
                return idx;
            break;
        case 2:
            if ((&D_0076EA50[idx])->num != 0)
                return idx;
            break;
        }
        idx += dir;
    }
    return -1;
}
