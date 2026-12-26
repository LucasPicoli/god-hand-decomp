/* SN ProDG ee-gcc 2.95.3 matched TU. */

#include "godhand/cNode.h"
#include "godhand/vu0.h"

__attribute__((section(".text.CopyVec16From20_B62E0")))
cVec *CopyVec16From20_B62E0(cVec *out, cNode *self)
{
    VU0_LQC2(4, &self->scale, 0);
    VU0_SQC2(4, out, 0);
    return out;
}
