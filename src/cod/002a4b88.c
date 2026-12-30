/* func_002A4B88 — accessor recovered by the symbolic decoder. */

#include "godhand/cFont.h"

__attribute__((section(".text.func_002A4B88")))
int func_002A4B88(cFont *self, int a1)
{
    return (short)self->slot[(unsigned)(a1 & 0xF000) >> 12].hE;     /* retail reads it signed */
}
