/* ee-2.9-991111 matched TU. */
#include "godhand/mpegOutput.h"

/* ee-2.9-991111 — SCE libmpeg 3.0.2, output.o :: _dispRefImage */

__attribute__((section(".text._dispRefImage")))
void _dispRefImage(MpegDec *dec, MpegPic *pic, int n)
{
    /* n, the caller's third argument, is not read. */
    setTimes(dec, pic, &dec->mp->pts, &dec->mp->dts, &dec->mp->flags);
    dec->lastPts = dec->mp->pts;
    /* (int): the shifted flags fit in a word */
    dec->fieldCount = D_003FA1F8[(int)(dec->mp->flags >> 5) & 0xF];
    dec->shownDisplayH = pic->display_horizontal_size;
    dec->shownDisplayV = pic->display_vertical_size;
    dec->shownCentreH[0] = pic->frame_centre_horizontal_offset[0];
    dec->shownCentreH[1] = pic->frame_centre_horizontal_offset[1];
    dec->shownCentreH[2] = pic->frame_centre_horizontal_offset[2];
    dec->shownCentreV[0] = pic->frame_centre_vertical_offset[0];
    dec->shownCentreV[1] = pic->frame_centre_vertical_offset[1];
    dec->shownCentreV[2] = pic->frame_centre_vertical_offset[2];
    if (checkPicSize(dec, pic)) {
        if (pic->decoded == 1) {
            if (dec->csc != 0)
                _sceMpegCscStoreRefImage(dec, pic);
            else
                _cpr8(dec, pic);
            if (dec->state != 2) {
                dec->state = 2;
                dec->firstFrameNum = dec->frameNum;
            }
            dec->shown = 1;
        }
    }
}
