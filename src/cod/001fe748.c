/* sn-2.95.3-136 matched TU. */
#include "godhand/cDataManager.h"

/* Step every slot's state, last to first. For each one that is then idle and lists CDATA_REF_FFFE,
 * that entry is emptied and the slot's kind is taken out of the refKind list of every slot holding
 * data; a slot whose last entry that was has its use count cleared and is reset. */
__attribute__((section(".text.func_001FE748")))
void func_001FE748(cDataManager *self)
{
    int i;
    int j;
    int kind;

    for (i = self->slotNum; --i != -1;) {
        func_001FF110(&self->slot[i]);
        if (func_001FF6E0(&self->slot[i], CDATA_REF_FFFE) != 0 &&
            self->slot[i].state == SLOT_STATE_IDLE) {
            kind = self->slot[i].kind;
            func_001FF710(&self->slot[i], CDATA_REF_FFFE);
            for (j = self->slotNum; --j != -1;) {
                if (func_001FF0D8(&self->slot[j]) != 0 &&
                    func_001FF6E0(&self->slot[j], kind) != 0 &&
                    func_001FF710(&self->slot[j], kind) != 0) {
                    self->slot[j].useCount = 0;
                    ResetSlotState_1FF2E0(&self->slot[j], 0);
                }
            }
        }
    }
}
