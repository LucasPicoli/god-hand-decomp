/* sn-2.95.3-136 matched TU. */
extern "C" {
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/springMesh.h"
#include "godhand/vecInline.h"
#include "godhand/vu0.h"

}

static inline void SpringLink_setStiffness(SpringLink *l, const float &v)
{
    l->stiffness = v;
}

static inline void SpringLink_setDamping(SpringLink *l, const float &v)
{
    l->damping = v;
}

/* Set up self's points and springs from the two lists (springMesh.h). */
__attribute__((section(".text.func_002AD2B8")))
void func_002AD2B8(SpringMesh *self, unsigned int weightSum, SpringNodeDef *nodeDefs,
                   int nodeCount, SpringLinkDef *linkDefs, int linkCount, float totalMass)
{
    CVEC_TEMPS;
    int i;
    int x;
    int y;

    /* totalMass becomes the mass per unit of weight: with a second local, 32 words differ (of
     * 181) */
    totalMass = totalMass / weightSum;
    for (int k = 0; k < nodeCount; k++) {
        SpringNode *n = SpringMesh_node(self, nodeDefs->col, nodeDefs->row);

        n->mass = nodeDefs->weight * totalMass;
        n->invMass = 1.0f / n->mass;
        /* if/else: storing the comparison is 179 for 181 instructions */
        if (nodeDefs->pinned == 1) {
            n->pinned = 1;
        } else {
            n->pinned = 0;
        }
        nodeDefs++;
    }
    for (y = 0; y <= self->rows; y++) {
        for (x = 0; x <= self->cols; x++) {
            SpringNode *n = SpringMesh_node(self, x, y);

            n->invMass = 1.0f / n->mass;
            vec3_set(&n->vel.x, 0.0f, 0.0f, 0.0f);
            vec3_set(&n->accel.x, 0.0f, 0.0f, 0.0f);
            vec3_set(&n->force.x, 0.0f, 0.0f, 0.0f);
        }
    }
    for (i = 0; i < linkCount; i++) {
        self->links[i].a = SpringMesh_node(self, linkDefs[i].col0, linkDefs[i].row0);
        self->links[i].b = SpringMesh_node(self, linkDefs[i].col1, linkDefs[i].row1);
        SpringLink_setStiffness(&self->links[i], D_003C2390);
        SpringLink_setDamping(&self->links[i], D_003C2394);
        self->links[i].unk14 = linkDefs[i].unk4 == 1;
        CVEC_SUB(&self->links[i].a->pos, &self->links[i].b->pos);
        self->links[i].rest = capVu0Length(&ret_.x);
    }
}
