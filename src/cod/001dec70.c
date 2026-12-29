/* sn-2.95.3-136 matched TU. */
#include "godhand/CustomIDWork.h"
#include "godhand/cIDBase.h"

/* sn-2.95.3-136 matched TU. */




__attribute__((section(".text.func_001DEC70")))
void *func_001DEC70(void *a0) {
    char *p = (char *)a0;
    CustomIDWork *q;
    int i;

    *(int *)p = 0;
    cIDBase((cIDBaseObj *)(p + 0x10));

    /* the CustomIDWork records start at 0x60; the owner has no record type yet */
    q = (CustomIDWork *)(p + 0x60);
    /* `i != -1`, not `i >= 0`: retail materialises -1 in a register and closes
       this call-loop with `bne`. The idiom picks the branch instruction. */
    for (i = 0x10; i != -1; i--) {
        CustomIDWork__ctor(q);
        q++;
    }
    return p;
}
