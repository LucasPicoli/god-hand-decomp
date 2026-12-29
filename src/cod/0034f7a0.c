/* cygnus-2.96: Sofdec per-channel helpers (0x34F7A0..). */
#include "godhand/mwsfd.h"

__attribute__((section(".text.sfmps_GetPrepDst")))
int sfmps_GetPrepDst(SftimHn *hn)
{
    SfdChIds *set = &hn->ch;
    int ret = 0;

    if (set->audio != SFD_CH_NONE) {
        ret = SFBUF_GetPrepFlg(hn, set->audio);
    }
    if (set->video != SFD_CH_NONE) {
        ret |= SFBUF_GetPrepFlg(hn, set->video);
    }
    if (set->other != SFD_CH_NONE) {
        ret |= SFBUF_GetPrepFlg(hn, set->other);
    }
    return ret;
}

__attribute__((section(".text.sfmps_SetPrepDst")))
void sfmps_SetPrepDst(SftimHn *hn, int arg)
{
    SfdChIds *set = &hn->ch;

    if (set->audio != SFD_CH_NONE) {
        SFBUF_SetPrepFlg(hn, set->audio, arg);
    }
    if (set->video != SFD_CH_NONE) {
        SFBUF_SetPrepFlg(hn, set->video, arg);
    }
    if (set->other != SFD_CH_NONE) {
        SFBUF_SetPrepFlg(hn, set->other, arg);
    }
}
