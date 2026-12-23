/* sn-2.95.3-136 matched TU. */
#include "godhand/cNode.h"

extern void StoreVecFromFieldB0_2B6160(void *dst, void *self);
extern void func_002B6230(void *self, void *v);

__attribute__((section(".text.func_002B5D58")))
void func_002B5D58(void *arg, void *parent) {
    cVec a;
    cVec b;
    cVec c;
    cNode *self = arg;
    cNode *to = parent;
    cNode *p;

    if (parent == 0) {
        func_002B6080(&a, self);
        func_002B60D0(&b, self);
        StoreVecFromFieldB0_2B6160(&c, self);
        func_002B5EC0(arg);
        self->parent = 0;
        cNode_setLocalScale(self, &a);
        func_002B6230(self, &b);
        cNode_setLocalTranslation(self, &c);
    } else if (func_002B5E50(self) == 0) {
        self->parent = to;
        if (to->child == 0) {
            to->child = self;
        } else {
            p = to->child;
            while (p->next != 0) {
                p = p->next;
            }
            self->prev = p;
            p->next = self;
        }
    }
}
