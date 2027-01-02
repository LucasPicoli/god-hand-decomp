/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/sfmpvDec.h"

/* Write the object of track trno to *out. A track that is not set up raises
   SFD_ERR_TRACK_NOT_READY and leaves *out at 0. */
__attribute__((section(".text.SFBUF_RingGetSj")))
int SFBUF_RingGetSj(SftimHn *hn, int trno, SjObj **out) {
    SfdTrack *table = hn->track;
    SfdTrack *tr = table + trno;

    *out = 0;
    if (__builtin_expect(tr->ready, 0) == 0)
        return SFLIB_SetErr(hn, SFD_ERR_TRACK_NOT_READY);
    *out = tr->buf.sup.sj;
    return 0;
}
