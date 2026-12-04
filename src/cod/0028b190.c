/* sn-2.95.3-136 matched TU. */
#include "godhand/cEma6.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cModel.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/globals.h"

extern void cModel_calcParts(cModel *self);
extern void IK_InverseKinematics(void *ik, void *self);
extern void cModel_calcWorldParts(cModel *self);
extern void cParts_setRotationOrder(char *arg0, int arg1);
extern void cObjBase_KageInit(cObjBase *self, char *work, void *shadowData);
extern cModelNode *cModel_getMeshPtr_14B730(cModel *self, char *name);
extern void pl01__SetParent(void *a0, void *a1, int a2);
extern void func_00283BE8(char *p, char *q, int idx);
extern void cEm53_SetParent(char *p, char *q, int idx);
extern void cEm57_SetParent(char *p, char *q, int idx);
extern unsigned char D_00747A50[];
extern char D_00448F38[];               /* "RH_00" */
extern char D_00448F40[];               /* "RH_01" */
extern char D_00448F48[];               /* "RH_02" */
extern char D_00448F50[];               /* "RH_03" */
extern char D_00448F58[];               /* "LH_00" */
extern char D_00448F60[];               /* "LH_01" */
extern char D_00448F68[];               /* "LH_02" */
extern char D_00448F70[];               /* "LH_03" */
extern char D_00448F78[];               /* "HD_00" */
extern char D_00448F80[];               /* "head_mip" */
extern char D_00448F90[];               /* "HD_01" */
extern char D_00448F98[];               /* "body" */
extern char D_00448FA0[];               /* "eyeP" */
extern char D_00448FA8[];               /* "eyeP_mip" */
extern char D_00448FB8[];               /* "eyeP2" */
extern char D_00448FC0[];               /* "visor" */
extern char D_00448FC8[];               /* "visor_mip" */
extern char D_00448FD8[];               /* "visor_cut" */
extern char D_00448FE8[];               /* "MOHI_01" */
extern char D_00448FF0[];               /* "ben_01" */
extern char D_00448FF8[];               /* "ben_00" */
extern char D_00449000[];               /* "ben_mip" */
extern char D_00449008[];               /* "z_hana" */

/* Sets up an enemy from its room entry: copies the entry, loads the model,
 * sets the model scale for the enemy number, starts the appearance's
 * motion, looks up and hides the meshes, creates the weapons and the child
 * objects some enemies carry. setData.flags bit 0x100 puts weapon kind 0x37F
 * in weapon[2]; bit 0x200 hands kind 0x369 to func_0028D138. Enemy 0x21C's
 * scale depends on D_00747A50[1] == 8. Returns 0 if the model can't be
 * loaded. */
__attribute__((section(".text.func_0028B190")))
int func_0028B190(cEma6 *self, SET_EM_DATA *data, void *arg)
{
    SET_EM_DATA_copy(&self->setData, data);
    /* The room entry's number is also the enemy number. */
    self->base.emNo = data->seBank;
    if (func_0028C400(self) == 0) {
        return 0;
    }
    func_0028EBF0(&self->base, data, arg);
    self->base.unk531 = 0;
    func_0028CED8(self);
    func_0028CDD0((char *)self);
    self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.04f;
    switch (self->base.emNo) {
    case 0x220: case 0x221: case 0x222:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.2f;
        break;
    case 0x223:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.0f;
        break;
    case 0x250: case 0x251:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.2f;
        break;
    case 0x260:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 2.0f;
        break;
    case 0x264:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.5f;
        break;
    case 0x265:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.5f;
        break;
    case 0x26A:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 20.0f;
        break;
    case 0x23B:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.15f;
        break;
    case 0x205: case 0x206: case 0x207: case 0x209: case 0x20A: case 0x20C:
    case 0x20D: case 0x20F: case 0x211: case 0x21F: case 0x224: case 0x245:
    case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.0f;
        break;
    case 0x247:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.15f;
        break;
    case 0x241:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.08f;
        break;
    case 0x210: case 0x226:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.25f;
        break;
    case 0x21C:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.02f;
        if (D_00747A50[1] == 8) {
            self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.15f;
        }
        break;
    case 0x208: case 0x20B:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.0f;
        break;
    case 0x275: case 0x276:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.3f;
        break;
    case 0x204: case 0x227: case 0x228: case 0x229: case 0x22A: case 0x22B:
    case 0x23A: case 0x243: case 0x244: case 0x24B:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.2f;
        break;
    case 0x22C: case 0x22D: case 0x22E: case 0x22F:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.15f;
        break;
    case 0x24A:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.2f;
        break;
    case 0x249: case 0x24E:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.15f;
        break;
    case 0x225: case 0x24D:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.2f;
        break;
    case 0x278: case 0x279:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.2f;
        break;
    case 0x20E:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.0f;
        break;
    case 0x218: case 0x246:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.2f;
        break;
    case 0x256:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.1f;
        /* fallthrough: retail stores the same scale again */
    case 0x213: case 0x214: case 0x215: case 0x217: case 0x24F: case 0x252:
        self->base.scale.x = self->base.scale.y = self->base.scale.z = 1.1f;
        break;
    }
    switch (self->setData.appPattern) {
    case 0:
    default:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x80), 0, 0, 0.0f, 0, 0);
        break;
    case 1:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x84), 0, 0, 0.0f, 0, 0);
        break;
    case 2:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x88), 0, 0, 0.0f, 0, 0);
        break;
    case 3:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x8C), 0, 0, 0.0f, 0, 0);
        break;
    case 4:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x90), 0, 0, 0.0f, 0, 0);
        break;
    case 5:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x94), 0, 0, 0.0f, 0, 0);
        break;
    case 6:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x98), 0, 0, 0.0f, 0, 0);
        break;
    case 7:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x9C), 0, 0, 0.0f, 0, 0);
        break;
    case 8:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xA0), 0, 0, 0.0f, 0, 0);
        break;
    case 9:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xA4), 0, 0, 0.0f, 0, 0);
        break;
    case 10:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xA8), 0, 0, 0.0f, 0, 0);
        break;
    case 11:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xAC), 0, 0, 0.0f, 0, 0);
        break;
    case 12:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xB0), 0, 0, 0.0f, 0, 0);
        break;
    case 13:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xB4), 0, 0, 0.0f, 0, 0);
        break;
    case 14:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xB8), 0, 0, 0.0f, 0, 0);
        break;
    case 15:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xBC), 0, 0, 0.0f, 0, 0);
        break;
    case 16:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xC0), 0, 0, 0.0f, 0, 0);
        break;
    case 17:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xC4), 0, 0, 0.0f, 0, 0);
        break;
    case 18:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xC8), 0, 0, 0.0f, 0, 0);
        break;
    case 19:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xCC), 0, 0, 0.0f, 0, 0);
        break;
    case 20:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xD0), 0, 0, 0.0f, 0, 0);
        break;
    case 21:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xD4), 0, 0, 0.0f, 0, 0);
        break;
    case 22:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xD8), 0, 0, 0.0f, 0, 0);
        break;
    case 23:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xDC), 0, 0, 0.0f, 0, 0);
        break;
    case 24:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xE0), 0, 0, 0.0f, 0, 0);
        break;
    case 25:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xE4), 0, 0, 0.0f, 0, 0);
        break;
    case 26:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xE8), 0, 0, 0.0f, 0, 0);
        break;
    }
    moveMotion(self);
    cModel_calcParts((cModel *)self);
    IK_InverseKinematics(self->base.ik, self);
    cModel_calcWorldParts((cModel *)self);
    cParts_setRotationOrder((char *)self, 4);
    cObjBase_KageInit((cObjBase *)self, self->shadow, D_003C3F68);

    self->mesh[0] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F38);
    self->mesh[1] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F40);
    self->mesh[2] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F48);
    self->mesh[3] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F50);
    self->mesh[4] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F58);
    self->mesh[5] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F60);
    self->mesh[6] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F68);
    self->mesh[7] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F70);
    cModelNode_hide(self->mesh[0]);
    cModelNode_hide(self->mesh[2]);
    cModelNode_hide(self->mesh[3]);
    cModelNode_hide(self->mesh[4]);
    cModelNode_hide(self->mesh[6]);
    cModelNode_hide(self->mesh[7]);
    self->mesh[8] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F78);
    self->mesh[9] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F80);
    self->mesh[10] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F90);
    cModelNode_hide(self->mesh[10]);
    self->mesh[12] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F98);
    switch (self->base.emNo) {
    case 0x22B:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FA0));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FA8));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FB8));
        break;
    case 0x204:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FB8));
        break;
    case 0x24A:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FC0));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FC8));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FD8));
        break;
    case 0x240:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FD8));
        break;
    case 0x201: case 0x228:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FE8));
        break;
    case 0x242:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FF0));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FF8));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00449000));
        break;
    case 0x243: case 0x244:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FF0));
        break;
    case 0x256:
        /* retail's table runs to this enemy, which hides no meshes */
        break;
    }
    self->mesh[13] = cModel_getMeshPtr_14B730((cModel *)self, D_00449008);
    cModelNode_hide(self->mesh[13]);

    self->weapon[0] = 0;
    self->weapon[1] = 0;
    self->weapon[2] = 0;
    self->weapon[3] = 0;
    switch (self->base.emNo) {
    case 0x205: case 0x207: case 0x224:
        self->weapon[0] = (cOmWeapon *)func_0028D048((char *)self, 0x365);
        cOmBase_attachWeaponGrip((cOmBase *)self, self->weapon[0], 0);
        self->weapon[1] = (cOmWeapon *)func_0028D048((char *)self, 0x365);
        cOmBase_attachWeaponGrip((cOmBase *)self, self->weapon[1], 1);
        break;
    case 0x225: case 0x24D:
        self->weapon[0] = (cOmWeapon *)func_0028D048((char *)self, 0x37D);
        cOmBase_attachWeaponGrip((cOmBase *)self, self->weapon[0], 0);
        self->weapon[1] = (cOmWeapon *)func_0028D048((char *)self, 0x37D);
        cOmBase_attachWeaponGrip((cOmBase *)self, self->weapon[1], 1);
        break;
    case 0x208:
        self->weapon[2] = (cOmWeapon *)func_0028D048((char *)self, 0x367);
        cOmWeapon_loadEffectParamsByType(self, self->weapon[2], 0);
        break;
    case 0x21E:
        self->weapon[2] = (cOmWeapon *)func_0028D048((char *)self, 0x36C);
        cOmWeapon_loadEffectParamsByType(self, self->weapon[2], 2);
        break;
    case 0x22F:
        self->weapon[2] = (cOmWeapon *)func_0028D048((char *)self, 0x370);
        cOmWeapon_loadEffectParamsByType(self, self->weapon[2], 2);
        break;
    case 0x217:
        self->weapon[3] = (cOmWeapon *)func_0028D048((char *)self, 0x36F);
        cOmWeapon_loadEffectParamsByType(self, self->weapon[3], 5);
        if (self->weapon[3] != 0) {
            Obj1D00_ClearState_7(&self->weapon[3]->base);
        }
        break;
    case 0x213:
        self->weapon[3] = (cOmWeapon *)func_0028D048((char *)self, 0x37A);
        cOmWeapon_loadEffectParamsByType(self, self->weapon[3], 5);
        if (self->weapon[3] != 0) {
            Obj1D00_ClearState_7(&self->weapon[3]->base);
        }
        break;
    }
    if (self->setData.flags & 0x100) {
        self->weapon[2] = (cOmWeapon *)func_0028D048((char *)self, 0x37F);
        cOmWeapon_loadEffectParamsByType(self, self->weapon[2], 10);
    }
    self->weapon[4] = 0;
    if (self->setData.flags & 0x200) {
        func_0028D138((cEm00 *)self, (cOmWeapon *)func_0028D048((char *)self, 0x369), 0x369);
    }

    self->child[3] = 0;
    if (self->base.emNo == 0x2FF) {
        self->child[3] = CreateObj(0x101, 0xFFFF);
        if (self->child[3] != 0) {
            if (cGameObj_vt(self->child[3])->initial((char *)self->child[3] + cGameObj_vt(self->child[3])->initialDelta)) {
                pl01__SetParent(self->child[3], &self->base, 0x11);
                self->child[3]->actorGroup &= ~COBJ_GROUP_PLAYER;
                self->child[3]->actorGroup |= COBJ_GROUP_2;
            } else {
                self->child[3] = 0;
            }
        }
    }
    self->child[0] = 0;
    if (self->base.emNo == 0x279) {
        self->child[0] = CreateObj(0x27A, 0xFFFF);
        if (self->child[0] != 0) {
            if (cGameObj_vt(self->child[0])->initial((char *)self->child[0] + cGameObj_vt(self->child[0])->initialDelta)) {
                func_00283BE8((char *)self->child[0], (char *)self, 2);
            } else {
                self->child[0] = 0;
            }
        }
    }
    self->child[1] = 0;
    if (self->base.emNo == 0x252) {
        self->child[1] = CreateObj(0x253, 0xFFFF);
        if (self->child[1] != 0) {
            if (cGameObj_vt(self->child[1])->initial((char *)self->child[1] + cGameObj_vt(self->child[1])->initialDelta)) {
                cEm53_SetParent((char *)self->child[1], (char *)self, 2);
            } else {
                self->child[1] = 0;
            }
        }
    }
    self->child[2] = 0;
    if (self->base.emNo == 0x256) {
        if (self->base.actorId == 0x258) {
            self->child[2] = CreateObj(0x259, 0xFFFF);
        } else {
            self->child[2] = CreateObj(0x257, 0xFFFF);
        }
        if (self->child[2] != 0) {
            if (cGameObj_vt(self->child[2])->initial((char *)self->child[2] + cGameObj_vt(self->child[2])->initialDelta)) {
                cEm57_SetParent((char *)self->child[2], (char *)self, 0x11);
            } else {
                self->child[2] = 0;
            }
        }
    }
    return 1;
}
