/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

__attribute__((section(".text._sceMpegFlush")))
int _sceMpegFlush(sceMpeg *m)
{
    MpegDec *c = m->sys;
    int ret = 0;

    if (c->seqFrameNum != 0 && c->state != 0) {
        int n = c->frameNum;
        if (c->secondField != 0) {
            _sceMpegError(c, D_0045E5D8);
        } else if (c->picture_structure == MPEG_FRAME_PICTURE) {
            _dispRefImage(c, c->bwdFrame, n - 1);
        } else {
            _dispRefImageField(c, c->bwdTop, c->bwdBot, n - 1);
        }
        c->secondField = 0;
        m->frameCount = c->frameNum - c->firstFrameNum;
        c->seqFrameNum = 0;
        ret = 1;
    }
    return ret;
}
