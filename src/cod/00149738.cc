/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, 228 for retail's 230 instructions (cMeshData_isMulti takes its
 * pointer by reference to const). */
/* cModel_setupModel, 0x149738 (sn-2.95.3-136, C++): zeroes the model's position, clears bits
 * 0xE00000 of D_00747A24 and sets drawPrio 1, then builds one mesh node per mesh of a model
 * script, freeing the old meshes and parts before the first. Without a CMODEL_MESH_FAR mesh it
 * sets bit 0x400 of objFlags; it hides the nodes of CMODEL_MESH_HIDDEN meshes. Returns 1; 0
 * without a script, or when a step fails (then one of those three bits is set). */
extern "C" {
#include "godhand/cModelFn.h"
#include "godhand/cModelSetup.h"
#include "godhand/stageSet.h"
#include "godhand/gameWork.h"
#include "godhand/vecInline.h"
#include "godhand/bitWord.h"

}

/* cMeshInfo_flag (our name): the mesh flags masked. Retail loads the mask before the flags
 * (0x1498EC); with that test written in place, 228 for 230 instructions. The other two mask
 * tests match written in place. */
static inline int cMeshInfo_flag(const cMeshInfo *info, int mask)
{
    return info->flags & mask;
}

/* Build the model's mesh nodes from script; 1 on success, else 0. */
__attribute__((section(".text.cModel_setupModel")))
int cModel_setupModel(cModel *self, cModelScript *script, char *tex, int arg, int kind)
{
    cBox box;
    cModelNode *node;
    cMeshInfo *info;
    cMeshData *data;
    int i;
    cMeshData *d;               /* held: passed to the test directly, 228 for 230 */
    int mode;
    int found;

    /* through a float pointer: with self->pos->x, y and z stored one by one, 232 for 230
     * instructions (the pointer is loaded again for each) */
    vec3_set(&self->pos->x, 0.0f, 0.0f, 0.0f);
    D_00747A24 &= ~0x800000;
    D_00747A24 &= ~0x400000;
    D_00747A24 &= ~0x200000;
    self->drawPrio = 1;
    if (script == 0)
        return 0;
    mode = (kind == 1) ? 0x2000000 : 0;
    /* (char *) and (int): cModel.h has script as char * and texSet as an int */
    self->script = (char *)script;
    /* (int): cModel.h has texSet as an int */
    self->texSet = (int)tex;
    /* the casts in the loop: the script's offsets are ints from the script and from each info;
     * (cModelTexHead *): tex is read as bytes elsewhere */
    if (mode == 0 && tex[0] == 'T' && tex[2] == '3')
        mode = (((cModelTexHead *)tex)->unk0C != 0) ? 0x4000000 : 0x8000000;
    for (i = 0; i < script->meshNum; i++) {

        /* (int): the offsets are from the script and from each info */
        info = (cMeshInfo *)(script->meshOfs[i] + (int)script);
        data = (cMeshData *)(info->dataOfs + (int)info); /* the same */
        if (i == 0) {
            cModel_removeMesh(self);
            func_00149E60(self);
            if (func_00149C20(self, data) == 0) {
                D_00747A24 |= 0x800000;
                return 0;
            }
        }
        /* (cModelNode *): the definition returns the address as an int */
        node = (cModelNode *)GetActiveState_149310();
        if (node == 0) {
            D_00747A24 |= 0x400000;
            return 0;
        }
        cBoundingBox(&box);
        /* (int)tex: the definition takes the texture as an int */
        if (cModelNode_setupAlloc(node, data, (int)tex, mode | 0x1080, arg, &box, self->arena)
            == 0) {
            D_00747A24 |= 0x200000;
            cBoundingBox__dtor(&box, 2);
            return 0;
        }
        node->info = info;
        if (info->alpha != 0) {
            node->dispFlags |= CMODEL_NODE_ALPHA;
            self->texFlags |= 0x20000000;
        }
        if (info->flags & CMODEL_MESH_TO_SPECIAL)
            node->dispFlags |= CMODEL_NODE_SPECIAL;
        node->layer = info->layer;
        if (cMeshInfo_flag(info, CMODEL_MESH_TO_BIT23))
            node->dispFlags |= 0x800000;
        /* CMODEL_MESH_TAG, bit 3, shifted down in 64 bits; tested without t, 1 word differs */
        /* (unsigned long): retail shifts in 64 bits */
        if (TestBitOf(info->flags, 3))
            node->tag |= 0x20000000;
        cModel_addMesh(self, node, &box);
        cBoundingBox__dtor(&box, 2);
    }
    found = 0;
    /* each walk has its own n: with one n for both, 13 words differ */
    for (cModelNode *n = cModel_getMeshPtr(self, 0); n != 0; n = n->next) {
        if (n->info->flags & CMODEL_MESH_FAR) {
            found = 1;
            break;
        }
    }
    if (!found)
        self->objFlags |= 0x400;
    d = cModel_getMeshPtr(self, 0)->data;
    if (!cMeshData_isMulti(d)) {
        if (func_0014C328(self) == 0) {
            D_00747A24 |= 0x200000;
            return 0;
        }
    } else {
        if (func_0014BFE0(self) == 0) {
            D_00747A24 |= 0x200000;
            return 0;
        }
    }
    for (cModelNode *n = cModel_getMeshPtr(self, 0); n != 0; n = n->next) {

        /* CMODEL_MESH_HIDDEN, bit 4, the same way */
        if (TestBitOf(n->info->flags, 4))
            n->dispFlags |= CMODEL_NODE_HIDE;
    }
    return 1;
}
