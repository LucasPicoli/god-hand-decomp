/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

__attribute__((section(".text._decPicture")))
int _decPicture(MpegDec *c)
{
    MpegPic *p;
    int r;

    if (c->picture_structure == MPEG_FRAME_PICTURE && c->secondField != 0) {
        _sceMpegError(c, D_0045E548);
        c->secondField = 0;
    }
    switch (c->picture_structure) {
    case MPEG_FRAME_PICTURE:
        p = c->curFrame;
        break;
    case MPEG_TOP_FIELD:
        p = c->curTop;
        break;
    case MPEG_BOTTOM_FIELD:
        p = c->curBot;
        break;
    default:
        p = c->curFrame;
        _sceMpegError(c, D_0045E568);
        break;
    }
    r = _sceMpegPictureData0(c);
    if (r != 0)
        p->decoded = 1;
    return r;
}
