/* cygnus-2.96 matched TU. */
#include "godhand/MpvDec.h"

/* When the decoder slot of hn is busy, copies its start time record back into hn (0xD6C) and
 * decodes the picture attributes again from the stream bytes in the slot's work area with *mpv.
 * *done is 1 when that succeeds, else 0. Returns 0, also without a slot or while it isn't busy, or
 * SFLIB_SetErr's code when the decode fails. */
__attribute__((section(".text.sfmpv_ReprocessShc")))
int sfmpv_ReprocessShc(SftimHn *hn, MpvHandle **mpv, int *done)
{
    MpvPicSrc src;
    int used;
    MpvDec *dec;

    *done = 0;
    dec = sfmpv_GetHd(hn);
    /* Two returns, not one if with ||: with it, 4 words differ (of 62). */
    if (dec == 0)
        return 0;
    if (dec->busy == 0)
        return 0;
    /* One struct copy: retail moves the block with ldl/ldr and sdl/sdr. */
    hn->tim.rec[0] = dec->start;
    src.work = &dec->work;
    /* The size through src.work: with dec->work.size, 20 words differ (of 62). */
    src.size = src.work->size;
    if (MPV_DecodePicAtr(*mpv, &src, &used) != 0)
        return SFLIB_SetErr(hn, MPV_ERR_PICATR);
    *done = 1;
    return 0;
}
