/* cygnus-2.96 matched TU. */
#include "godhand/sfpts.h"

/* Append *item to the ring queue. -1 when the queue was already full; *full is 1 when it is full on
 * return, else 0. */
__attribute__((section(".text.sfpts_WritePtsQueSub")))
int sfpts_WritePtsQueSub(SfptsQue *que, const SfptsItem *item, int *full)
{
    int t;

    if (que->count == que->cap) {
        *full = 1;
        return -1;
    }
    t = que->tail;
    que->buf[t] = *item;
    que->tail = (t + 1 < que->cap) ? t + 1 : t + 1 - que->cap;
    if (++que->count >= que->cap)
        *full = 1;
    else
        *full = 0;
    return 0;
}
