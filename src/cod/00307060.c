/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"

/* Walk the effect memory pool's free list, which is in address order, and join each node to the
 * next one when its blocks end where the next one's begin. After a join it starts over. */
__attribute__((section(".text.func_00307060")))
void func_00307060(espMemPool *self)
{
    espMemNode *node = &self->head;
    espMemNode *next;
    char *base;

    if (node->next != 0) {
        do {
            next = node->next;
            base = node->base;
            if (base + node->size * sizeof(cVec) == next->base) {
                node->size += next->size;
                /* Our guess: the joined node gets its base again. The compiler drops a store of
                 * what is there already, but until then the base is in use, and retail keeps it
                 * in a register of its own (0x30708C) and puts the sum in another (0x307098). */
                node->base = base;
                if (next->next != 0) {
                    next->next->prev = next->prev;
                }
                node->next = next->next;
                func_00306FC0((char *)self, next);  /* (char *): as espSys.h declares it */
                node = &self->head;
            }
            node = node->next;
        } while (node != 0 && node->next != 0);
    }
}
