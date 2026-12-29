/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 — SCE libmpeg 3.0.2, mpeg.o :: sceMpegAddCallback */
#include <godhand/gp.h>
#include "godhand/sceMpeg.h"

__attribute__((section(".text.sceMpegAddCallback")))
MpegCbFunc sceMpegAddCallback(sceMpeg *m, int cbid, MpegCbFunc func, void *data)
{
    MpegDec *c = m->sys;
    MpegCbFunc old;

    old = c->cb[cbid].func;
    c->cb[cbid].func = func;
    c->cb[cbid].data = data;
    c->cb[cbid].gp = GetGp();
    return old;
}

/* ee-2.9-991111 — SCE libmpeg 3.0.2, mpeg.o :: _decodeOrSkip */

__attribute__((section(".text._decodeOrSkip")))
int _decodeOrSkip(sceMpeg *m, int p2, int p3)
{
    MpegDec *dec = m->sys;

    if (dec->picture_structure != MPEG_FRAME_PICTURE)
        return _decodeOrSkipField(m, p2, p3);
    return _decodeOrSkipFrame(m, p2, p3);
}
