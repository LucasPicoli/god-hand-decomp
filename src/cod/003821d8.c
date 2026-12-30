/* sn-2.95.3-136: func_003821D8, push every channel's volume to the mixer; when func_00382850 reports
 * the list is active, muted channels are sent -960 instead. */
#include "godhand/menuCtl.h"
#include "godhand/criAix.h"
extern int func_00382850(void *self, MenuSndInfo *list);

__attribute__((section(".text.func_003821D8")))
void func_003821D8(void *self, SndMixer *ch)
{
    MenuSndInfo *list = &ch->info;
    int i;

    if (func_00382850(self, list) != 0) {
        for (i = 0; i < list->track; i++) {
            if (ch->info.mute[i + 1])
                AIXP_SetTrackVol(list->ply, i, -0x3C0);
            else
                AIXP_SetTrackVol(list->ply, i, ch->snd.level[i + 1]);
        }
    } else {
        for (i = 0; i < list->track; i++)
            AIXP_SetTrackVol(list->ply, i, ch->snd.level[i + 1]);
    }
}
