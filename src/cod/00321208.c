/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/seqNode.h"
#include "godhand/eh.h"

struct S374B00 { char b[0x20]; };

__attribute__((section(".text.SdeEfxOrderMake")))
void SdeEfxOrderMake(void) {
    int i;
    struct S374B00 *d = (struct S374B00 *)D_0076B040;
    struct S374B00 *s = (struct S374B00 *)D_0076A7D4;
    for (i = 1; i >= 0; i--) {
        *d = *s;
        d++;
        s++;
    }
}

typedef void (*vfp321208)(void);

__attribute__((section(".text.func_00321208")))
vfp321208 func_00321208(vfp321208 func) {
    vfp321208 old;
    old = D_003C4908;
    D_003C4908 = (eh_handler)func; /* (eh_handler): func is a vfp321208, which lacks noreturn */
    return old;
}
