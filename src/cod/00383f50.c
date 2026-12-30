/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, from MenuCtl_toggleSndMute (src/cod/00382660.c). */
#include "godhand/menuCtl.h"
#include "godhand/criAix.h"

extern int MixChannel_isUniformC(void *owner, MenuPage *mix);
#define MENUSND_MUTE_VOL  -0x3C0        /* volume sent for a muted channel */

/* Sound test of a two-track list: on a button press flip the mute flag of the
 * picked channel in both tracks (channel 0 is the master and sets all four),
 * then send track 0's player the mute volume or the channel's level. */
__attribute__((section(".text.MenuCtl2_toggleSndMute")))
void MenuCtl2_toggleSndMute(MenuCtl *self, MenuPad *pad)
{
    MenuPage *snd = &self->page;
    MenuSndInfo *info = &self->page.aix;
    MenuSndInfo *info2 = &self->page.aix2;
    unsigned char *mute;
    unsigned char *mute2;

    if ((pad->press & 0xA000) == 0)
        return;
    mute = info->mute;
    mute2 = info2->mute;
    mute[snd->slot] ^= 1;
    mute2[snd->slot] ^= 1;
    if (snd->slot == 0) {
        int j;

        for (j = 0; j < 4; j++) {
            self->page.aix.mute[1 + j] = info->mute[snd->slot];
            self->page.aix2.mute[1 + j] = info2->mute[snd->slot];
        }
    } else if (MixChannel_isUniformC(self, snd) != 0) {
        info->mute[0] = mute[snd->slot];
        info2->mute[0] = mute2[snd->slot];
    }
    if (info->ply == 0)
        return;
    if (snd->slot != 0) {
        if (info->mute[snd->slot])
            AIXP_SetTrackVol(info->ply, snd->slot - 1, MENUSND_MUTE_VOL);
        else
            AIXP_SetTrackVol(info->ply, snd->slot - 1, snd->level[snd->slot]);
        return;
    }
    if (info->mute[snd->slot]) {
        int i;

        for (i = 0; i < info->track; i++)
            AIXP_SetTrackVol(info->ply, i, MENUSND_MUTE_VOL);
    } else {
        int k;

        for (k = 0; k < info->track; k++)
            AIXP_SetTrackVol(info->ply, k, snd->level[k + 1]);
    }
}
