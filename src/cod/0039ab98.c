/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 — SCE libmpeg 3.0.2, mpeg.o :: _sceMpegDispatchMpegCbNodata */
#include <godhand/gp.h>
#include "godhand/sceMpeg.h"

__attribute__((section(".text._sceMpegDispatchMpegCbNodata")))
int _sceMpegDispatchMpegCbNodata(sceMpeg *m)
{
    MpegCbData cb;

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
    return 1;
}
