#include "godhand/criAix.h"

__attribute__((section(".text.aixp_is_track_playend")))
int aixp_is_track_playend(AixpHn *hn)
{
    int i;
    int r;

    if (func_0032F468(hn->dmx) != 3)
        goto fail;
    for (i = 0; i < hn->ntrk; i++) {
        r = GuardedCall_00329FD0_329F98(hn->adxt[i]);
        if (r != 5 && r != 0)
            break;
    }
    if (i != hn->ntrk)
        goto fail;
    return 1;
fail:
    return 0;
}
