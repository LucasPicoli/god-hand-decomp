/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* Set clock kind of hn. */
__attribute__((section(".text.SFTIM_SetTimeFn")))
void SFTIM_SetTimeFn(SftimHn *hn, SftimTimeFn fn, int kind)
{
    /* The local is our guess: with hn->tim.timeFn[kind], 2 words differ (of 4). */
    SftimWork *tim = &hn->tim;

    tim->timeFn[kind] = fn;
}
