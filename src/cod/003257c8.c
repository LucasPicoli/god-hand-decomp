/* cygnus-2.96 matched TU. */
#include "godhand/adxmThread.h"

/* Set six flags to 1 (0x3257FC..0x325814): the stop requests of the four server threads, which
 * func_003258B8, func_00325988, func_00325A58 and func_00325B90 read, and two (D_003C8168,
 * D_003C81A8) that no other retail code reads. */
__attribute__((section(".text.func_003257C8")))
void func_003257C8(void)
{
    D_003C8158 = 1;
    D_003C8168 = 1;
    D_003C8178 = 1;
    D_003C8188 = 1;
    D_003C8198 = 1;
    D_003C81A8 = 1;
}
