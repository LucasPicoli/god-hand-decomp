/* sn-2.95.3-136: add a queued stage mesh pair to a model (0x31D2F8). */

#include "godhand/stageSet.h"

__attribute__((section(".text.func_0031D2F8")))
void func_0031D2F8(char *model, int idx)
{
    BoundingBox box;
    char *state;
    int a;
    int b;

    a = D_007558A8[idx].a;
    b = D_007558A8[idx].b;
    if (a == 0) {
        return;
    }
    if (b == 0) {
        return;
    }
    /* (char *): the definition returns the node's address as an int */
    state = (char *)GetActiveState_149310();
    /* (struct cBox *) here and below: a BoundingBox holds the cBox these take */
    cBoundingBox((struct cBox *)&box);
    cModelNode_setupAlloc(state, a, b, 0x1001000, 1, &box, 0);
    func_001485A0(state, a, b, 0x1001000, 1, &box, *(int *)(model + 0x288));
    /* the casts: cModel_addMesh takes the model and the node by type */
    cModel_addMesh((struct cModel *)model, (struct cModelNode *)state, (struct cBox *)&box);
    cBoundingBox__dtor((struct cBox *)&box, 2); /* the same cBox */
}
