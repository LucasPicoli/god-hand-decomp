/* sn-2.95.3-136 matched TU. */

#include "godhand/cRecordIndex.h"
#include "godhand/gameWork.h"

extern void func_002C9950(void *self);
extern void ClearStructFields_2C8EB0(void *self);
extern void *memcpy(void *dst, const void *src, unsigned int n);

/* Load the skill table from the system data file: the table whose offset the
 * file's header keeps at 0x14, or the one at 0x18 when debugFlags has 0x800 or
 * the language isn't 0. When the table's 12-byte head is "SLD" (0x444C53),
 * keep the head, point table at the records after it, copy the first record's
 * halfword at 0x18 to 0x14 when unk08 is 1, rebuild the index in
 * mode 0, sort it and return 1. With no table or another tag, clear the index
 * and return 0. */
__attribute__((section(".text.func_002C8EF8")))
int func_002C8EF8(cRecordIndex *self)
{
    GameWork *g;
    char *base;
    char *p;
    cRecordEntry *q;
    unsigned int i;

    g = &D_007474A0;
    base = g->sysData;

    /* the file's header words at 0x14 and 0x18 are offsets from its start */
    p = (char *)(*(int *)(base + 0x14) + (int)base);
    if ((g->debugFlags & 0x800) || g->language != 0) {
        p = (char *)(*(int *)(base + 0x18) + (int)base);
    }

    if (p != 0) {
        memcpy(&self->unk04, p, 12);
        if (self->unk04 == 0x444C53) {
            if (self->unk08 == 1) {
                /* the records follow the table's 12-byte head */
                q = (cRecordEntry *)(p + 0xC);
                self->table = q;
                /* retail copies the first record's halfword only (q never moves) */
                for (i = 0; i < self->count; i++) {
                    q->unk14 = q->unk18;
                }
            } else {
                /* the records follow the table's 12-byte head */
                self->table = (cRecordEntry *)(p + 0xC);
            }
            func_002C90A0(self, 0);
            func_002C9950(self);
            return 1;
        }
    }

    ClearStructFields_2C8EB0(self);
    return 0;
}
