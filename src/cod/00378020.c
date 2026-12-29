/* sn-2.95.3-136 matched TU. */
#include "godhand/sndRamp.h"

__attribute__((section(".text.SdeFadeSpdSet")))
void SdeFadeSpdSet(SndRamp *r) {
    int d = (short)(r->target - r->cur);

    r->step = d / r->count;
    if (r->step == 0) {
        r->step = (d > 0) ? 1 : -1;
    }
    r->count = 0;
}
