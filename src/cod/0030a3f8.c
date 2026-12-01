#include "include_asm.h"
#include "godhand/mmi.h"
#include "godhand/sceVu0.h"

/* sceVu0InversMatrix -- invert a rigid-body matrix at m1 into m0: transpose the
 * upper-left 3x3 basis (MMI shuffle) and inverse-rotate the negated
 * translation through VU0.  Single hardware-intrinsic block; see godhand/mmi.h. */

/* Sony compiled this routine from C (config/retail_authored_asm.txt), so the
 * whole-routine asm block below is not a match. The default build takes the
 * retail bytes through INCLUDE_ASM until a C body matches. */

#ifdef NON_MATCHING
__attribute__((section(".text.sceVu0InversMatrix")))
void sceVu0InversMatrix(void *m0, void *m1) {
    MMI_INVERSE_RT_MATRIX(m0, m1);
}
#else
INCLUDE_ASM("nonmatching", sceVu0InversMatrix);
#endif
