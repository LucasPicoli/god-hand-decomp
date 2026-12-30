/* cygnus-2.96 matched TU. */
#include "godhand/pl2enc.h"

/* Read the version text and count one more user of the Pro Logic II encoder library. */
__attribute__((section(".text.func_003404B0")))
void func_003404B0(int unused)
{
    /* The version text is read and thrown away: retail calls memcmp(x, x, 0x168), the size in
     * bits, at 0x3404C4, which is what the compiler makes of a discarded read of a volatile
     * array. */
    D_003EC420;
    D_003EC450 += 1;
}
