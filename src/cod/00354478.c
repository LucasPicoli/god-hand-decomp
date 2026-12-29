/* cygnus-2.96: find the next MPEG delimiter in the stream's ring, advance past the bytes before it,
 * and count them as data when any of the first three is nonzero. */
#include "godhand/sftim.h"

extern int SFBUF_RingGetRead(SftimHn *hn, int ch, SfdRbSpan *r);
extern void sfmpv_RingAddRead(SftimHn *hn, int n);

__attribute__((section(".text.sfmpv_GoDdelim")))
int sfmpv_GoDdelim(SftimHn *hn, int unused, int mask)
{
    SfdRbSpan r;
    int found;
    char *p;
    int n;
    int i;
    int nz;
    char *q;

    if (SFBUF_RingGetRead(hn, hn->mpv.ch, &r) != 0)
        return 0;
    if (r.len0 == 0)
        return 0;
    p = sfmpv_SearchDelim(&r, mask, &found);
    if (p == 0) {
        n = r.len0 + r.len1 - 3;
        if (n < 0)
            n = 0;
    } else if (p >= r.ptr0 && p < r.ptr0 + r.len0) {
        n = p - r.ptr0;
    } else if (p >= r.ptr1 && p < r.ptr1 + r.len1) {
        n = p - r.ptr1 + r.len0;
    } else {
        n = 0;
    }
    sfmpv_RingAddRead(hn, n);
    nz = 0;
    for (i = 0; i < (n < 4 ? n : 3); i++) {
        if (i < r.len0)
            q = r.ptr0 + i;
        else
            q = r.ptr1 + (i - r.len0);
        if (*(signed char *)q != 0) {
            nz = 1;
            break;
        }
    }
    if (nz)
        hn->skipped += n;
    hn->rtotSj += n;
    return n;
}
