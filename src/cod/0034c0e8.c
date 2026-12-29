/* cygnus-2.96 matched TU. */

#include "godhand/sfbufCnt.h"
#include "godhand/sftim.h"

extern void sfbuf_SetSupSj(SfdBufCh *buf, SupInfo *q, SfdTrack *trk, int flag);

__attribute__((section(".text.sfbuf_SetSupplySjSub")))
int sfbuf_SetSupplySjSub(SftimHn *hn, SupInfo *q, int no)
{
    SfdTrack *tbl = hn->track;
    SfdTrack *trk = &tbl[no];
    SfdBufCh *buf = &trk->buf;

    if (trk->kind != 4) {
        return SFLIB_SetErr(hn, 0xFF000409);
    }
    sfbuf_SetSupSj(buf, q, trk, q->sj != 0);
    return 0;
}
