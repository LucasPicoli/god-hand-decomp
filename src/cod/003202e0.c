/* ee-2.9-991111 matched TU. */

#include "godhand/newlibMalloc.h"

extern void __terminate(void);
extern void func_003A52F0(void *p, int v, int n);

__attribute__((section(".text.new_eh_context")))
void *new_eh_context(void) {
    char *s0 = (char *)func_003A7C70(0x18);
    if (!s0)
        __terminate();
    func_003A52F0(s0, 0, 0x18);
    *(char **)(s0 + 4) = s0 + 0x10;
    return s0;
}
