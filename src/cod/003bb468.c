/* sn-2.95.3-136 matched TU. */

#include "godhand/fileBrowser.h"

__attribute__((section(".text.func_003BB468")))
BasicString *func_003BB468(BasicString *first, BasicString *last, BasicString *result,
                           int falseType)
{
    BasicString *cur = result;

    for (; first != last; ++first, ++cur) {
        if (cur != 0) {
            char *dat = first->dat;
            /* the header sits right before the characters */
            StdStringRep *r = (StdStringRep *)dat - 1;
            if (r->selfish) {
                dat = func_003BB058(r);
            } else {
                r->ref = r->ref + 1;
            }
            cur->dat = dat;
        }
    }
    return cur;
}
