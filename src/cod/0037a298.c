/* sn-2.95.3-136 matched TU. */

#include "godhand/sndBank.h"

typedef struct D48 { char b[0x30]; } D48;


typedef struct Obj {
    char pad0[7];
    signed char sel;        /* 0x07 */
    char pad8[0xE];
    short idxA[3];          /* 0x16 */
    short idxB[3];          /* 0x1C */
    unsigned char f22[4];   /* 0x22 */
    char pad26[0x76];
    D48 d9C;                /* 0x9C  */
    SndStrRow dCC;          /* 0xCC  */
    D48 d12C;               /* 0x12C */
} Obj;

/* Write the menu's working row back to its bank table (sel picks the table, idxA the bank, idxB the
 * row), then store the flag byte f22[3] as that table's own. */
__attribute__((section(".text.func_0037A298")))
void func_0037A298(Obj *p)
{
    int n = p->sel;
    int i1 = p->idxA[n];
    int i2 = p->idxB[n];

    switch (n) {
    case 0:
        {
            SndBank *s = &D_0076DF10[i1];
            char *d = s->data + i2 * 0x30;
            *(D48 *)d = p->d9C;
        }
        break;
    case 1:
        {
            SndStrBank *s = &D_0076E510[i1];
            SndStrRow *d = s->str + i2; /* 1 word differs (of 139) as s->str[i2] = */
            *d = p->dCC;
        }
        break;
    case 2:
        {
            SndBank *s = &D_0076EA50[i1];
            char *d = s->tbl2 + i2 * 0x30;
            *(D48 *)d = p->d12C;
        }
        break;
    }
    p->f22[p->sel] = p->f22[3];
}
