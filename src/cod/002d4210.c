#include "godhand/cMovie.h"
#include "godhand/mwsfd.h"

/* The player's mwPlyGetStat status, kept in status too; 0 when the track holds no player. */
__attribute__((section(".text.func_002D4210")))
int func_002D4210(cMovieTrack *track)
{
    int result = 0;
    if (track->handle != 0) {
        /* cMovieTrack.handle holds the player's MwsfdHn pointer as an int. */
        result = mwPlyGetStat((MwsfdHn *)track->handle);
        track->status = result;
    }
    return result;
}
