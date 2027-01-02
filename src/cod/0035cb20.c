/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/newlibString.h"
#include "godhand/criFs.h"
#include "godhand/newlibStdlib.h"

struct S35CB20 { char b[0x112]; };

__attribute__((section(".text.sftst_DebInit")))
void sftst_DebInit(void) {
    struct S35CB20 buf = *(struct S35CB20 *)D_00459990;
    if (D_003EE320 != 0) {
        func_003A52F0(D_003EE320, 0, D_003EE31C);
        D_003EE328 = D_003EE320;
        func_003A57C4(D_003EE320, buf.b);
        D_003EE328 = D_003EE328 + strlen(buf.b);
        D_003EE32C = D_003EE328;
    }
}
