/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, from MenuCtl_toggleSndMute (src/cod/00382660.c). */
#include "godhand/menuCtl.h"

extern void AIXP_SetTrackVol(int ply, int trno, int level);

/* The channel picker of the two-track sound test: MenuSnd with the slot at
 * 0x04 and the levels at 0x08. */
typedef struct MenuSnd2 {
    char unk00[4];
    unsigned char slot;                 /* 0x04 picked channel, 0 for all */
    char unk05[3];
    short level[5];                     /* 0x08 per-channel levels, 1-based */
} MenuSnd2;

/* The menu page that drives two sound-test tracks at once. */
typedef struct MenuCtl2 {
    char unk000[0x370];
    MenuSnd2 snd;                       /* 0x370 */
    char unk382[0x414 - 0x382];
    MenuSndInfo trk[2];                 /* 0x414 */
} MenuCtl2;

extern int MixChannel_isUniformC(void *owner, void *mix);
#define MENUSND_MUTE_VOL  -0x3C0        /* volume sent for a muted channel */

/* Sound test of a two-track list: on a button press flip the mute flag of the
 * picked channel in both tracks (channel 0 is the master and sets all four),
 * then send track 0's player the mute volume or the channel's level. */
__attribute__((section(".text.MenuCtl2_toggleSndMute")))
void MenuCtl2_toggleSndMute(MenuCtl2 *self, MenuPad *pad)
{
    MenuSnd2 *snd = &self->snd;
    MenuSndInfo *info = &self->trk[0];
    MenuSndInfo *info2 = &self->trk[1];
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
            self->trk[0].mute[1 + j] = info->mute[snd->slot];
            self->trk[1].mute[1 + j] = info2->mute[snd->slot];
        }
    } else if (MixChannel_isUniformC(self, snd) != 0) {
        info->mute[0] = mute[snd->slot];
        info2->mute[0] = mute2[snd->slot];
    }
    if (info->ply == 0)
        return;
    if (snd->slot != 0) {
        if (info->mute[snd->slot])
            AIXP_SetTrackVol((int)info->ply, snd->slot - 1, MENUSND_MUTE_VOL);
        else
            AIXP_SetTrackVol((int)info->ply, snd->slot - 1, snd->level[snd->slot]);
        return;
    }
    if (info->mute[snd->slot]) {
        int i;

        for (i = 0; i < info->track; i++)
            AIXP_SetTrackVol((int)info->ply, i, MENUSND_MUTE_VOL);
    } else {
        int k;

        for (k = 0; k < info->track; k++)
            AIXP_SetTrackVol((int)info->ply, k, snd->level[k + 1]);
    }
}
