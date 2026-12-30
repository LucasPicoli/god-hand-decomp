/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmManage.h"
#include "godhand/cObj.h"
#include "godhand/ptrVec.h"

/* Releases every listed enemy, then every object of actor id 0x364 in the
 * object list. */
__attribute__((section(".text.cEmManage_ReleaseEmAll")))
void cEmManage_ReleaseEmAll(cEmManage *self) {
    cEmSlot *slot;
    void **p;
    cOmBase *obj;
    slot = self->list.top;
    while (slot != 0) {
        cEmSlot *next = slot->next;
        cEmManage_ReleaseEm(self, slot->em);
        slot = next;
    }
    p = D_00754C58.v->begin;
    while (p != D_00754C58.v->end) {
        obj = *p;
        if (obj->actorId == 0x364) ReleaseObj((cObj *)obj);
        p++;
    }
}
