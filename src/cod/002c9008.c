/* ee-2.9-991111 matched TU. */
#include "godhand/cRecordIndex.h"

__attribute__((section(".text.func_002C9008")))
cRecordEntry *func_002C9008(cRecordIndex *self, int i)
{
    cRecordEntry *base;
    int m;
    unsigned int n;

    base = self->table;
    if (base == 0) return 0;
    m = self->limit;
    if (m == 0) return 0;
    if (m < i) return 0;
    n = self->count;
    if (n == 0) return 0;
    if ((unsigned int)i < n) {
        return &base[self->index[i]];
    }
    return 0;
}
