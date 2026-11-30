#include "include_asm.h"
#include "godhand/mmi.h"

/* sceVu0TransposeMatrix -- transpose a 4x4 matrix (a1 -> a0) using the EE's
 * 128-bit MMI parallel-extend / parallel-copy ops.  A pure SIMD register
 * shuffle with no C form; see godhand/mmi.h. */

/* Sony compiled this routine from C (config/retail_authored_asm.txt), so the
 * whole-routine asm block below is not a match. The default build takes the
 * retail bytes through INCLUDE_ASM until a C body matches. */

#ifdef NON_MATCHING
__attribute__((section(".text.sceVu0TransposeMatrix")))
void sceVu0TransposeMatrix(void *a0, void *a1) {
    MMI_TRANSPOSE_MATRIX4(a0, a1);
}
#else
INCLUDE_ASM("nonmatching", sceVu0TransposeMatrix);
#endif
