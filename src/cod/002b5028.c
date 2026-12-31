/* sn-2.95.3-136 matched TU. */
#include "godhand/cMovie.h"
#include "godhand/gsPacket.h"

/* Static initialiser: runs only when priority is 0xFFFF and initialize is
 * nonzero (0x2B5054, 0x2B505C); otherwise it returns without writing the
 * manager, the clip tables or the tracks. When it runs it builds the movie
 * manager, fills both clip tables and builds the tracks. */
__attribute__((section(".text.cMovie_initialize")))
void cMovie_initialize(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        cMovieClip *clip;
        cMovieClip *langClip;
        cMovieTrack *track;
        int i;

        func_002B48F0(&D_005E79D0);
        /* Each clip is built apart, cleared first (memset at 0x2B5084), and copied into its
         * table through a walking pointer ($s0, 0x2B510C). Retail copies each 0x30-byte clip
         * with ldl/ldr and sdl/sdr (first copy 0x2B5124 to 0x2B5180). unk08 and unk0A are
         * left out: that is what makes the compiler clear the clip. With the two zeros
         * written: 566 for 687 instructions. With indexed stores and no pointer: 675 for 687. */
        clip = D_005E7BF0;
        *clip = (cMovieClip){
            .name = D_0044B290, .w = 640, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x600000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 127, .volMode2 = 80,
            .flags = MOVIE_TRACK_SKIP | MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_NOPAUSE
                     | MOVIE_TRACK_STREAM
        };
        clip++;
        *clip = (cMovieClip){
            .name = D_0044B2A8, .w = 512, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x800000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 127, .volMode2 = 80,
            .flags = MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_NOPAUSE | MOVIE_TRACK_STREAM
        };
        clip++;
        *clip = (cMovieClip){
            .name = D_0044B2A8, .w = 512, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x800000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 80, .volMode2 = 60,
            .flags = MOVIE_TRACK_SKIP | MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_STREAM
        };
        clip++;
        *clip = (cMovieClip){
            .name = D_0044B2B8, .w = 512, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x600000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 80, .volMode2 = 60,
            .flags = MOVIE_TRACK_SKIP | MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_STREAM
        };
        clip++;
        *clip = (cMovieClip){
            .name = D_0044B2D0, .w = 512, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x600000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 80, .volMode2 = 60,
            .flags = MOVIE_TRACK_SKIP | MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_STREAM
        };
        clip++;
        *clip = (cMovieClip){
            .name = D_0044B2E0, .w = 512, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x600000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 80, .volMode2 = 60,
            .flags = MOVIE_TRACK_SKIP | MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_STREAM
        };
        /* A pointer of its own: retail has it in $s2 from the first clip on (0x2B50E4). With
         * clip used again: 679 for 687 instructions. */
        langClip = D_005E7D10;
        *langClip = (cMovieClip){
            .name = D_0044B290, .w = 640, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x600000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 127, .volMode2 = 80,
            .flags = MOVIE_TRACK_SKIP | MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_NOPAUSE
                     | MOVIE_TRACK_STREAM
        };
        langClip++;
        *langClip = (cMovieClip){
            .name = D_0044B2F0, .w = 512, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x800000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 127, .volMode2 = 80,
            .flags = MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_NOPAUSE | MOVIE_TRACK_STREAM
        };
        langClip++;
        *langClip = (cMovieClip){
            .name = D_0044B2F0, .w = 512, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x800000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 80, .volMode2 = 60,
            .flags = MOVIE_TRACK_SKIP | MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_STREAM
        };
        langClip++;
        *langClip = (cMovieClip){
            .name = D_0044B2B8, .w = 512, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x600000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 80, .volMode2 = 60,
            .flags = MOVIE_TRACK_SKIP | MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_STREAM
        };
        langClip++;
        *langClip = (cMovieClip){
            .name = D_0044B2D0, .w = 512, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x600000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 80, .volMode2 = 60,
            .flags = MOVIE_TRACK_SKIP | MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_STREAM
        };
        langClip++;
        *langClip = (cMovieClip){
            .name = D_0044B2E0, .w = 512, .h = 448, .scrW = D_003C1180, .scrH = D_003C118C,
            .f34 = 0x600000, .f28 = 0x11, .f2C = 1, .f30 = 2, .f38 = 3, .vol = 80, .volMode2 = 60,
            .flags = MOVIE_TRACK_SKIP | MOVIE_CLIP_LOCK_PAD | MOVIE_TRACK_STREAM
        };
        track = D_005E7E30;
        /* Counts down to -1 (0x2B5AA8). With `i >= 0`, or counting up: 686 for 687
         * instructions. */
        for (i = MOVIE_TRACK_NUM - 1; i != -1; i--) {
            func_002D36E8(track);
            track++;
        }
    }
}
