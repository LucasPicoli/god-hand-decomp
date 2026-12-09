/* sn-2.95.3-136 matched TU. */
#include "godhand/cMovie.h"

/* The state of the clip playing handle: 0 when no track plays it, else from the player's
 * status: 1 for 1, 2 for 2, 3 for 0 and 3-5, and 0 for any other value. */
__attribute__((section(".text.cMovie_GetStatus")))
int cMovie_GetStatus(cMovie *self, unsigned int handle) {
    cMovieTrack *track;

    track = func_002B4F98(self, handle);
    if (track == 0) {
        return 0;
    }
    switch (func_002D4210(track)) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 0:
    case 3:
    case 4:
    case 5:
        return 3;
    }
    return 0;
}
