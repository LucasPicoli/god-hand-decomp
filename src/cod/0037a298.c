/* sn-2.95.3-136 matched TU. */

#include "godhand/menuCtl.h"

typedef struct D48 { char b[0x30]; } D48;


/* Write the menu's working row back to its bank table (kind picks the table, pick the bank, pos the
 * row), then keep the row index idx as that table's own. */
__attribute__((section(".text.func_0037A298")))
void func_0037A298(MenuActObj *p)
{
    int n = p->kind;
    int i1 = p->pick[n];
    int i2 = p->pos[n];

    switch (n) {
    case 0:
        {
            SndBank *s = &D_0076DF10[i1];
            char *d = s->data + i2 * 0x30;
            *(D48 *)d = *(D48 *)&p->se;    /* casts: retail copies the row as bytes */
        }
        break;
    case 1:
        {
            SndStrBank *s = &D_0076E510[i1];
            SndStrRow *d = s->str + i2; /* 1 word differs (of 139) as s->str[i2] = */
            *d = p->str;
        }
        break;
    case 2:
        {
            SndBank *s = &D_0076EA50[i1];
            char *d = s->tbl2 + i2 * 0x30;
            *(D48 *)d = *(D48 *)&p->ssq;   /* casts: as above */
        }
        break;
    }
    p->rowIdx[p->kind] = p->idx;
}
