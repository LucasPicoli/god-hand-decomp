/* sn-2.95.3-136 matched TU. */
#include "godhand/fpu.h"
#include "godhand/rand.h"

/* A random float from 0 to 1: the top 31 bits of the next random number, times 1 / 2^31. */
__attribute__((section(".text.func_0030F518")))
float func_0030F518(void)
{
    float f;

    FPU_FROM_INT_F4(f, func_0030F348() >> 1);
    return f * (1.0f / 2147483648.0f);
}
