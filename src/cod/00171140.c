/* sn-2.95.3-136 matched TU. */
#include "godhand/cModel.h"
#include "godhand/globals.h"
#include "godhand/cOmBase.h"
#include "godhand/cOl30.h"

__attribute__((section(".text.func_00171140")))
int func_00171140(char *p)
{
    unsigned char frame[0x10];
    int i, j, jn, k, b, obj, lo;
    unsigned char ok;

    func_001B6FB8((cOmBase *)p);
    func_001717C0(p, *(int *)(p + 0xF0), p + 0x100);
    lo = 0;
    j = 0;
    do {
        jn = j + 1;
        i = D_004209E8[j];
        for (k = 0; k <= 5; k++) {
            ok = ((*(int *)frame = b = *(unsigned char *)(p + 0x2B4)), (i >= lo && i < b));
            if (ok) obj = *(int *)(*(int *)(p + 0x278) + i * 4); else obj = 0;
            *(int *)(obj + 0x154) |= CPARTS_NO_LOCAL | CPARTS_NO_PARENT;
            i++;
        }
        j = jn;
    } while (j < 5);
    return 1;
}

__attribute__((section(".text.func_00182958")))
int func_00182958(char *p)
{
    unsigned char frame[0x10];
    int i, j, jn, k, b, obj, lo;
    unsigned char ok;

    func_001B6FB8((cOmBase *)p);
    /* (const cVec *): 0xF0 holds the object's position pointer and 0x100 is a vector. */
    cOl30_SetInitialPosition(p, *(const cVec **)(p + 0xF0), (const cVec *)(p + 0x100));
    lo = 0;
    j = 0;
    do {
        jn = j + 1;
        i = D_00422A10[j];
        for (k = 0; k <= 0; k++) {
            ok = ((*(int *)frame = b = *(unsigned char *)(p + 0x2B4)), (i >= lo && i < b));
            if (ok) obj = *(int *)(*(int *)(p + 0x278) + i * 4); else obj = 0;
            *(int *)(obj + 0x154) |= CPARTS_NO_LOCAL | CPARTS_NO_PARENT;
            i++;
        }
        j = jn;
    } while (j < 7);
    return 1;
}
