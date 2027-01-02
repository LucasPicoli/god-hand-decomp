/* sn-2.95.3-136 matched TU. */
/* C++ for the named return value. As C, 26 for 20 instructions. */
extern "C" {
#include "godhand/cNode.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cVec.h"
#include "godhand/objField.h"

/* Returns the node's world position by value, its world matrix brought up to date first: the vector
 * is built at $sp, copied to the address in $a0 and that address returned (0x2B6190 to 0x2B6198),
 * as a class with a copy constructor is returned. The header's cVec is a plain struct, for the C
 * files, so ret names the return value instead (a g++ extension); with return pos it is 26
 * instructions for 20. */
__attribute__((section(".text.StoreVecFromFieldB0_2B6160")))
cVec StoreVecFromFieldB0_2B6160(void *self) return ret;
{
    /* cast: the prototype takes any record that starts with a cNode. */
    cNode *node = (cNode *)self;
    cVec pos;

    VU0_SQC2_VF0_MEM(&pos, 0);
    cNode_updateWorldMatrix(node);
    /* (float *): cNode holds its matrices as bytes. */
    ForwardVec3At30_147C60(&pos, (float *)node->matWorld);
    CVEC_STORE(&ret, pos);
}
}
