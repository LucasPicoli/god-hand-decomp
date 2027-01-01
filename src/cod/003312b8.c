/* cygnus-2.96: func_003312B8, a short busy wait between two polls of a request. */
#include "godhand/iopReq.h"

/* Counts down and does nothing else; the five nops are the assembler's, for a short loop. With
 * "i >= 0" cc1 deletes the loop: 2 for 11 instructions. */
__attribute__((section(".text.func_003312B8")))
void func_003312B8(void)
{
    int i;

    for (i = 0x3FFF; i > -1; i -= 0x20) {
    }
}
