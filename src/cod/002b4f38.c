#include "godhand/cMovie.h"

/* The first free track (no player), or -1 when all MOVIE_TRACK_NUM are in use. */
__attribute__((section(".text.func_002B4F38")))
int func_002B4F38(cMovie *self)
{
    cMovieTrack *t = self->track;
    int count = 0;

    for (;;) {
        if (!cMovieTrack_inUse(t))
            return count;
        count++;
        if (count >= MOVIE_TRACK_NUM)
            return -1;
        t++;
    }
}
