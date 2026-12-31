#include "godhand/cMovie.h"
#include "godhand/mwsfd.h"

__attribute__((section(".text.func_002D4248")))
int func_002D4248(cMovieTrack *track)
{
    int cur;
    int last;
    if (func_003447A8(track->handle, &track->id58, track->work) != 1)
        return 0;
    cur = track->id58;
    last = track->id5C;
    if (cur == last)
        return 1;
    if (last < 0)
        goto neg;
    mwPlyRelFrm(track->handle, last);
    cur = track->id58;
neg:
    track->id5C = cur;
    return 1;
}
