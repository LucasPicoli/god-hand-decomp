/* sn-2.95.3-136 matched TU. */
/* func_0031D3D0, 644 bytes: build one stage object (objScroll) from its mesh descriptor. */
#include "godhand/angle.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cModelSetup.h"
#include "godhand/cObjPtrArrayWrapper.h"
#include "godhand/gameWork.h"
#include "godhand/objScroll.h"
#include "godhand/player.h"
#include "godhand/ptrVec.h"
#include "godhand/stageSet.h"
#include "godhand/typeFn.h"

/* dynamic_cast<objScroll *>(obj): the call g++ makes for it (0x31D414 to 0x31D450). With the test
 * and the call in one ?: expression, 15 words differ (of 161). */
static __inline__ objScroll *toObjScroll(cGameObj *obj)
{
    if (obj == 0)
        return 0;
    return __dynamic_cast(obj->vtable[0].pfn, func_00319FC8, 1, CVCALL_THIS(obj, 0), cObj__tf, obj);
}

__attribute__((section(".text.func_0031D3D0")))
void func_0031D3D0(cMeshInfo *set, cScrHeader *mesh, int idx, unsigned char hide)
{
    MeshPair pair;
    cBox box;
    cVec v;
    objScroll *obj;
    cModelNode *node;
    unsigned char layer;
    int hidden;
    int flags;

    obj = toObjScroll(CreateObj(0, 0xFFFF));
    /* Retail stores mesh on the stack and never reads it back (0x31D454); without the store, 160
     * for 161 instructions. That the word is a MeshPair's is our guess. (int): MeshPair has it as
     * an int. */
    pair.a = (int)mesh;
    hidden = hide ? 0x2000000 : 0;      /* picked with movz (0x31D45C) */
    flags = hidden | 0x1000;
    /* read here, as retail does (0x31D468); read where it is stored, 159 for 161 instructions */
    layer = set->layer;
    node = GetActiveState_149310();
    /* a statement of its own: retail ors it in after the call (0x31D474); before it, 7 words
     * differ (of 161) */
    flags |= CMODEL_NODE_BACK;
    cBoundingBox(&box);
    cModelNode_setupAlloc(node, mesh, 0, flags, 1, &box, 0);
    /* (cModel *), here and below: an objScroll starts with cModel's fields */
    cModel_addMesh((cModel *)obj, node, &box);
    node->info = set;
    obj->set = set;
    if (D_007474A0.unk5FC != 0)
        obj->objFlags |= 0x400080;
    /* obj->set, not set: retail reads the pointer back (0x31D4DC); with set, 160 for 161 */
    if (obj->set->flags & 0x400000)
        func_0031D2B8((int)mesh, 0);    /* (int): it queues the address as an int */
    obj->unk2F8 = idx;
    obj->unk2FD = layer;
    obj->objFlags |= 0x400;
    cVec_set4(&v, set->scale[0], set->scale[1], set->scale[2], 1.0f);
    cVec_copy3(&obj->scale, &v);
    cVec_set4(&v, set->rot[0], set->rot[1], set->rot[2], 1.0f);
    cVec_copy3(&obj->rot, &v);
    cVec_set4(&v, set->pos[0], set->pos[1], set->pos[2], 1.0f);
    cVec_copy3(obj->pos, &v);
    Adjust_theta_vec(&obj->rot.x);
    func_0014C328((cModel *)obj);
    /* vtable entry 8 (0x31D5E0) */
    CVCALL_FN(obj, 8, void (*)(void *))(CVCALL_THIS(obj, 8));
    cModel_calcParts((cModel *)obj);
    if (obj->bits[0] & 0x20000000)
        cObjPtrArrayWrapper_pushBack(&D_00754C50, obj);
    cBoundingBox__dtor(&box, 2);
}
