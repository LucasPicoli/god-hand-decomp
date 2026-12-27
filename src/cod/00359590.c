/* cygnus-2.96: sfpts_ReadPtsQueSub, skips the queued items reported by sfpts_SearchPtsQue and
 * returns the item at the new head of the 16-byte ring queue. */
#include "godhand/sfpts.h"

__attribute__((section(".text.sfpts_ReadPtsQueSub")))
void sfpts_ReadPtsQueSub(SfptsQue *que, unsigned int pos, SfptsItem *out, unsigned int base,
                         unsigned int size)
{
    int n;
    int h;

    if (que->count == 0)
        return;
    n = sfpts_SearchPtsQue(que, pos, base, size);
    if (n == -1)
        return;
    h = que->head + n;
    if (h >= que->cap)
        h -= que->cap;
    que->head = h;
    que->count -= n;
    *out = que->buf[h];
}
