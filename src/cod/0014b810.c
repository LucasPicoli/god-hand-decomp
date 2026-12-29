/* sn-2.95.3-136 matched TU. */
#include "godhand/cModel.h"
#include "godhand/drawQueue.h"

extern int D_007476B0;

/* Link the draw packet start..end into the draw queue, or start alone when
 * end is 0. A per-node model picks kind and priority by the mesh node's flags:
 * sorted nodes go in as kind 2 at priority id, others as kind 1 at 0xD. Any
 * other model uses its drawKind and id. Retail repeats this block in
 * func_0014B9A0 and cModel_queuePacket. Inline: written out in func_0014B810 with
 * start and end locals, the calls merge (57 for 66 instructions). */
static __inline__ void cModel_queueNodePacket(cModel *self, unsigned int flags, int id,
                                              char *start, char *end)
{
    if (self->drawKind == CMODEL_KIND_PER_NODE) {
        if (flags & CMODEL_NODE_SORTED) {
            if (end == 0) func_0031A600(D_00754C80, 2, id, start);
            else func_0031A650(D_00754C80, 2, id, start, end);
        } else {
            if (end == 0) func_0031A600(D_00754C80, 1, 0xD, start);
            else func_0031A650(D_00754C80, 1, 0xD, start, end);
        }
    } else {
        if (end == 0) func_0031A600(D_00754C80, self->drawKind, self->id, start);
        else func_0031A650(D_00754C80, self->drawKind, self->id, start, end);
    }
}

/* Queue the mesh node's draw packet (0xA0 bytes) for this frame's parity; id
 * is the priority when the node is sorted on a per-node model. */
__attribute__((section(".text.func_0014B810")))
void func_0014B810(cModel *self, cModelNode *node, short id)
{
    /* The packet is read for both arguments: from one start local the calls merge (56 for 66). */
    cModel_queueNodePacket(self, node->dispFlags, id, node->packet[D_007476B0 & 1],
                           node->packet[D_007476B0 & 1] + 0xA0);
}
