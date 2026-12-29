/* sn-2.95.3-136 matched TU. */
#include "godhand/CustomIDWork.h"
#include "godhand/cIDBase.h"

/* sn-2.95.3-136 matched TU. */




__attribute__((section(".text.func_001F45D8")))
void *func_001F45D8(void *a0) {
    char *p = (char *)a0;
    CustomIDWork *q;
    int i;

    *(int *)p = 0;
    cIDBase((cIDBaseObj *)(p + 0x10));

    /* the CustomIDWork records start at 0x60; the owner has no record type yet */
    q = (CustomIDWork *)(p + 0x60);
    /* `!= -1`, not `>= 0`: retail materialises -1 and closes with `bne`. */
    for (i = 0x6E; i != -1; i--) {
        CustomIDWork__ctor(q);
        q++;
    }
    return p;
}
