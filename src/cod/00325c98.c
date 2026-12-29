/* cygnus-2.96 matched TU. */
/* 0x00325C98, 296 bytes, CRI ADXPS2: the per-vsync step. Counts the vsync in D_003C7418. Unless a
 * step is already running: when D_003C80A4 is positive, wakes the server threads their flags allow
 * and counts the step in D_003C8130, then runs the vsync server functions. Returns the user
 * callback's result, or 0 without one. */
#include "godhand/adxm.h"
#include "godhand/adxmThread.h"
#include "godhand/globals.h"

/* This is ADXPS2_ExecVint in 3s-decomp's adx_mps2.c, with the same steps in the same order. */
__attribute__((section(".text.func_00325C98")))
int func_00325C98(int arg)
{
    D_003C7418++;
    if (D_003C81BC == 0) {
        D_003C81BC = 1;
        if (D_003C80A4 > 0) {
            if (D_003C80E8 != 1)
                func_00325240(D_003C8140);
            if (D_003C80F0 != 1)
                func_00325240(D_003C8144);
            if (GetD003C80A8_325610() == 1 && D_003C80EC != 1)
                func_00325240(D_003C813C);
            D_003C8130++;
        }
        ADXMNG_CallVintServerFunctions();
        D_003C81BC = 0;
    }
    if (D_003C81C0 != 0)
        return D_003C81C0(arg);
    return 0;
}
