/* sn-2.95.3-136: func_00378B58, switches the cursor between row and column 0 and 2, and back when
 * SdeTblTestBlkNoCheck refuses the entry. */
#include "godhand/menuCtl.h"

extern int SdeTblTestBlkNoCheck(MenuActObj *a, int idx, int dir);

__attribute__((section(".text.func_00378B58")))
int func_00378B58(MenuActObj *a)
{
    signed char row;
    signed char kind;

    if ((a->press & 0x0F000000) == 0)
        return 0;
    row = a->tblRow;
    kind = a->kind;
    if (row == 0) {
        a->kind = a->tblRow = 2;
    } else {
        a->tblRow = 0;
        a->kind = 0;
    }
    if (SdeTblTestBlkNoCheck(a, a->pick[a->kind], 1) < 0) {
        a->tblRow = row;
        a->kind = kind;
        return 0;
    }
    return 1;
}
