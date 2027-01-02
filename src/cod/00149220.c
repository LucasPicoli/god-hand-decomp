/* sn-2.95.3-136 matched TU. */
#include "godhand/cModel.h"
#include "godhand/fpu.h"
#include "godhand/lineGeom.h"

/* Scrolls the node's uv by its mesh's speed times rate and keeps only the fraction of each; does
 * nothing for a node tagged as not scrolling. */
__attribute__((section(".text.func_00149220")))
void func_00149220(cModelNode *node, float rate)
{
    float du;
    float dv;

    if (!(node->tag & CMODEL_NODE_TAG_NO_UV)) {
        du = F16toF32(node->info->uvSpeedU) * rate;
        dv = F16toF32(node->info->uvSpeedV) * rate;
        node->uvScroll[0] += du;
        node->uvScroll[1] += dv;
        node->uvScroll[0] -= fpu_trunc(node->uvScroll[0]);
        node->uvScroll[1] -= fpu_trunc(node->uvScroll[1]);
    }
}
