/* sn-2.95.3-136 matched TU. */
#include "godhand/CustomIDWork.h"
#include "godhand/cIDBase.h"

__attribute__((section(".text.func_001E7118")))
void *func_001E7118(void *a0) {
    char *p = (char *)a0;
    CustomIDWork *q;
    int i;

    cIDBase((cIDBaseObj *)p);
    /* the CustomIDWork records start at 0x50; the owner has no record type yet */
    q = (CustomIDWork *)(p + 0x50);
    /* closes with bne against a -1 register -> i != -1 */
    for (i = 9; i != -1; i--) {
        CustomIDWork__ctor(q);
        q++;
    }

    cIDBase((cIDBaseObj *)(p + 0x530));
    /* the CustomIDWork records start at 0x580; the owner has no record type yet */
    q = (CustomIDWork *)(p + 0x580);
    for (i = 1; i != -1; i--) {
        CustomIDWork__ctor(q);
        q++;
    }

    return p;
}
