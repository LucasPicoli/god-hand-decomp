/* sn-2.95.3-136 matched TU. */

#include "godhand/cMovie.h"
#include "godhand/mwsfd.h"
#include "godhand/seqNode.h"

/* Copy a clip's settings into the track and set its player up. Without MOVIE_TRACK_NOPAUSE the
 * player starts paused. Returns 1, or 0 when the setup fails. */
__attribute__((section(".text.func_002D3C78")))
int func_002D3C78(cMovieTrack *track, cMovieClip *clip) {
    track->w = clip->w;
    track->h = clip->h;
    track->unk20 = clip->unk08;
    track->unk22 = clip->unk0A;
    track->scrW = clip->scrW;
    track->scrH = clip->scrH;
    track->f28 = clip->f28;
    track->f2C = clip->f2C;
    track->f30 = clip->f30;
    track->f34 = clip->f34;
    track->f38 = clip->f38;
    if (SdeSystemOutModeGet() == 2) {
        track->vol = track->volBase = clip->volMode2;
    } else {
        track->vol = track->volBase = clip->vol;
    }
    track->flags = clip->flags;
    track->volFrames = 0.0f;
    track->id58 = -1;
    track->id5C = -1;
    track->volScale = 1.0f;
    if (func_002D3D88(track) == 0) {
        return 0;
    }
    track->unk60 = 0;
    if (!(track->flags & MOVIE_TRACK_NOPAUSE)) {
        func_00345F48(track->handle, 1);
    }
    return 1;
}
