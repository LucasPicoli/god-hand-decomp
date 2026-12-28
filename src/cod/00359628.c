/* cygnus-2.96 matched TU. */
#include "godhand/sfpts.h"

/* How far past the oldest item the first one whose range holds pos is, or -1 when none does. base
 * and size are the ring buffer's; a range that runs past its end carries on from base. */
__attribute__((section(".text.sfpts_SearchPtsQue")))
int sfpts_SearchPtsQue(SfptsQue *que, unsigned int pos, unsigned int base, unsigned int size)
{
    unsigned int end = base + size;     /* a local: in place, 6 words differ */
    int cap = que->cap;                 /* a local: read in place, 49 for 50 */
    int h = que->head;
    int i;

    for (i = 0; i < que->count; i++) {
        SfptsItem *it = &que->buf[h];
        unsigned int s = it->addr;
        unsigned int e = s + it->len;

        if (e <= end) {
            if (pos >= s && pos < e)
                return i;
        } else {
            if ((pos >= s && pos < end) || (pos >= base && pos < e - size))
                return i;
        }

        /* retail's two ways to the next index; "++h; if (h >= cap) h -= cap;" is 48 for 50 */
        h = (h + 1 >= cap) ? h + 1 - cap : h + 1;
    }
    return -1;
}
