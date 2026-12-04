/* sn-2.95.3-136 matched TU. */
#include "godhand/cEma2.h"
#include "godhand/cEm00.h"
#include "godhand/cDamageManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cModel.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/vecInline.h"
#include "godhand/globals.h"

/* The address of record off of the enemy's data pack, as a motion or its sequence. */
#define EMA2_MOTION(self, off)  ((char *)EM_RES_REC(EM_RES(&(self)->base), off))
#define EMA2_SEQ(self, off)     ((SEQ_DATA_HEADER_1 *)EM_RES_REC(EM_RES(&(self)->base), off))

extern int setMotionInfo(cObjBase *self, char *motion, SEQ_DATA_HEADER_1 *seqData, unsigned int blendLen,
                         float step, float start, int flags);
extern void cModel_calcParts(cModel *self);
extern void IK_InverseKinematics(void *ik, void *self);
extern void cModel_calcWorldParts(cModel *self);
extern void cParts_setRotationOrder(char *arg0, int arg1);
extern void cObjBase_KageInit(cObjBase *self, char *work, void *shadowData);
extern cModelNode *cModel_getMeshPtr_14B730(cModel *self, char *name);
extern int irand(void);
extern unsigned char D_00747A50[];
extern char D_00448A08[];               /* "z_mask00" */
extern char D_00448A18[];               /* "z_mask01" */
extern char D_00448A28[];               /* "RH_00" */
extern char D_00448A30[];               /* "RH_01" */
extern char D_00448A38[];               /* "RH_02" */
extern char D_00448A40[];               /* "RH_03" */
extern char D_00448A48[];               /* "LH_00" */
extern char D_00448A50[];               /* "LH_01" */
extern char D_00448A58[];               /* "LH_02" */
extern char D_00448A60[];               /* "LH_03" */

/* Sets up the enemy from its room entry: copies the entry, sets the hit
 * points D_00747A50[1] picks (500 to 1200), starts the motion the entry's
 * appearance picks
 * (appearance 9 also gets a weapon in its hand), builds the damage spheres
 * and the solid collision, looks up the hand meshes and rolls the item it
 * drops. Appearance 8 sets hp to 200 and hides z_mask00/z_mask01;
 * appearance 14, or setData.flags bit 0x10000000, sets flags bit 0x40. It
 * hides all eight hand meshes, then shows RH_00 and LH_00 again, and sets
 * unk15B4..unk15C0 and unk1604. Returns 0 if the model can't be loaded. */
__attribute__((section(".text.func_00284AF8")))
int func_00284AF8(cEma2 *self, SET_EM_DATA *data, void *arg)
{
    /* held's first word also takes cOmBase_childAt's dead count, retail's sw
     * at sp+0 (0x28525C), the slot the sphere's offset then fills; a
     * separate int count is 4 instructions short (732 for 736). */
    cVec held __attribute__((aligned(16)));
    cVec ofs __attribute__((aligned(16)));
    cOmBase *child;
    unsigned int roll;

    SET_EM_DATA_copy(&self->setData, data);
    /* The room entry's number is also the enemy number. */
    self->base.emNo = data->seBank;
    if (func_00288DA8(self) == 0) {
        return 0;
    }
    func_0028EBF0(&self->base, data, arg);
    self->base.unk531 = 0;
    self->weapon = 0;
    {
        int hp;
        switch (D_00747A50[1]) {
        case 1:
        default:
            hp = 500;
            break;
        case 2:
            hp = 600;
            break;
        case 3:
            hp = 700;
            break;
        case 4:
            hp = 800;
            break;
        case 5:
            hp = 900;
            break;
        case 6:
            hp = 1000;
            break;
        case 7:
            hp = 1100;
            break;
        case 8:
            hp = 1200;
            break;
        }
        /* The hp clamp of 0028a2e8.c, which folds away here (retail has two
         * plain stores, 0x284C1C/0x284C24); the two plain stores are one instruction short (735 for 736). */
        self->base.hpMax = hp;
        if (hp >= self->base.hpMax) {
            self->base.hp = self->base.hpMax;
        } else {
            self->base.hp = hp;
        }
    }
    switch (self->setData.appPattern) {
    case 0:
    default:
        self->base.mode = 0;
        self->base.phase = 2;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x28), EMA2_SEQ(self, 0x2C), 0, 1.0f, 0.0f, 0);
        break;
    case 1:
        self->base.mode = 0;
        self->base.phase = 3;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0xC0), EMA2_SEQ(self, 0xC4), 0, 1.0f, 0.0f, 0);
        break;
    case 2:
        self->base.mode = 0;
        self->base.phase = 3;
        self->base.step = 0;
        self->base.stepArg = 1;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0xC8), EMA2_SEQ(self, 0xCC), 0, 1.0f, 0.0f, 0);
        break;
    case 3:
        self->base.mode = 0;
        self->base.phase = 3;
        self->base.step = 0;
        self->base.stepArg = 2;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0xD0), EMA2_SEQ(self, 0xD4), 0, 1.0f, 0.0f, 0);
        break;
    case 4:
        self->base.mode = 0;
        self->base.phase = 3;
        self->base.step = 0;
        self->base.stepArg = 3;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0xD8), EMA2_SEQ(self, 0xDC), 0, 1.0f, 0.0f, 0);
        break;
    case 5:
        self->base.mode = 0;
        self->base.phase = 2;
        self->base.step = 0;
        self->base.stepArg = 1;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x28), EMA2_SEQ(self, 0x2C), 0, 1.0f, 0.0f, 0);
        break;
    case 6:
        self->base.mode = 0;
        self->base.phase = 5;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x110), EMA2_SEQ(self, 0x114), 0, 1.0f, 0.0f, 0);
        break;
    case 7:
        self->base.mode = 0;
        self->base.phase = 6;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x120), EMA2_SEQ(self, 0x124), 0, 1.0f, 0.0f, 0);
        break;
    case 8:
        self->base.hpMax = 200;
        self->base.hp = 200;
        self->base.mode = 0;
        self->base.phase = 7;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x140), EMA2_SEQ(self, 0x144), 0, 0.0f, 0.0f, 0);
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448A08));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448A18));
        break;
    case 9:
        self->timer = 30.0f;
        self->timer2 = 30.0f;
        self->base.mode = 0;
        self->base.phase = 8;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x168), EMA2_SEQ(self, 0x16C), 0, 0.0f, 0.0f, 0);
        self->weapon = CreateObj(0x3B1, 0xFFFF);
        if (self->weapon != 0) {
            CVEC_ZERO(held);
            CVEC_ZERO(ofs);
            cGameObj_vt(self->weapon)->initial((char *)self->weapon + cGameObj_vt(self->weapon)->initialDelta);
            cVec_copy3(self->weapon->pos, self->base.pos);
            cVec_copy3(&self->weapon->posA, self->base.pos);
            vec3_set(&self->weapon->rot.x, 0.0f, 0.0f, 0.0f);
            held.x = -0.1f;
            held.y = 0.05f;
            held.z = 0.0f;
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.6f;
            cOmWeapon_setParent((cOmWeapon *)self->weapon, &self->base, 2, &held, &ofs);
        }
        SetEffect(1, 2, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
        break;
    case 10:
        self->base.mode = 0;
        self->base.phase = 3;
        self->base.step = 0;
        self->base.stepArg = 4;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x148), EMA2_SEQ(self, 0x14C), 0, 0.0f, 0.0f, 0);
        break;
    case 11:
        self->base.mode = 0;
        self->base.phase = 9;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x168), EMA2_SEQ(self, 0x16C), 0, 0.0f, 0.0f, 0);
        break;
    case 12:
        self->base.mode = 0;
        self->base.phase = 10;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x180), EMA2_SEQ(self, 0x184), 0, 0.0f, 0.0f, 0);
        break;
    case 13:
        self->base.mode = 0;
        self->base.phase = 1;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x140), EMA2_SEQ(self, 0x144), 0, 0.0f, 0.0f, 0);
        break;
    case 14:
        self->base.mode = 0;
        self->base.phase = 11;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x140), EMA2_SEQ(self, 0x144), 0, 0.0f, 0.0f, 0);
        self->flags |= 0x40;   /* unnamed bit, see cEma2.h */
        break;
    case 15:
        self->base.mode = 0;
        self->base.phase = 12;
        self->base.step = 0;
        self->base.stepArg = 0;
        setMotionInfo((cObjBase *)self, EMA2_MOTION(self, 0x140), EMA2_SEQ(self, 0x144), 0, 0.0f, 0.0f, 0);
        break;
    }
    moveMotion(self);
    cModel_calcParts((cModel *)self);
    IK_InverseKinematics(self->base.ik, self);
    cModel_calcWorldParts((cModel *)self);
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    cVec_copy3(&self->escPos, self->base.pos);
    cParts_setRotationOrder((char *)self, 4);
    cObjBase_KageInit((cObjBase *)self, self->shadow, D_003C3F68);
    self->damageTake = cDamageManage_CreateDamageTake(&D_00574380, &self->base, 1);

    /* Four damage spheres, each centred on a joint of the model. */
    child = cOmBase_childAt((cOmBase *)self, (int *)&held, 1);
    held.x = 0.0f;
    held.y = 0.0f;
    held.z = 0.0f;
    held.w = 1.0f;
    self->hitSphere[0] = cDamageUnit_AddDamageCollSphere((cDamageUnit *)self->damageTake, (const struct cMatrix *)child->mtx, &held, 0.25f);
    child = cOmBase_childAt((cOmBase *)self, (int *)&held, 3);
    held.x = 0.0f;
    held.y = 0.0f;
    held.z = 0.0f;
    held.w = 1.0f;
    self->hitSphere[1] = cDamageUnit_AddDamageCollSphere((cDamageUnit *)self->damageTake, (const struct cMatrix *)child->mtx, &held, 0.25f);
    child = cOmBase_childAt((cOmBase *)self, (int *)&held, 0x13);
    held.x = 0.0f;
    held.y = 0.0f;
    held.z = 0.0f;
    held.w = 1.0f;
    self->hitSphere[2] = cDamageUnit_AddDamageCollSphere((cDamageUnit *)self->damageTake, (const struct cMatrix *)child->mtx, &held, 0.25f);
    child = cOmBase_childAt((cOmBase *)self, (int *)&held, 0x17);
    held.x = 0.0f;
    held.y = 0.0f;
    held.z = 0.0f;
    held.w = 1.0f;
    self->hitSphere[3] = cDamageUnit_AddDamageCollSphere((cDamageUnit *)self->damageTake, (const struct cMatrix *)child->mtx, &held, 0.25f);

    cCollisionSolidManage_CreateUnit(&D_00462FC0, &self->base, 5, 0.2f);
    held.x = 0.0f;
    held.y = 0.5f;
    held.z = 0.0f;
    held.w = 1.0f;
    cCollisionSolidManage_CreateSphere(&D_00462FC0, &self->base, (const struct cMatrix *)self->base.mtx, &held, 0.5f);

    self->unk15B4 = 0.02f;
    self->unk15B8 = 0.0f;
    self->unk15BC = fRand0_1() * 90.0f + 90.0f;
    self->mesh[0] = cModel_getMeshPtr_14B730((cModel *)self, D_00448A28);
    self->mesh[1] = cModel_getMeshPtr_14B730((cModel *)self, D_00448A30);
    self->mesh[2] = cModel_getMeshPtr_14B730((cModel *)self, D_00448A38);
    self->mesh[3] = cModel_getMeshPtr_14B730((cModel *)self, D_00448A40);
    self->mesh[4] = cModel_getMeshPtr_14B730((cModel *)self, D_00448A48);
    self->mesh[5] = cModel_getMeshPtr_14B730((cModel *)self, D_00448A50);
    self->mesh[6] = cModel_getMeshPtr_14B730((cModel *)self, D_00448A58);
    self->mesh[7] = cModel_getMeshPtr_14B730((cModel *)self, D_00448A60);
    cModelNode_hide(self->mesh[0]);
    cModelNode_hide(self->mesh[1]);
    cModelNode_hide(self->mesh[2]);
    cModelNode_hide(self->mesh[3]);
    cModelNode_hide(self->mesh[4]);
    cModelNode_hide(self->mesh[5]);
    cModelNode_hide(self->mesh[6]);
    cModelNode_hide(self->mesh[7]);
    cModelNode_show(self->mesh[0]);
    cModelNode_show(self->mesh[4]);
    self->unk1604 = 1;
    roll = irand() & 0xF;
    self->base.dropItem = 0x3C1;
    if (roll >= 7) self->base.dropItem = 0x3C8;
    if (roll >= 13) self->base.dropItem = 0x3D1;
    if (roll >= 15) self->base.dropItem = 0x3D0;
    if ((irand() & 7) == 0) self->base.dropItem = 0x3D8;
    if (self->setData.flags & 0x10000000)
        self->flags |= 0x40;   /* unnamed bit, see cEma2.h */
    self->unk15C0 = 150.0f;
    return 1;
}
