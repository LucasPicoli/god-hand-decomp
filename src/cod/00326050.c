/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"

/* printf-style logger: unless logging is off, format the variadic args into a stack buffer and print it. */
extern void vsprintf(void *a0, void *a1, void *a2);
extern void func_003B1F28();

__attribute__((section(".text.ADXPS2_PrintfWarn")))
void ADXPS2_PrintfWarn(void *a0, ...)
{
    char buf[0x80];
    if (D_003CF9E0 == 0) {
        vsprintf(buf, a0, (char *)__builtin_next_arg(a0) - 0x38);
        func_003B1F28(buf);
    }
}
