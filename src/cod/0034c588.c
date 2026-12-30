/* cygnus-2.96 matched TU. */

#include "godhand/criSjIf.h"

#define SJ_GetNumData(sj, t)        ((sj)->vt->getNumData((sj), (t)))
#define SJ_GetChunk(sj, t, n, ck)   ((sj)->vt->getChunk((sj), (t), (n), (ck)))
#define SJ_UngetChunk(sj, t, ck)    ((sj)->vt->ungetChunk((sj), (t), (ck)))

__attribute__((section(".text.sfbuf_PeekChunk")))
Sint32 sfbuf_PeekChunk(SjObj *sj, Sint32 type, SjChunk *ck1, SjChunk *ck2)
{
    Sint32 ndata;

    ndata = SJ_GetNumData(sj, type);
    SJ_GetChunk(sj, type, 0x7FFFFFFF, ck1);
    if (ck1->len < ndata) {
        SJ_GetChunk(sj, type, 0x7FFFFFFF, ck2);
        SJ_UngetChunk(sj, type, ck2);
    } else {
        ck2->data = 0;
        ck2->len = 0;
    }
    SJ_UngetChunk(sj, type, ck1);
    return ndata;
}
