/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/sfbufCnt.h"

/* Pass len bytes of track ch to its SJ object in mode (0 written, 1 read), retrying once with the
 * rest; a second shortfall sets SFBUF_ERR_SUPPLY. Adds len to the bytes written or read unless that
 * count is negative, resetting the continuity record first when mode and ch are 1, marks the handle
 * dirty and returns the error. Returns 0 at once for len 0, a track that is not ready or one
 * without an object. */
__attribute__((section(".text.sfbuf_RingAddSub")))
int sfbuf_RingAddSub(SftimHn *hn, int ch, int len, int mode)
{
    SfdTrack *track = hn->track;
    SfdTrack *t = &track[ch];
    SfdBufCh *buf = &t->buf;
    void *obj = buf->sup.sj;
    int err = 0;
    int got;

    if (len == 0)
        return 0;
    if (t->ready == 0 || obj == 0)
        return 0;
    got = Obj0000_Call_Vtbl6_Vtbl8_Field_1_0034C680(obj, mode, len);
    if (got < len) {
        int left = len - got;

        if (Obj0000_Call_Vtbl6_Vtbl8_Field_1_0034C680(obj, mode, left) < left)
            err = SFLIB_SetErr(hn, SFBUF_ERR_SUPPLY);
    }
    if (mode == 1) {
        if (ch == 1)
            sfbuf_ResetConti(buf);
        if (buf->rtotSj >= 0)
            buf->rtotSj += len;
    } else if (buf->wtot >= 0) {
        buf->wtot += len;
    }
    hn->dirty = 1;
    return err;
}
