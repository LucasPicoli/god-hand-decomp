/* sn-2.95.3-136: clear flag bit 4 on every entry listed in the selected index runs. */
#include "godhand/cCollisionScroll.h"

__attribute__((section(".text.func_0012F600")))
void func_0012F600(cCollisionScroll *self, cGridCell *cell, int mask)
{
    unsigned short *base = self->index + cell->first;

    if (mask & 1) {
        unsigned short *q = base;
        unsigned int n = cell->count[0];
        while (n-- != 0)
            self->entries[*q++].flags &= ~COLLSCROLL_ENTRY_TESTED;
    }
    if (mask & 2) {
        unsigned short *q = base + cell->count[0];
        unsigned int n = cell->count[1];
        while (n-- != 0)
            self->entries[*q++].flags &= ~COLLSCROLL_ENTRY_TESTED;
    }
    if (mask & 4) {
        unsigned short *q = base + cell->count[0] + cell->count[1];
        unsigned int n = cell->count[2];
        while (n-- != 0)
            self->entries[*q++].flags &= ~COLLSCROLL_ENTRY_TESTED;
    }
}
