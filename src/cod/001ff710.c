/* sn-2.95.3-136 matched TU. */
#include "godhand/cDataManager.h"

__attribute__((section(".text.func_001FF710")))
int func_001FF710(cDataSlot *slot, int kind) {
    int empty = 0;
    int found = 0;
    unsigned int i = 0;
    int *p = slot->refKind;
    do {
        int v = *p;
        if (v == kind) {
            *p = CDATA_REF_NONE;
            found = 1;
        } else if (v == CDATA_REF_NONE) {
            empty++;
        }
        i++;
        p++;
    } while (i < CDATA_SLOT_REF_NUM);
    if (empty == CDATA_SLOT_REF_NUM - 1 && found != 0) {
        return 1;
    }
    return 0;
}
