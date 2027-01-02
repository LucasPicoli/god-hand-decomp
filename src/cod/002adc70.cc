/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C with the macros of cVec.h, 185 instructions for 184. */
extern "C" {
#include "godhand/capVu0.h"
#include "godhand/libm.h"
#include "godhand/lineGeom.h"
#include "godhand/springMesh.h"
}
#include "godhand/cVecOps.h"

extern "C" {

/* Adds node and its way out to self->hits. The helper is our guess. */
static __inline__ void SpringMesh_addHit(SpringMesh *self, SpringNode *node, cVec *push)
{
    self->hits[self->hitNum].node = node;
    cVec_copy3(&self->hits[self->hitNum].push, push);
    self->hitNum++;
}

/* Lists in self->hits both points of every spring with unk14 set that comes within radius of the
 * line from pos to height above it. The way out points from the line to the spring and is as long
 * as the spring is inside radius. Does nothing when the list is full, and leaves a spring out when
 * there is no room for two more. */
__attribute__((section(".text.func_002ADC70")))
void func_002ADC70(SpringMesh *self, cVec *pos, float radius, float height)
{
    if (self->hitNum >= SPRINGMESH_HIT_MAX) {
        return;
    }
    SpringLink *link = self->links;

    for (int i = 0; i < self->linkNum; i++, link++) {
        if (link->unk14 == 0) {
            continue;
        }
        cVecOp onLink;
        cVecOp onLine;
        /* In its own block: top and push share a place on the stack (0x2ADD2C, 0x2ADD68). Without
         * the block, 183 for 184 instructions. */
        {
            cVecOp top = *pos + cVecOp(0.0f, height, 0.0f);

            func_00136640(&link->a->pos, &link->b->pos, pos, &top, &onLink, &onLine);
        }
        cVecOp push = onLink - onLine;
        float lenSq = capVu0LengthSq(&push);

        if (lenSq < radius * radius && self->hitNum + 1 < SPRINGMESH_HIT_MAX) {
            push = cVec_unit(push) * (radius - sqrtf(lenSq));
            SpringMesh_addHit(self, link->a, &push);
            SpringMesh_addHit(self, link->b, &push);
        }
    }
}

}
