/* sn-2.95.3-136 */
#include "godhand/menuCtl.h"

/* Whether every other track has the volume of the picked one, on the right
 * channel or the left. ctx is not read. */
__attribute__((section(".text.func_00382520")))
int func_00382520(void *ctx, SndMixer *mix, unsigned char right)
{
    MenuSndInfo *trk = &mix->info;
    short *vol;
    short *sel;
    int i;

    if (right) {
        vol = mix->snd.panR;
        sel = &mix->snd.panR[mix->snd.slot];
    } else {
        vol = mix->snd.panL;
        sel = &mix->snd.panL[mix->snd.slot];
    }
    for (i = 0; i < trk->track; i++) {
        if (i != mix->snd.slot - 1 && vol[i + 1] != *sel) {
            return 0;
        }
    }
    return 1;
}
