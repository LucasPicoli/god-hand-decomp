/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 — SCE libmpeg 3.0.2, mpeg.o :: _decodeOrSkipFrame */
#include <godhand/gp.h>
#include "godhand/sceMpeg.h"

__attribute__((section(".text._decodeOrSkipFrame")))
int _decodeOrSkipFrame(sceMpeg *m, int p2, int p3)
{
    MpegDec *c;
    int ret;
    int skipped;
    int t;
    int q;
    MpegCbData cb;

    skipped = 0;
    c = m->sys;
    if (p3 == -1 || p2 < p3) {
        if (c->state == 0) {
            m->frameCount = 0;
            c->state = 1;
        }
        q = _updateRefImage(c, 0);
        t = 0;
        if (q != 0)
            t = (_decPicture(c) != 0);
        ret = t;
    } else {
        ret = _updateRefImage(c, 0);
        cb.type = 1;
        if (m != 0) {
            MpegDec *dec = m->sys;
            if (dec != 0) {
                MpegCbFunc fn = dec->cb[cb.type].func;
                if (fn != 0) {
                    void *oldgp = SetGp(dec->cb[cb.type].gp);
                    fn(m, &cb.type, dec->cb[cb.type].data);
                    SetGp(oldgp);
                }
            }
        }
        skipped = 1;
    }
    if (c->abort != 0) return 0;
    _sceMpegOutputFrame(c, c->frameNum, c->seqFrameNum);
    if (c->picture_structure != MPEG_FRAME_PICTURE && skipped == 0)
        c->secondField = (c->secondField == 0);
    m->frameCount = c->frameNum - c->firstFrameNum;
    if (c->secondField == 0) {
        c->frameNum = c->frameNum + 1;
        c->seqFrameNum = c->seqFrameNum + 1;
    }
    return ret;
}
