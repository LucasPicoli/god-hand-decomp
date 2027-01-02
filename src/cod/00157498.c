/* sn-2.95.3-136 matched TU. */
#include "godhand/fpu.h"

/* Rounds x to a multiple of unit: to the one nearer zero while the fraction left over is under a
 * half, else one step up (so a negative x is rounded toward zero). */
__attribute__((section(".text.RoundFloat")))
float RoundFloat(float x, float unit)
{
    float i;
    float frac;

    x *= 1.0f / unit;
    FPU_FRAC(frac, x);
    i = fpu_trunc(x);
    if (0.5f <= frac) {
        return (i + 1.0f) * unit;
    }
    return i * unit;
}
