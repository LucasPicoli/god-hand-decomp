#include "godhand/cMovie.h"

extern int D_00747A84;

/* Stop the track playing handle, if one does (func_002D42E0), then clear the "movie playing"
 * bit (0x2000) of the system state D_00747A84 either way. */
__attribute__((section(".text.cMovie_Stop")))
void cMovie_Stop(cMovie *self, unsigned int handle) {
    cMovieTrack *track = func_002B4F98(self, handle);
    if (track)
        func_002D42E0(track);
    D_00747A84 &= ~MOVIE_SYS_PLAYING;
}
