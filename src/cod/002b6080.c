#include "godhand/vu0.h"
#include "godhand/cNode.h"
#include "godhand/mtx.h"

/* func_002B6080 — zero a stack vector, run cNode_updateWorldMatrix(a1), fetch the scale
 * vector of the node's world matrix into the stack buffer, copy it to a0, and
 * return a0.  sn-2.95.3-136. */

extern void cNode_updateWorldMatrix(void *);

__attribute__((section(".text.func_002B6080")))
void *func_002B6080(void *a0, void *a1) {
    unsigned char buf[16] __attribute__((aligned(16)));
    cNode *node = a1;

    VU0_SQC2_VF0(buf, 0);
    cNode_updateWorldMatrix(node);
    /* (float *): cNode keeps its matrices as bytes */
    MtxGetScaleVec(buf, (float *)node->matWorld);
    VU0_LQC2(4, buf, 0);
    VU0_SQC2(4, a0, 0);
    return a0;
}
