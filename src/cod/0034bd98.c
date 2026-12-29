/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"

__attribute__((section(".text.sfbuf_DestroySjSub")))
void sfbuf_DestroySjSub(SftimHn *hn, int no)
{
    SfdTrack *tbl = hn->track;
    SfdTrack *trk = &tbl[no];
    SfdBufCh *buf = &trk->buf;

    int kind = trk->kind;

    if (kind == 5) {
        if (buf->sup.sj != 0) {
            buf->sup.sj->vt->destroy(buf->sup.sj);
            buf->sup.sj = 0;
        }
    }
}
