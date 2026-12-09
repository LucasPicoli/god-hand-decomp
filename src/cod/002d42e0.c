#include "godhand/cMovie.h"

/* If the track holds a player, set unk60 to 1. */
__attribute__((section(".text.func_002D42E0")))
void func_002D42E0(cMovieTrack *track)
{
    if (track->handle) track->unk60 = 1;
}
