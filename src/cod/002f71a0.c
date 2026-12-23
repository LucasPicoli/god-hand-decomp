#include "godhand/cNode.h"
#include "godhand/vu0.h"

extern void *StoreVecFromFieldB0_2B6160(void *dst, void *node);

__attribute__((section(".text.func_002F71A0")))
void *func_002F71A0(void *out, void *node, void *add)
{
    cVec buf[3];
    cVec *work;

    func_002B6310(buf, node);
    work = &buf[2];
    VU0_LQC2(4, buf, 0);
    VU0_SQC2(4, buf, 0x20);
    VU0_VADD_XYZ_IP(buf, 0x20, add);
    VU0_LQC2(4, work, 0);
    VU0_SQC2(4, buf, 0x10);
    cNode_setLocalTranslation(node, &buf[1]);
    StoreVecFromFieldB0_2B6160(work, node);
    cNode_setLocalTranslation(node, buf);
    VU0_LQC2(4, work, 0);
    VU0_SQC2(4, out, 0);
    return out;
}

void BlockOwner_dtor(char *self, void *arg);
