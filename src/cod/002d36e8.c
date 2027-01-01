/* sn-2.95.3-136 matched TU. */
#include "godhand/cMovie.h"

/* Clears handle (0x2D36EC), buf04 (0x2D36F0), work (0x2D36F4), img (0x2D36F8),
 * cell18 (0x2D36FC) and fxbuf (0x2D3704), and returns the track. */
__attribute__((section(".text.func_002D36E8")))
cMovieTrack *func_002D36E8(cMovieTrack *a0)
{
    a0->handle = 0;
    a0->buf04 = 0;
    a0->work = 0;
    a0->img = 0;
    a0->cell18 = 0;
    a0->fxbuf = 0;
    return a0;
}
