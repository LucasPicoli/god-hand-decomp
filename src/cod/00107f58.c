/* sn-2.95.3-136 matched TU. */

#include "godhand/pl00.h"
#include "godhand/cHeatSys.h"
#include "godhand/player.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cModelSetup.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageManage.h"
#include "godhand/cCoreSave.h"
#include "godhand/motion.h"
#include "godhand/cIDManager.h"
#include "godhand/cVec.h"

/* Set bit 30 of the node's tag word; node is 0 when the model has no mesh of that name. The two
 * helpers and their names are our guess. With the bit passed as a parameter: 725 for 726
 * instructions. */
static __inline__ void setTag(cModelNode *node)
{
    if (node != 0) {
        node->tag |= 0x40000000;
    }
}

static __inline__ void setLeftHandTags(pl00 *self)
{
    setTag(self->meshLh[0]);
    setTag(self->meshLh[1]);
    setTag(self->meshLh[2]);
    setTag(self->meshLh[3]);
}

/* Player setup: the costume's model and texture, the jacket object (dropped if its setup fails),
 * the collision and damage volumes (the four damage spheres only if the take is made), the
 * vitality from the save capped at its max, the costume's meshes, the starting state and, if the
 * save says so, the paper. power is 1.0, or 1.2 to 2.4 in steps of 0.2 in areas 2 to 8.
 * Returns 1. */
__attribute__((section(".text.func_00107F58")))
int func_00107F58(pl00 *self)
{
    void *script;
    void *tex;
    int kind;
    cGameObj *jacket;
    cParts *part;
    int vital;
    cModelNode *node;
    cVec ofs;
    cVec vec;
    cVec noTurn;
    cVec size;

    cPlBase_Initialize(self);
    script = SearchData(self->base.pack, D_0041B808, 0);
    tex = SearchData(self->base.pack, D_0041B810, 0);
    kind = 0;
    if (tex == 0) {
        tex = SearchData(self->base.pack, D_0041B818, 0);
        kind = 1;
        if (tex == 0) {
            tex = SearchData(self->base.pack, D_0041B820, 0);
            kind = 0;
        }
    }
    /* casts: pl00 starts with its model; the pack entries are untyped */
    cModel_setupModel((cModel *)self, (cModelScript *)script, (char *)tex, 0, kind);
    D_007474A0.playerObj = self;
    self->base.texFlags |= 0x8000000;
    jacket = CreateObj(0x101, 0xFFFF);
    self->jacket = jacket;
    if (jacket != 0) {
        /* cast: the vtable adjusts the object's address */
        if (cGameObj_vt(jacket)->initial((char *)jacket + cGameObj_vt(jacket)->initialDelta)) {
            pl01__SetParent(self->jacket, &self->base, 0x11);
        } else {
            self->jacket = 0;
        }
    }
    cParts_setRotationOrder(self, 4);
    /* cast: pl00 starts with a cObjBase */
    cObjBase_KageInit((struct cObjBase *)self, self->shadowWork[0], D_003C3F68);
    /* (int *)&ofs, a cast: retail stores each childAt part count in ofs's slot, sp+0 (0x1080AC,
     * 0x1081EC); with a function-level int: 717 for 726, with one inside an inline helper: 719 */
    part = cGameObj_childAt(&self->base, (int *)&ofs, 0x1B);
    if (part != 0) {
        part->partFlags |= CPARTS_NO_BLEND;
        part->partFlags |= CPARTS_NO_MIRROR_ROT;
    }
    part = cGameObj_childAt(&self->base, (int *)&ofs, 0x1C);
    if (part != 0) {
        part->partFlags |= CPARTS_NO_BLEND;
        part->partFlags |= CPARTS_NO_MIRROR_ROT2;
    }
    cCollisionSolidManage_CreateUnit(&D_00462FC0, &self->base, 5, 0.2f);
    cVec_set4(&vec, 0.0f, 0.5f, 0.0f, 1.0f);
    /* casts here and below: the model's matrix is a float array */
    cCollisionSolidManage_CreateSphere(&D_00462FC0, &self->base,
                                       (const struct cMatrix *)self->base.mtx, &vec, 0.5f);
    self->base.hpMax = cCoreSave_getVitalMax(&D_00569B70);
    vital = cCoreSave_getVital(&D_00569B70);
    if (vital >= self->base.hpMax) {
        self->base.hp = self->base.hpMax;
    } else {
        self->base.hp = vital;
    }
    self->damage = cDamageManage_CreateDamageTake(&D_00574380, &self->base, 0);
    if (self->damage != 0) {
        /* (cDamageUnit *): the take's volumes are those of the cDamageUnit it starts with.
         * (const struct cMatrix *): mtx is declared as 16 floats. */
        part = cGameObj_childAt(&self->base, (int *)&ofs, 1);
        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        self->unk67C[0] = cDamageUnit_AddDamageCollSphere(
            (cDamageUnit *)self->damage, (const struct cMatrix *)part->mtx, &ofs, 0.25f);
        part = cGameObj_childAt(&self->base, (int *)&ofs, 3);
        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        self->unk67C[1] = cDamageUnit_AddDamageCollSphere(
            (cDamageUnit *)self->damage, (const struct cMatrix *)part->mtx, &ofs, 0.25f);
        part = cGameObj_childAt(&self->base, (int *)&ofs, 0x13);
        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        self->unk67C[2] = cDamageUnit_AddDamageCollSphere(
            (cDamageUnit *)self->damage, (const struct cMatrix *)part->mtx, &ofs, 0.25f);
        part = cGameObj_childAt(&self->base, (int *)&ofs, 0x17);
        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        self->unk67C[3] = cDamageUnit_AddDamageCollSphere(
            (cDamageUnit *)self->damage, (const struct cMatrix *)part->mtx, &ofs, 0.25f);
    }
    self->hit[0].u.give = cDamageManage_CreateDamageGive(&D_00574380, 0, &self->base);
    cVec_set4(&ofs, 0.0f, 0.5f, 0.0f, 1.0f);
    cVec_set4(&noTurn, 0.0f, 0.0f, 0.0f, 1.0f);
    self->hit[0].node = cDamageUnit_AddDamageCollCylinder(
        self->hit[0].u.unit, (const struct cMatrix *)self->base.mtx, &ofs, &noTurn, 1.0f, 1.0f);
    cDamageUnit_SetDamageCollActive(self->hit[0].u.unit, 0);
    self->hit[1].u.give = cDamageManage_CreateDamageGive(&D_00574380, 0, &self->base);
    cVec_set4(&ofs, 0.0f, 1.3f, 0.2f, 1.0f);
    cVec_set4(&vec, 1.5707964f, 0.0f, 0.0f, 1.0f);
    self->hit[1].node = cDamageUnit_AddDamageCollCylinder(
        self->hit[1].u.unit, (const struct cMatrix *)self->base.mtx, &ofs, &vec, 0.5f, 0.2f);
    cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 0);
    self->hit[2].u.give = cDamageManage_CreateDamageGive(&D_00574380, 0, &self->base);
    cVec_set4(&ofs, 0.0f, 0.8f, 0.2f, 1.0f);
    cVec_set4(&vec, 1.5707964f, 0.0f, 0.0f, 1.0f);
    self->hit[2].node = cDamageUnit_AddDamageCollCylinder(
        self->hit[2].u.unit, (const struct cMatrix *)self->base.mtx, &ofs, &vec, 0.5f, 0.2f);
    cDamageUnit_SetDamageCollActive(self->hit[2].u.unit, 0);
    self->hit[3].u.give = cDamageManage_CreateDamageGive(&D_00574380, 0, &self->base);
    cVec_set4(&ofs, 0.0f, 1.0f, -0.2f, 1.0f);
    cVec_set4(&vec, -1.5707964f, 0.0f, 0.0f, 1.0f);
    self->hit[3].node = cDamageUnit_AddDamageCollCylinder(
        self->hit[3].u.unit, (const struct cMatrix *)self->base.mtx, &ofs, &vec, 5.0f, 0.3f);
    cDamageUnit_SetDamageCollActive(self->hit[3].u.unit, 0);
    self->hit[4].u.give = cDamageManage_CreateDamageGive(&D_00574380, 0, &self->base);
    cVec_set4(&ofs, 0.0f, 1.3f, 0.0f, 1.0f);
    cVec_set4(&vec, 0.0f, 0.0f, 0.0f, 1.0f);
    cVec_set4(&size, 1.0f, 0.5f, 1.0f, 1.0f);
    self->hit[4].node = func_001FD9D8(self->hit[4].u.unit,
                                      (const struct cMatrix *)self->base.mtx, &ofs, &vec, &size);
    cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 0);
    self->meshGh = 0;
    /* casts to cModel * below: pl00 starts with its model */
    switch (cCoreSave_getCostumeNo(&D_00569B70)) {
    case 0:
    default:
        self->meshGh = cModel_getMeshPtr_14B730((cModel *)self, D_0041B828);
        break;
    case 1:
    case 3:
    case 5:
    case 7:
        self->meshGh = cModel_getMeshPtr_14B730((cModel *)self, D_0041B828);
        if (self->meshGh != 0) {
            self->meshGh->dispFlags |= CMODEL_NODE_HIDE;
            self->meshGh = 0;
        }
        break;
    }
    self->meshGha = cModel_getMeshPtr_14B730((cModel *)self, D_0041B830);
    self->meshRh[0] = cModel_getMeshPtr_14B730((cModel *)self, D_0041B838);
    self->meshRh[1] = cModel_getMeshPtr_14B730((cModel *)self, D_0041B840);
    self->meshRh[2] = cModel_getMeshPtr_14B730((cModel *)self, D_0041B848);
    self->meshRh[3] = cModel_getMeshPtr_14B730((cModel *)self, D_0041B850);
    self->meshLh[0] = cModel_getMeshPtr_14B730((cModel *)self, D_0041B858);
    self->meshLh[1] = cModel_getMeshPtr_14B730((cModel *)self, D_0041B860);
    self->meshLh[2] = cModel_getMeshPtr_14B730((cModel *)self, D_0041B868);
    self->meshLh[3] = cModel_getMeshPtr_14B730((cModel *)self, D_0041B870);
    /* node: retail copies each mesh found into $a0 before testing it (0x108718, 0x10883C); with
     * the lookups nested in setTag and cModelNode_hide, 8 words differ (of 726) */
    switch (cCoreSave_getCostumeNo(&D_00569B70)) {
    case 0:
    default:
        node = cModel_getMeshPtr_14B730((cModel *)self, D_0041B878);
        setTag(node);
        setLeftHandTags(self);
        break;
    case 2:
        node = cModel_getMeshPtr_14B730((cModel *)self, D_0041B880);
        setTag(node);
        setLeftHandTags(self);
        break;
    case 1:
    case 3:
        break;
    case 4:
    case 6:
        node = cModel_getMeshPtr_14B730((cModel *)self, D_0041B888);
        setTag(node);
        setLeftHandTags(self);
        node = cModel_getMeshPtr_14B730((cModel *)self, D_0041B890);
        cModelNode_hide(node);
        break;
    case 5:
    case 7:
        node = cModel_getMeshPtr_14B730((cModel *)self, D_0041B890);
        cModelNode_hide(node);
        node = cModel_getMeshPtr_14B730((cModel *)self, D_0041B898);
        cModelNode_hide(node);
        break;
    }
    self->unk15F4 |= 0x20;
    self->unk5DC = self->base.speedRate;
    self->unk1604 = 0.02f;
    self->unk1608 = 0.0f;
    self->comboSlot = 0;
    self->comboSet = 0;
    self->unk5F2 = 0;
    self->unk161C = 0;
    self->unk1620 = 0;
    self->unk5FC = 0;
    self->held = 0;
    self->unk644 = 0;
    self->base.mode = 0;
    self->base.phase = 0;
    self->base.step = 0;
    self->base.stepArg = 0;
    func_002A8578(self, COBJ_PACK_ENTRY(&self->base, 0x28), COBJ_PACK_ENTRY(&self->base, 0x28), 0,
                  self->unk1608, 0, 0);
    moveMotion(self);
    cModel_calcParts((cModel *)self);
    IK_InverseKinematics(self->base.ik, self);
    cModel_calcWorldParts((cModel *)self);
    cHeatSys_SetHeatMode(&D_005CB000, 0);
    self->unk5E8 = 0x72;
    self->unk5EC = 0x72;
    cVec_copy3(&self->base.posA, self->base.pos);
    cVec_copy3(&self->unk630, &self->base.posA);
    if (cCoreSave_ckPaper(&D_00569B70)) {
        pl00_setPaper(self);
    }
    self->power = 1.0f;
    switch (gameWork_roomArea(&D_007474A0)) {
    case 1:
        break;
    case 2:
        self->power = 1.2f;
        break;
    case 3:
        self->power = 1.4f;
        break;
    case 4:
        self->power = 1.6f;
        break;
    case 5:
        self->power = 1.8f;
        break;
    case 6:
        self->power = 2.0f;
        break;
    case 7:
        self->power = 2.2f;
        break;
    case 8:
        self->power = 2.4f;
        break;
    }
    self->clothCarry.x = 0.0f;
    self->clothCarry.y = 0.0f;
    self->clothCarry.z = 0.0f;
    self->clothPush = 0.0f;
    self->unk690 = 0;
    return 1;
}
