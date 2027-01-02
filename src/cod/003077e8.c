/* sn-2.95.3-136 matched TU. */
/* Built with -O0. All three are __inline__: at -O0 only an inline function keeps its arguments in
 * registers (0x3077FC, 0x30784C, 0x307884). Without it func_003077E8 is 20 for 22 instructions and
 * func_00307840 16 for 13. */
#include "godhand/drawPrim.h"
#include "godhand/gameWork.h"

/* Returns 1 when bit n of the bit array at bits is set, counted from the top bit, else 0. */
__attribute__((section(".text.func_00307878")))
__inline__ unsigned char func_00307878(unsigned int *bits, unsigned int n)
{
    /* The ({ }) is our guess at a macro: without it the result is not moved to $v0 before the
     * andi (0x3078B4), and it is 24 for 25 instructions. (unsigned char): the andi at 0x3078B8. */
    return ({ (unsigned char)((bits[n >> 5] & (0x80000000U >> (n & 0x1F))) != 0); });
}

/* Returns 1 when bit n of GameWork.flags5E0 is set, counted from the top bit. */
__attribute__((section(".text.func_003077E8")))
__inline__ int func_003077E8(unsigned int n)
{
    return func_00307878(&GAMEWORK_AT(flags5E0), n);
}

/* Starts a draw context with no register values of its own. */
__attribute__((section(".text.func_00307840")))
__inline__ PolyCtx *func_00307840(PolyCtx *self)
{
    self->mode = 0;
    return self;
}
