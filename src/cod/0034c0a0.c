/* cygnus-2.96 matched TU. */
#include "godhand/sfbufCnt.h"

/* Check a supply record: -1 when it has no SJ object; for a ring buffer, also -1 when buf is 0,
 * size is not positive or f14 is positive. Otherwise 0. */
__attribute__((section(".text.sfbuf_ChkSupSj")))
int sfbuf_ChkSupSj(SupInfo *q)
{
    if (q->sj == 0) {
        return -1;
    }
    if (q->f0 == SUP_KIND_RING) {
        if (q->buf == 0) {
            return -1;
        }
        if (q->size <= 0) {
            return -1;
        }
        if (q->f14 > 0) {
            return -1;
        }
    }
    return 0;
}
