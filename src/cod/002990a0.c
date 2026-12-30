/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/cObjBase.h"
#include "godhand/ptrVec.h"

static inline void Clr(PtrVecRef *tbl, signed char *str) {
    signed char *s;
    long acc = 0;
    int i = 0;
    void *om;
    if (str[0] != 0) {
        s = str;
        do {
            acc |= (long)*s << (i * 8);
            i++;
            s++;
            if (i >= 8) break;
        } while (*s != 0);
    }
    /* (char *): cObjBaseArray_SearchOM takes the list as bytes */
    om = cObjBaseArray_SearchOM((char *)tbl, acc);
    if (om != 0) {
        *(unsigned int *)((char *)om + 0x250) &= 0xFFFFFFFDU;
    }
}

__attribute__((section(".text.func_002990A0")))
void func_002990A0(void) {
    Clr(&D_00754C58, D_0044AC28);
    Clr(&D_00754C58, D_0044AC30);
}
