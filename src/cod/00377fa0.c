/* sn-2.95.3-136 matched TU. */
#include "godhand/sndTiming.h"

/* Step the random word: the high byte of 3 times it becomes the new high byte and is added to the
 * low one (0x377FB0-0x377FD4). If that leaves the word as it was, 1 is added to it (0x377FE8).
 * Returns the low byte from before that add (0x377FF4). The bytes are set through SndHalf because
 * building the word with shifts and masks comes out one instruction short. */
__attribute__((section(".text.SdeRndGet")))
int SdeRndGet(void)
{
    SndHalf r;
    short t;

    r.w = D_0076A790.random;
    t = r.w * 3;
    r.u.l += t >> 8;
    r.u.h = t >> 8;
    if (D_0076A790.random == r.w)
        D_0076A790.random++;
    else
        D_0076A790.random = r.w;
    return r.u.l;
}
