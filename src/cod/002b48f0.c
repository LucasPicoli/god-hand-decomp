/* sn-2.95.3-136 matched TU. */
#include "godhand/cMovie.h"

extern void func_002B5AE8(void *a0);

/* Builds the movie manager: stores the track table at 0x00 (0x2B4920) and
 * clears the MOVIE_ALLOC_NUM slots at 0x1C (0x2B490C, loop 0x2B4928).
 * Returns a0 (0x2B4940). */
__attribute__((section(".text.func_002B48F0")))
cMovie *func_002B48F0(cMovie *a0)
{
    cMovieAlloc *q;
    int i;

    a0->track = D_005E7E30;
    q = a0->alloc;
    /* `!= -1`, not `>= 0`: retail materialises -1 and closes with `bne`. */
    for (i = MOVIE_ALLOC_NUM - 1; i != -1; i--) {
        func_002B5AE8(q);
        q++;
    }
    return a0;
}
