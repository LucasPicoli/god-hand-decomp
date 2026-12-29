/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/fpu.h"
#include "godhand/espSys.h"

/* func_002FA350: scales *frame by 100, truncates it to an int (one more if there was a fraction),
 * adds the truncated global step and divides by 100 again. */
__attribute__((section(".text.func_002FA350")))
void func_002FA350(float *frame)
{
    float t;
    int i;
    int step;

    t = *frame * 100.0f;
    *frame = t;
    /* Retail converts in place (cvt.w.s $f0, $f0): with (int), 34 for 35 instructions. */
    FPU_CVT_W_S(t, t);
    FPU_MFC1(i, t);
    /* a difference: as *frame != (float)i, 34 for 35 instructions */
    if (*frame - (float)i != 0.0f) {
        i++;
    }
    t = D_00741DC0 * D_00747A14 * 100.0f;
    FPU_CVT_W_S(t, t);
    FPU_MFC1(step, t);
    *frame = (float)(i + step) / 100.0f; /* (float): back from hundredths */
}
