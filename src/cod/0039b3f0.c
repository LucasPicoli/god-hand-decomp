/* ee-2.9-991111 matched TU. */
/* SCE libmpeg: _dispRefImageField (1,056 bytes), show a decoded picture held as
 * two fields. */
#include "godhand/mpegOutput.h"

/* Set each field's times and flags in display order: when the field decoded last is the bottom one,
 * the top field is first and both get flag bit 6 (top_field_first). When the picture fits the
 * output buffer and both fields are decoded, copy it out from top, at twice the field's macroblock
 * height, and set dec->shown; the first time, also set state to 2 and firstFrameNum from
 * frameNum. */
__attribute__((section(".text._dispRefImageField")))
void _dispRefImageField(MpegDec *dec, MpegPic *top, MpegPic *bot, int n)
{
    /* n, the caller's fourth argument, is not read. */
    int mask;
    MpegPic *first;
    MpegPic *second;

    mask = 0;
    if (dec->picture_structure == MPEG_BOTTOM_FIELD) {
        first = top;
        second = bot;
        mask = 0x40;
    } else {
        first = bot;
        second = top;
    }
    setTimes(dec, first, &dec->mp->pts, &dec->mp->dts, &dec->mp->flags);
    dec->lastPts = dec->mp->pts;
    dec->fieldCount = 1;
    setTimes(dec, second, &dec->mp->pts2nd, &dec->mp->dts2nd, &dec->mp->flags2nd);
    dec->lastPts = dec->mp->pts2nd;
    dec->fieldCount = 1;
    dec->mp->flags |= mask;
    dec->mp->flags2nd |= mask;
    dec->shownDisplayH = first->display_horizontal_size;
    dec->shownDisplayV = first->display_vertical_size;
    dec->shownCentreH[0] = first->frame_centre_horizontal_offset[0];
    dec->shownCentreH[1] = second->frame_centre_horizontal_offset[1];
    dec->shownCentreV[0] = first->frame_centre_vertical_offset[0];
    dec->shownCentreV[1] = second->frame_centre_vertical_offset[1];
    if (checkPicSize(dec, top)) {
        if (top->decoded == 1 && bot->decoded == 1) {
            top->mbHeight <<= 1;
            if (dec->csc != 0)
                _sceMpegCscStoreRefImage(dec, top);
            else
                _cpr8(dec, top);
            top->mbHeight >>= 1;
            if (dec->state != 2) {
                dec->state = 2;
                dec->firstFrameNum = dec->frameNum;
            }
            dec->shown = 1;
        }
    }
}
