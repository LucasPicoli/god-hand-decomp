/* cygnus-2.96 matched TU. */
#include "godhand/Sfd.h"
#include "godhand/MpvHandle.h"
#include "godhand/criStm.h"

/* The last delimiter in the ring's readable runs that mask selects: the run
 * after the wrap, then a start code straddling the wrap, then the run before it. */
__attribute__((section(".text.sfmpv_BsearchDelim")))
Sint8 *sfmpv_BsearchDelim(SfdRbSpan *r, int mask, MpvDelim *found)
{
    char buf[16];
    Sint8 *p;
    int n0, n1, lim, i, d;
    /* Retail copies mask to s5 once (0x351388). Without m: 88 for 89. */
    int m;

    *found = 0;
    m = mask;
    if (r->len1 != 0) {
        p = MPV_BsearchDelim(r->ptr1 + r->len1, r->len1, m);
        if (p != 0) {
            /* (unsigned char *): MPV_CheckDelim reads the start-code bytes. */
            *found = MPV_CheckDelim((unsigned char *)p);
            return p;
        }
        n0 = r->len0;
        if (n0 >= 4)
            n0 = 3;
        n1 = r->len1;
        if (n1 >= 4)
            n1 = 3;
        func_003A5148(buf, r->ptr0 + r->len0 - n0, n0);
        func_003A5148(buf + n0, r->ptr1, n1);
        lim = n0 + n1 - 3;
        for (i = 0; i < lim; i++) {
            /* (unsigned char *): MPV_CheckDelim reads the start-code bytes. */
            d = MPV_CheckDelim((unsigned char *)buf + i);
            if (d & m) {
                p = r->ptr0 + r->len0 - n0 + i;
                *found = d;
                return p;
            }
        }
    }
    p = MPV_BsearchDelim(r->ptr0 + r->len0, r->len0, m);
    /* if (p != 0) { *found = ...; } return p: 2 words differ (0x351474). */
    if (p == 0)
        return p;
    /* (unsigned char *): MPV_CheckDelim reads the start-code bytes. */
    *found = MPV_CheckDelim((unsigned char *)p);
    return p;
}
