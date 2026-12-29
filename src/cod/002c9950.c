/* sn-2.95.3-136 */
/* func_002C9950: cocktail-sort the list's order indices by the key of the item each one selects (sn-2.95.3-136) */

#include "godhand/cRecordIndex.h"

/* The sort key of the i-th listed record; (short): retail compares it signed (lh). */
#define SORT_KEY(self, i) ((short)(self)->table[(self)->index[i]].unk14)

__attribute__((section(".text.func_002C9950")))
void func_002C9950(cRecordIndex *self)
{
    unsigned int i;
    int swapped;
    signed char t;

    if (self->table == 0 || self->limit == 0)
        return;
    do {
        swapped = 0;
        for (i = 0; i < self->limit - 1; i++) {
            if (SORT_KEY(self, i) > SORT_KEY(self, i + 1)) {
                t = self->index[i];
                self->index[i] = self->index[i + 1];
                swapped = 1;
                self->index[i + 1] = t;
            }
        }
        if (!swapped)
            break;
        for (; i >= 2; i--) {
            if (SORT_KEY(self, i) < SORT_KEY(self, i - 1)) {
                t = self->index[i];
                self->index[i] = self->index[i - 1];
                swapped = 1;
                self->index[i - 1] = t;
            }
        }
    } while (swapped);
}
