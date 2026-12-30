/* ee-2.9-990721 matched TU. */
#include "godhand/sideCounter.h"

__attribute__((section(".text.cScrArray_SearchScroll")))
void *cScrArray_SearchScroll(void *a0, long key) {
    void **end = D_00754C38.list.v->end;
    void **p = D_00754C38.list.v->begin;
    void **lim;
    char *s;
    if (p < end) {
        lim = end;
        do {
            s = *p;
            p++;
            if (*(long *)(*(char **)(s + 0x320) + 8) == key) return s;
        } while (p < lim);
    }
    return 0;
}
