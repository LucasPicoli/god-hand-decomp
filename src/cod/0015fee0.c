/* sn-2.95.3-136 matched TU. */
#include "godhand/cSubScr.h"
#include "godhand/cMessage.h"

__attribute__((section(".text.HideModelMgr_ClearHiddenModelList")))
void HideModelMgr_ClearHiddenModelList(int *list) {
    int i;

    for (i = 31; i >= 0; i--) {
        list[i] = 0;
    }
}

__attribute__((section(".text.func_0015FEE0")))
void func_0015FEE0(cSubScr *t) {
    int v = -1;
    int i;

    for (i = 8; i >= 0; i--) {
        t->stack[i] = v;
    }
    t->depth = 0;
}

__attribute__((section(".text.func_002AEDC0")))
int func_002AEDC0(cMessage *self, unsigned char key) {
    cMessageWin *n;
    int count;

    count = 0;
    for (n = self->head; n != 0; n = n->next) {
        if (n->channel == key) {
            count++;
        }
    }
    return count;
}
