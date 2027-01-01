/* cygnus-2.96 matched TU. */

#include "godhand/Sfd.h"

__attribute__((section(".text.sfmpv_CalcDistance")))
int sfmpv_CalcDistance(SfdRbSpan *r, Sint8 *p)
{
    int d;
    if (p >= r->ptr0 && p < r->ptr0 + r->len0) {
        d = p - r->ptr0;
    } else if (p >= r->ptr1 && p < r->ptr1 + r->len1) {
        d = (p - r->ptr1) + r->len0;
    } else {
        d = 0;
    }
    return d;
}
