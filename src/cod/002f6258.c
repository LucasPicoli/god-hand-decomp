#include "godhand/cNode.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/cObjBaseFn.h"

__attribute__((section(".text.func_002F6258")))
void *func_002F6258(void *out, void *node, void *add)
{
    cVec pos;
    cVec ret_;
    cVec tmp_;
    cVec *t_;

    pos = func_002B6310(node);
    t_ = &tmp_;
    CVEC_COPY(tmp_, &pos);
    CVEC_ADD_TO(tmp_, add);
    CVEC_COPY(ret_, t_);
    cNode_setLocalTranslation(node, &ret_);
    tmp_ = StoreVecFromFieldB0_2B6160(node);
    cNode_setLocalTranslation(node, &pos);
    VU0_LQC2_SQC2_MEM(4, out, t_);
    return out;
}

void BlockOwner_dtor(char *self, void *arg);
