/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/sfbufCnt.h"

/* Zero span, then put in it what track ch has in lane: the chunk up to the end of the ring buffer
 * and the one after the wrap. span stays zero for a track that is not ready or one without an
 * object. Returns 0. */
__attribute__((section(".text.func_0034C2D0")))
int func_0034C2D0(SftimHn *hn, int ch, SfdRbSpan *span, int lane)
{
    SfdTrack *track = hn->track;        /* a local, as in sfbuf_RingAddSub (0x34C2F8, 0x34C304) */
    SfdTrack *t = &track[ch];
    SjObj *sj = t->buf.sup.sj;
    SjChunk ck1;
    SjChunk ck2;

    span->ptr0 = 0;
    span->len0 = 0;
    span->ptr1 = 0;
    span->len1 = 0;
    span->unk10 = 0;
    span->tag = 0;
    span->unk18 = 0;
    if (t->ready == 0 || sj == 0) {
        return 0;
    }
    sfbuf_PeekChunk(sj, lane, &ck1, &ck2);
    span->ptr0 = ck1.data;
    span->len0 = ck1.len;
    span->ptr1 = ck2.data;
    span->len1 = ck2.len;
    return 0;
}
