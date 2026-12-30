/* sn-2.95.3-136 matched TU. */

#include "godhand/criSjIf.h"

__attribute__((section(".text.SJ_SplitChunk")))
void SJ_SplitChunk(SjChunk *a0, int a1, SjChunk *a2, SjChunk *a3){
    int c; int n;
    *a2 = *a0;
    a3->len = a2->len;
    c = a2->len;
    if (a1 < c) { a2->len = a1; c = a1; }
    a3->len -= c;
    if (a3->len == 0) { a3->data = 0; } else {
        n = a2->len; a3->data = a2->data + n;
    }
}
