/* sn-2.95.3-136 matched TU. */
#include "godhand/cMovie.h"
#include "godhand/mwsfd.h"
#include "godhand/mwsfPlay.h"
#include "godhand/criStm.h"
#include "godhand/debugPrint.h"

/* One frame of a track; nothing while it holds no player. A MOVIE_TRACK_SKIP track is set to be
 * released on the pad bit once scaledB is above 30, and any track on player status 4. A debug
 * line says whether there is a frame record and a buffer.
 * State 0 gets the next frame. If it has a buffer, cell18 is set to the image (past the header
 * for TEXIMG) and f28 picks: 0 and 0x11 convert (f30 == 1) or block copy into an IMAGE, else
 * point cell18 at the buffer; 0x21 converts into an IMAGE, else converts and copies 16 pixel
 * columns uncached; 0x31 and 0x41 convert by one of two calls; 0x101 copies uncached; others
 * do nothing. A STREAM track is then drawn, and status 3 with no buffer sets it to be released.
 * State 1 stops the player and, like state 2, frees the track and returns. Otherwise the volume
 * then moves towards volBase * volScale (at once when volFrames is not above 0) and is set on
 * the player.
 * compile_config.json sets fp_hazard_rules "div" for the two nops before div.s (0x2D3B34);
 * without it 275 for 277 instructions. */
__attribute__((section(".text.func_002D3750")))
void func_002D3750(cMovieTrack *track)
{
    if (!cMovieTrack_inUse(track))
        return;
    if ((track->flags & MOVIE_TRACK_SKIP) && func_002D42B0(track) > 30
            && (D_00747640 & MOVIE_SKIP_PAD))
        func_002D42E0(track);
    track->status = mwPlyGetStat(track->handle);
    if (track->status == 4)
        track->unk60 = 1;

    if (track->work == 0)
        printf_2E0DA8(32, 32, 0, 2, D_0044D160);
    else if (track->work->w00 != 0)
        printf_2E0DA8(32, 32, 0, 2, D_0044D170);
    else
        printf_2E0DA8(32, 32, 0, 2, D_0044D178);

    switch (track->unk60) {
    case 0:
        func_002D4248(track);
        if (track->work->w00 != 0) {
            if (track->flags & MOVIE_TRACK_TEXIMG)
                track->cell18 = (char *)track->img + MOVIE_IMG_HDR; /* void * holds the header */
            else
                track->cell18 = track->img;
            switch (track->f28) {
            case 0:
            case 0x11:
                if (track->flags & MOVIE_TRACK_IMAGE) {
                    if (track->f30 == 1) {
                        Forward347218_3471F0(track->handle, track->work->a0C * 4,
                                             track->work->a10);
                        Forward349988_349960(track->handle, track->work, track->cell18);
                    } else {
                        /* func_002D4B08 takes its addresses as ints */
                        func_002D4B08(track, track->work->w00, track->work->a0C,
                                      track->work->a10, (int)track->cell18,
                                      track->work->a0C * 4, track->work->a10);
                    }
                } else {
                    track->cell18 = (char *)track->work->w00; /* w00 is the buffer as an int */
                }
                break;
            case 0x21:
                if (track->flags & MOVIE_TRACK_IMAGE) {
                    Forward349988_349960(track->handle, track->work, track->cell18);
                } else {
                    char *src;
                    char *dst;
                    int i;

                    func_003498E8(track->handle, track->work, track->cell18);
                    src = (char *)track->work->w00; /* w00 is the buffer as an int */
                    /* the uncached view of the image */
                    dst = (char *)((unsigned int)track->cell18 | 0x30000000);
                    for (i = 0; i < track->w / 16; i++) {
                        func_003A5148(dst, src, track->h * 32);
                        dst += track->h * 32;
                        src += track->h * 64;
                    }
                }
                break;
            case 0x31:
            case 0x41:
                if (track->flags & MOVIE_TRACK_IMAGE)
                    Forward349988_349960(track->handle, track->work, track->cell18);
                else
                    func_003498E8(track->handle, track->work, track->cell18);
                break;
            case 0x101:
                /* copied through the uncached view of the image; w00 is the buffer as an int */
                func_003A5148((void *)((unsigned int)track->cell18 | 0x30000000),
                              (void *)track->work->w00, track->w * track->h * 4);
                break;
            }
        }
        if (track->flags & MOVIE_TRACK_STREAM)
            func_002D4340(track);
        if (track->status == 3 && track->work->w00 == 0)
            track->unk60 = 1;
        break;
    case 1:
        if (track->handle != 0)
            Forward345EE0_345EC8(track->handle);
        track->unk60 = 2;
        /* fall through */
    case 2:
        ResHolder_release(track);
        return;
    }

    if (track->volFrames > 0.0f) {
        track->vol -= (track->vol - track->volBase * track->volScale) / track->volFrames;
        track->volFrames -= 1.0f;
    } else {
        track->vol = track->volBase * track->volScale;
    }
    if (track->handle != 0)
        mwPlySetOutVol(track->handle, D_003F2060[(int)track->vol]); /* the volume as an index */
}
