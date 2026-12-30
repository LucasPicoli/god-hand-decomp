/* sn-2.95.3-136: add a queued stage mesh pair to a model (0x31D2F8). */

#include "godhand/cModel.h"
#include "godhand/cModelSetup.h"
#include "godhand/stageSet.h"

__attribute__((section(".text.func_0031D2F8")))
void func_0031D2F8(cModel *model, int idx)
{
    cBox box;
    cModelNode *node;
    cScrHeader *data;
    int b;

    /* the cast: func_0031D2B8 stores the mesh data's address as an int */
    data = (cScrHeader *)D_007558A8[idx].a;
    b = D_007558A8[idx].b;
    if (data == 0) {
        return;
    }
    if (b == 0) {
        return;
    }
    node = GetActiveState_149310();
    cBoundingBox(&box);
    cModelNode_setupAlloc(node, data, b, 0x1001000, 1, &box, 0);
    func_001485A0(node, data, b, 0x1001000, 1, &box, model->unk288);
    cModel_addMesh(model, node, &box);
    cBoundingBox__dtor(&box, 2);
}
