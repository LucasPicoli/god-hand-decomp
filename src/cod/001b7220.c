/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cModelFn.h"

__attribute__((section(".text.cOmBase_setMeshAlphaFromLayer")))
void cOmBase_setMeshAlphaFromLayer(void *model, int layer, float alpha)
{
    cModelNode *node;

    for (node = cModel_getMeshPtr(model, 0); node != 0; node = node->next) {
        if (node->layer == layer) {
            node->alpha = alpha;
        }
    }
}
