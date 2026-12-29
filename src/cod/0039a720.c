/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 — SCE libmpeg 3.0.2, mpeg.o :: _decodeOrSkipField */
#include <godhand/gp.h>
#include "godhand/sceMpeg.h"

__attribute__((section(".text._decodeOrSkipField")))
int _decodeOrSkipField(sceMpeg *m, int p2, int p3)
{
    MpegDec *c;
    int first;
    int ret;
    int r;
    int want;
    MpegCbData cb;

    first = 0;
    c = m->sys;
    c->secondField = 0;
    if (p3 == -1 || p2 < p3)
        first = 1;
    if (c->state == 0) {
        m->frameCount = 0;
        c->state = 1;
    }
    if (_updateRefImage(c, 0) != 0 && first != 0)
        _decPicture(c);
    if (c->abort != 0) return 0;
    c->secondField = 1;
    if (_sceMpegNextHeader(c) == 0) {
        _sceMpegFlush(m);
        c->seqEnd = 1;
        return 0;
    }
    want = (c->first_picture_structure == MPEG_TOP_FIELD) ? 2 : 1;
    if (c->picture_structure != want) return -1;
    r = 0;
    if (_updateRefImage(c, 1) != 0)
        r = 1;
    ret = 0;
    if (r != 0 && first != 0) {
        if (_decPicture(c) != 0)
            ret = 1;
    }
    if (c->abort != 0) return 0;
    _sceMpegOutputFrame(c, c->frameNum, c->seqFrameNum);
    c->secondField = 0;
    m->frameCount = c->frameNum - c->firstFrameNum;
    c->frameNum = c->frameNum + 1;
    c->seqFrameNum = c->seqFrameNum + 1;
    if (first == 0) {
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
    }
    return ret;
}
