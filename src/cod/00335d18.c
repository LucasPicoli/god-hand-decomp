/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"

__attribute__((section(".text.func_00335D18")))
void func_00335D18(void (*a)(int, const char *), int b) {
    if (a == 0) {
        D_003DA4D0 = 0;
        D_003DA4D4 = 0;
    } else {
        D_003DA4D0 = a;
        D_003DA4D4 = b;
    }
}
