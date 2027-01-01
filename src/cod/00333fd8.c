/* cygnus-2.96: func_00333FD8, a short busy wait between two polls of a stream
 * that stops. */
#include "godhand/criFs.h"

/* Counts down and does nothing else; the five nops are the assembler's, for a short loop. With
 * "i >= 0" cc1 deletes the loop: 2 for 11 instructions. */
__attribute__((section(".text.func_00333FD8")))
void func_00333FD8(void)
{
    int i;

    for (i = 0x1FFF; i > -1; i -= 0x20) {
    }
}
