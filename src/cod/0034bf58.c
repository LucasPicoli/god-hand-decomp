/* cygnus-2.96 matched TU. */

#include "godhand/Sfd.h"

extern void sfbuf_InitBufData(void *d, int type, int flag);
extern void sfbuf_InitUoSj(void *p);

__attribute__((section(".text.sfbuf_InitUoSjBuf")))
void sfbuf_InitUoSjBuf(SfdTrack *trk, int *p1, int *p2, int no)
{
    SfdTrack *t = &trk[no];
    SfdBufCh *buf = &t->buf;
    sfbuf_InitBufData(t, 3, 1);
    sfbuf_InitUoSj(buf);
}
