/* cygnus-2.96 matched TU. */
#include "godhand/M2vHn.h"

/* Counts to 64 and does nothing else. */
__attribute__((section(".text.M2VHDEC_Init")))
void M2VHDEC_Init(void)
{
    int i;

    /* Retail has the empty loop: the counter starts at 63 and drops by 32 until it is negative,
     * with no other instruction but nops (0x36DCE8 to 0x36DD08). */
    for (i = 0; i < 64; i++)
        ;
}
