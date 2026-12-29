/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

__attribute__((section(".text._groupOfPicturesHeader")))
void _groupOfPicturesHeader(MpegDec *s)
{
    s->unk0FC  = 0;
    s->wrap_flag = 1;
    s->base_index = s->max_index + 1;
    _sceMpegNextBit(s, 1);
    _sceMpegNextBit(s, 5);
    _sceMpegNextBit(s, 6);
    _sceMpegNextBit(s, 1);
    _sceMpegNextBit(s, 6);
    _sceMpegNextBit(s, 6);
    s->closed_gop  = _sceMpegNextBit(s, 1);
    s->broken_link = _sceMpegNextBit(s, 1);
    _extensionAndUserData(s);
}
