#include "godhand/heapArena.h"

__attribute__((section(".text.func_002D5790")))
void func_002D5790(char *self)
{
    /* self's record has no type yet: the size at 0x8, the buffer at 0x10 */
    *(void **)(self + 0x10) = _MemoryAlloc(*(unsigned int *)(self + 8), 0x10, &D_00754200);
}
