/* ee-2.9-991111 matched TU. */
#include "godhand/cDataManager.h"

__attribute__((section(".text.func_00389D70")))
void *func_00389D70(void *a0, void (*a1)()) {
    a1(*(int*)a0);
    return a0;
}

__attribute__((section(".text.func_0038A448")))
void *func_0038A448(void *a0, void (*a1)()) {
    a1(*(int*)a0);
    return a0;
}

__attribute__((section(".text.func_001FF6E0")))
int func_001FF6E0(cDataSlot *slot, int kind) {
    int *p = slot->refKind;
    unsigned int i = 0;
    do {
        if (*p == kind) {
            return 1;
        }
        i++;
        p++;
    } while (i < CDATA_SLOT_REF_NUM);
    return 0;
}
