#include "godhand/espSys.h"

/* Add a reference to pool slot index. Returns the new count, or -1 when the slot is empty. */
__attribute__((section(".text.func_00306ED8")))
int func_00306ED8(espMemPool *self, int index)
{
    espMemNode *entry;

    if (index >= ESP_MEM_NODE_NUM || (entry = self->slots[index]) == 0) {
        return -1;
    }
    return ++entry->refs;
}
