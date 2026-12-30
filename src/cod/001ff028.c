/* sn-2.95.3-136 matched TU. */
#include "godhand/cDataManager.h"

__attribute__((section(".text.cDataHolder_systemInit")))
void cDataHolder_systemInit(cDataSlot *slot) {
    int i;
    int v;

    slot->state = 0;
    slot->useCount = 0;
    slot->result = -1;
    slot->data = 0;
    slot->flags = 0;
    slot->handle = 0;
    slot->kind = 0xFFFF;
    slot->refKind[0] = CDATA_REF_NONE;
    slot->refKind[1] = CDATA_REF_NONE;
    slot->refKind[2] = CDATA_REF_NONE;
    slot->refKind[3] = CDATA_REF_NONE;
    slot->unk18 = 0;

    v = -1;
    for (i = 9; i >= 0; i--) {
        slot->seHandle[i] = v;
    }

    slot->arg = 0;
}
