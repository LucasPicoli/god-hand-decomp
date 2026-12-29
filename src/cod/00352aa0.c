/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* Writes the timecode one picture after src into dst, with NTSC drop-frame. dst->fieldA and
 * dst->frameAdd are not written. */
__attribute__((section(".text.sfmpv_NextTc")))
void sfmpv_NextTc(SftimTc *src, SftimTc *dst)
{
    int rate = src->rate;
    int hour = src->hour;
    int min = src->min;
    int sec = src->sec;
    int fields = src->fieldA + src->fieldB;
    int frame = src->frame + src->frameAdd + 1;
    int fps = D_004596C8[rate];

    frame += fields / 2;
    fields %= 2;
    sec += frame / fps;
    frame %= fps;
    min += sec / 60;
    sec %= 60;
    hour += min / 60;
    min %= 60;
    if (src->drop != 0 && sec == 0 && min % 10 != 0) {
        if (frame == 0 || frame == 1)
            frame = 2;
    }
    dst->rate = rate;
    dst->drop = src->drop;
    dst->hour = hour;
    dst->min = min;
    dst->sec = sec;
    dst->frame = frame;
    dst->fieldB = fields;
}
