/* include/godhand/mpegOutput.h - what SCE libmpeg's two display functions (0x39B130, 0x39B3F0) both
 * have inline. Function names are ours. */
#ifndef GODHAND_MPEGOUTPUT_H
#define GODHAND_MPEGOUTPUT_H

#include "godhand/globals.h"
#include "godhand/sceMpeg.h"
#include "godhand/sceSnprintf.h"

/* 1 when the picture fits the output buffer; reports an error when it doesn't. */
static __inline__ int checkPicSize(MpegDec *dec, MpegPic *pic)
{
    char buf[0x100];
    int ok;

    if (dec->maxHeight != 0)
        ok = dec->maxWidth >= pic->width
          && dec->maxHeight >= pic->height;
    else
        ok = dec->maxMbs >= pic->mbWidth * pic->mbHeight;
    if (ok == 0) {
        sceSnprintf(buf, 0x100, D_0045E5A8, pic->width, pic->height);
        _sceMpegError(dec, buf);
    }
    return ok;
}

/* One picture's or field's times and flags. The pts is its own; with interpolate on, a picture
 * without one gets lastPts plus ptsStep * fieldCount / 2 (rounded with oddCount) when lastPts isn't
 * negative. A pts waiting in newPts replaces either. */
static __inline__ void setTimes(MpegDec *dec, MpegPic *pic, long *pts, long *dts, long *flags)
{
    if (dec->interpolate != 0 && pic->pts < 0 && dec->lastPts >= 0) {
        int b = dec->fieldCount;
        int odd = b & 1;
        int s = odd & ((dec->oddCount & 1) & (dec->ptsStep & 1));

        /* (int): the low word of the halved product */
        *pts = dec->lastPts + ((int)((dec->ptsStep * b) >> 1) + s);
        if (odd & dec->ptsStep)
            dec->oddCount++;
    } else {
        *pts = pic->pts;
    }
    if (dec->newPtsState == 2 && dec->newPts >= 0) {
        *pts = dec->newPts;
        dec->newPtsState = 0;
        dec->newPts = -1;
    }
    *dts = pic->dts;
    /* (long): the flags are built in 64 bits (dsll at 0x39B550-0x39B578); without the casts,
     * 10 words of _dispRefImageField differ (of 264) */
    *flags = ((long)pic->progressive_sequence << 8)
           | ((long)pic->progressive_frame << 7)
           | ((long)pic->top_field_first << 6)
           | ((long)pic->repeat_first_field << 5)
           | ((long)pic->picture_structure << 3)
           | (long)pic->picture_coding_type;
}

#endif /* GODHAND_MPEGOUTPUT_H */
