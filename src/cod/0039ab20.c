/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 — SCE libmpeg 3.0.2, mpeg.o :: _sceMpegDispatchMpegCallback */
#include <godhand/gp.h>
#include "godhand/sceMpeg.h"

__attribute__((section(".text._sceMpegDispatchMpegCallback")))
int _sceMpegDispatchMpegCallback(sceMpeg *m, int *cb)
{
    int ret = 0;

    if (m != 0) {
        MpegDec *c = m->sys;
        if (c != 0) {
            MpegCbFunc fn = c->cb[cb[0]].func;
            if (fn != 0) {
                void *oldgp = SetGp(c->cb[cb[0]].gp);
                ret = fn(m, cb, c->cb[cb[0]].data);
                SetGp(oldgp);
            }
        }
    }
    return ret;
}
