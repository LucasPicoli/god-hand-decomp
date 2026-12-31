/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cModelFn.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cScenario.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/espSys.h"
#include "godhand/cDataManager.h"
#include "godhand/motion.h"
#include "godhand/cOmWeapon.h"
#include "godhand/rand.h"
#include "godhand/player.h"
#include "godhand/cSnd.h"
#include "godhand/cWorldLight.h"
#include "godhand/DispMgr.h"
#include "godhand/TrackSet.h"
#include "godhand/mtx.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"

/* The room's area byte. A helper taking the block's address: retail forms &D_007474A0
 * and reads 0x5B1 from it (0x2023EC, 0x202A20, 0x206F5C); with ROOM_AREA(D_007474A0.room) at
 * every site, 5878 for 5891 instructions. */
static __inline__ int gameWork_roomArea(GameWork *w)
{
    return ROOM_AREA(w->room);
}

/* The inline helpers below are our guess. Retail puts every case's vector and child count in one
 * slot, sp+0x80 (sw 0x204E60, 0x204E80), as gcc 2.95 does for locals of inline functions. */

/* The world matrix of child idx. */
static __inline__ float *cEm00_childMtx(cEm00 *self, int idx)
{
    /* an array keeps the count's dead store (0x204E60); with an int, 5854 for 5891 instructions */
    int frame[2];

    /* (cGameObj *): cEm00 starts with cGameObj's fields */
    return cGameObj_childAt((cGameObj *)self, frame, idx)->mtx;
}

/* A collision sphere at (x, y, z) from mtx, on mng's unit for self. The manager is a parameter,
 * and the child spheres hold it in a local, as retail takes &D_00462FC0 before the child lookup
 * (0x204E4C, 0x205158); passing &D_00462FC0 there, or no parameter, 98 words differ (of 5891). */
static __inline__ void cEm00_addSolidSphere(cCollisionSolidManage *mng, cEm00 *self,
                                            const float *mtx, float x, float y, float z,
                                            float radius)
{
    cVec ofs;

    cVec_set4(&ofs, x, y, z, 1.0f);
    cCollisionSolidManage_CreateSphere(mng, (cGameObj *)self, (const struct cMatrix *)mtx, &ofs,
                                       radius);
}

/* A sphere on the take at (x, y, z) from mtx, k times scale.z. */
static __inline__ int cEm00_takeSphere(cEm00 *self, const float *mtx, float x, float y, float z,
                                       float k)
{
    cVec ofs;

    cVec_set4(&ofs, x, y, z, 1.0f);
    /* (cDamageUnit *): a take starts with a unit's fields; (const struct cMatrix *): the
     * matrices are stored as float[16] */
    return cDamageUnit_AddDamageCollSphere((cDamageUnit *)self->take, (const struct cMatrix *)mtx,
                                           &ofs, self->scale.z * k);
}

/* The goal of an action: the point (x, y, z) and the angle to face there. */
static __inline__ void cEm00_setGoal(cEm00 *self, float x, float y, float z, float rotY)
{
    self->unk6D0.x = x;
    self->unk6D0.y = y;
    self->unk6D0.z = z;
    self->unk6E0 = rotY;
}

/* Set up a cEm00 enemy from its spawn record: by the enemy number, register its effect data,
 * set its scale and hp, choose the first action and motion from the record's appear pattern,
 * make its collision and damage volumes, its weapons and child objects, and its entry in the
 * HUD. Returns 0 when func_00208268 fails, else 1.
 * Cases with the same body are written apart where retail has a copy for each. */
__attribute__((section(".text.func_002022D0")))
int func_002022D0(cEm00 *self, SET_EM_DATA *data, void *parent)
{
    cEffectParam param;
    int motA;
    int motB;
    float start;

    SET_EM_DATA_copy(&self->setData, data);
    self->emNo = self->setData.seBank;
    cEffectParam_init(&param);
    param.unk70 = 0;
    param.unk72 = 0;
    param.unk74 = 0;
    param.unk78 = 0;
    self->unk186B = gameWork_roomArea(&D_007474A0);
    if ((D_00569B70.data->flags & 0x04000000) || D_003C2F84->extraGame != 0) {
        self->unk186B = D_00586AA4;
    }
    self->unk6EC = 0;
    self->weapon366 = 0;
    self->fx2 = 0;
    self->fx3 = 0;
    self->fx4 = 0;
    self->weapon375 = 0;
    self->fx6 = 0;
    self->weapon369 = 0;
    self->weapon36D = 0;
    self->unk70C = 0;
    self->obj212 = 0;
    self->obj253 = 0;
    self->obj257 = 0;
    self->obj27F = 0;
    self->subA = 0;
    self->unk744 = 0;
    self->sub0 = 0;
    self->sub1 = 0;
    self->sub2 = 0;
    switch (self->actorId) {
    case 0x220:
    case 0x221:
    case 0x222:
        break;
    default:
        switch (self->emNo) {
        case 0x20C:
        case 0x24F:
            espSys_effDataRegist(D_007419A0, 0x64, PACK_DATA(EM_RES(self), 0x1EA8));
            break;
        case 0x214:
        case 0x215:
            espSys_effDataRegist(D_007419A0, 0x6C, PACK_DATA(EM_RES(self), 0x1A94));
            break;
        case 0x223:
            espSys_effDataRegist(D_007419A0, 0x7B, PACK_DATA(EM_RES(self), 0x2D34));
            break;
        case 0x241:
            espSys_effDataRegist(D_007419A0, 0x99, PACK_DATA(EM_RES(self), 0x39FC));
            break;
        case 0x252:
            espSys_effDataRegist(D_007419A0, 0x72, PACK_DATA(EM_RES(self), 0x10A4));
            espSys_effDataRegist(D_007419A0, 0xAA, PACK_DATA(EM_RES(self), 0x24E8));
            break;
        case 0x264:
            espSys_effDataRegist(D_007419A0, 0xAA, PACK_DATA(EM_RES(self), 0x24E8));
            espSys_effDataRegist(D_007419A0, 0xBC, PACK_DATA(EM_RES(self), 0x3268));
            break;
        case 0x265:
            espSys_effDataRegist(D_007419A0, 0xBD, PACK_DATA(EM_RES(self), 0x3720));
            break;
        case 0x250:
        case 0x251:
            espSys_effDataRegist(D_007419A0, 0xA8, PACK_DATA(EM_RES(self), 0x18EC));
            break;
        case 0x260:
            espSys_effDataRegist(D_007419A0, 0xA8, PACK_DATA(EM_RES(self), 0x18EC));
            espSys_effDataRegist(D_007419A0, 0xB8, PACK_DATA(EM_RES(self), 0x3030));
            break;
        case 0x256:
        case 0x27E:
            espSys_effDataRegist(D_007419A0, 0xAE, PACK_DATA(EM_RES(self), 0x258C));
            break;
        case 0x209:
            espSys_effDataRegist(D_007419A0, 0x61, PACK_DATA(EM_RES(self), 0x340C));
            break;
        case 0x21F:
            espSys_effDataRegist(D_007419A0, 0x61, PACK_DATA(EM_RES(self), 0x340C));
            espSys_effDataRegist(D_007419A0, 0x77, PACK_DATA(EM_RES(self), 0x3504));
            break;
        case 0x270:
        case 0x271:
        case 0x272:
        case 0x273:
        case 0x274:
            espSys_effDataRegist(D_007419A0, 0xC8, PACK_DATA(EM_RES(self), 0x2150));
            break;
        case 0x275:
        case 0x276:
            espSys_effDataRegist(D_007419A0, 0xCD, PACK_DATA(EM_RES(self), 0x2270));
            break;
        case 0x208:
        case 0x20B:
            espSys_effDataRegist(D_007419A0, 0x63, PACK_DATA(EM_RES(self), 0x1DB0));
            break;
        case 0x21C:
            espSys_effDataRegist(D_007419A0, 0x63, PACK_DATA(EM_RES(self), 0x1DB0));
            espSys_effDataRegist(D_007419A0, 0x72, PACK_DATA(EM_RES(self), 0x10A4));
            break;
        case EM_NO_WEAPON_HOLDER:
            espSys_effDataRegist(D_007419A0, 0x69, PACK_DATA(EM_RES(self), 0x2448));
            break;
        case 0x20E:
        case 0x213:
        case 0x217:
            espSys_effDataRegist(D_007419A0, 0x6F, PACK_DATA(EM_RES(self), 0x2F10));
            break;
        case 0x26A:
            espSys_effDataRegist(D_007419A0, 0xC2, PACK_DATA(EM_RES(self), 0x3D30));
            break;
        case 0x247:
            espSys_effDataRegist(D_007419A0, 0x9F, PACK_DATA(EM_RES(self), 0x3C34));
            break;
        case 0x218:
        case 0x246:
            espSys_effDataRegist(D_007419A0, 0x9E, PACK_DATA(EM_RES(self), 0x3BF8));
            break;
        case 0x278:
        case 0x279:
            espSys_effDataRegist(D_007419A0, 0xD0, PACK_DATA(EM_RES(self), 0x1FAC));
            espSys_effDataRegist(D_007419A0, 0x9E, PACK_DATA(EM_RES(self), 0x3BF8));
            break;
        case 0x21A:
        case 0x21B:
        case 0x21D:
        case 0x21E:
        case 0x225:
        case 0x22C:
        case 0x22D:
        case 0x22E:
        case 0x22F:
        case 0x248:
        case 0x249:
        case 0x24C:
        case 0x24D:
        case 0x24E:
        case 0x25A:
            espSys_effDataRegist(D_007419A0, 0x72, PACK_DATA(EM_RES(self), 0x10A4));
            break;
        case 0x242:
        case 0x243:
        case 0x244:
            espSys_effDataRegist(D_007419A0, 0x9A, PACK_DATA(EM_RES(self), 0x35C8));
            break;
        }
        break;
    }
    if (func_00208268(self) == 0) {
        return 0;
    }
    /* (cGameObj *): cEm00 starts with cGameObj's fields */
    func_0028EBF0((cGameObj *)self, data, parent);
    cParts_setRotationOrder(self, 4);
    func_00207EE0(self);
    self->unk17D0 = cEmManage_getNextNo(&D_005864F0);
    switch (self->unk17D0 & 7) {
    case 0:
    default:
        self->scale.x = self->scale.y = self->scale.z = 1.04f;
        break;
    case 1:
        self->scale.x = self->scale.y = self->scale.z = 1.07f;
        break;
    case 2:
        self->scale.x = self->scale.y = self->scale.z = 1.06f;
        break;
    case 3:
        self->scale.x = self->scale.y = self->scale.z = 1.1f;
        break;
    case 4:
        self->scale.x = self->scale.y = self->scale.z = 1.08f;
        break;
    case 5:
        self->scale.x = self->scale.y = self->scale.z = 1.1f;
        break;
    case 6:
        self->scale.x = self->scale.y = self->scale.z = 1.05f;
        break;
    case 7:
        self->scale.x = self->scale.y = self->scale.z = 1.09f;
        break;
    }
    if (self->actorId == 0x204) {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
    switch (self->emNo) {
    case EM_NO_TWIN_A:
    case EM_NO_TWIN_B:
    case EM_NO_TWIN_C:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x223:
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        break;
    case 0x250:
    case 0x251:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x260:
        self->scale.x = self->scale.y = self->scale.z = 2.0f;
        break;
    case 0x264:
        self->scale.x = self->scale.y = self->scale.z = 1.5f;
        break;
    case 0x265:
        self->scale.x = self->scale.y = self->scale.z = 1.5f;
        break;
    case 0x26A:
        self->scale.x = self->scale.y = self->scale.z = 20.0f;
        break;
    case 0x23B:
        self->scale.x = self->scale.y = self->scale.z = 1.15f;
        break;
    case 0x205:
    case 0x206:
    case 0x207:
    case 0x209:
    case 0x20A:
    case 0x20C:
    case 0x20D:
    case 0x20F:
    case EM_NO_WEAPON_HOLDER:
    case 0x21F:
    case 0x224:
    case 0x245:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        break;
    case 0x247:
        self->scale.x = self->scale.y = self->scale.z = 1.15f;
        break;
    case 0x241:
        self->scale.x = self->scale.y = self->scale.z = 1.08f;
        break;
    case 0x210:
    case 0x226:
        self->scale.x = self->scale.y = self->scale.z = 1.25f;
        break;
    case 0x21C:
        self->scale.x = self->scale.y = self->scale.z = 1.02f;
        if (gameWork_roomArea(&D_007474A0) == 8) {
            self->scale.x = self->scale.y = self->scale.z = 1.15f;
        }
        break;
    case 0x208:
    case 0x20B:
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        break;
    case 0x275:
    case 0x276:
        self->scale.x = self->scale.y = self->scale.z = 1.3f;
        break;
    case 0x204:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x23A:
    case 0x243:
    case 0x244:
    case 0x24B:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x25B:
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        break;
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x25A:
        self->scale.x = self->scale.y = self->scale.z = 1.15f;
        break;
    case 0x24A:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x249:
    case 0x24E:
        self->scale.x = self->scale.y = self->scale.z = 1.15f;
        break;
    case 0x225:
    case 0x24D:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x278:
    case 0x279:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x20E:
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        break;
    case 0x218:
    case 0x246:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x256:
        /* Retail runs all three stores for 0x256 (0x202B24 to 0x202B74): with a break after the
         * first two, 5882 for 5891 instructions. */
        self->scale.x = self->scale.y = self->scale.z = 1.1f;
        /* fall through */
    case 0x27E:
        self->scale.x = self->scale.y = self->scale.z = 1.05f;
        /* fall through */
    case 0x213:
    case 0x214:
    case 0x215:
    case 0x217:
    case 0x24F:
    case 0x252:
        self->scale.x = self->scale.y = self->scale.z = 1.1f;
        break;
    }
    param.size = self->scale.y;
    func_00271410((char *)self); /* (char *): func_00271410 takes the record as bytes */
    {
        int hp;

        self->unk622 = 0;
        switch (self->emNo) {
        /* listed with default: retail's table starts at 0x200 (addiu -0x200 at 0x202B8C);
         * without the label, 2 words differ (of 5891) */
        case 0x200:
        default:
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x4A;
                break;
            case 2:
                hp = 0x60;
                break;
            case 3:
                hp = 0x76;
                break;
            case 4:
                hp = 0x94;
                break;
            case 5:
                hp = 0xAA;
                break;
            case 6:
                hp = 0xC0;
                break;
            case 7:
                hp = 0xDE;
                break;
            case 8:
                hp = 0xF4;
                break;
            }
            break;
        case 0x227:
        case 0x228:
        case 0x229:
        case 0x22A:
        case 0x22B:
        case 0x22C:
        case 0x22D:
        case 0x22E:
        case 0x22F:
        case 0x23A:
        case 0x243:
        case 0x24A:
        case 0x24B:
            self->slowFlinch = 1;
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x142;
                break;
            case 2:
                hp = 0x184;
                break;
            case 3:
                hp = 0x1C7;
                break;
            case 4:
                hp = 0x220;
                break;
            case 5:
                hp = 0x262;
                break;
            case 6:
                hp = 0x2A5;
                break;
            case 7:
                hp = 0x2FE;
                break;
            case 8:
                hp = 0x340;
                break;
            }
            break;
        case 0x225:
            self->slowFlinch = 1;
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x20A;
                break;
            case 2:
                hp = 0x24C;
                break;
            case 3:
                hp = 0x28F;
                break;
            case 4:
                hp = 0x2E8;
                break;
            case 5:
                hp = 0x32A;
                break;
            case 6:
                hp = 0x36D;
                break;
            case 7:
                hp = 0x3C6;
                break;
            case 8:
                hp = 0x408;
                break;
            }
            break;
        case 0x24D:
            self->slowFlinch = 1;
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x142;
                break;
            case 2:
                hp = 0x184;
                break;
            case 3:
                hp = 0x1C7;
                break;
            case 4:
                hp = 0x220;
                break;
            case 5:
                hp = 0x262;
                break;
            case 6:
                hp = 0x2A5;
                break;
            case 7:
                hp = 0x2FE;
                break;
            case 8:
                hp = 0x340;
                break;
            }
            break;
        case 0x25A:
            self->slowFlinch = 1;
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0xDE;
                break;
            case 2:
                hp = 0x120;
                break;
            case 3:
                hp = 0x163;
                break;
            case 4:
                hp = 0x1BC;
                break;
            case 5:
                hp = 0x1FE;
                break;
            case 6:
                hp = 0x241;
                break;
            case 7:
                hp = 0x29A;
                break;
            case 8:
                hp = 0x2DC;
                break;
            }
            break;
        case 0x25B:
            self->slowFlinch = 1;
            hp = 0xBB8;
            break;
        case 0x204:
        case 0x244:
            self->slowFlinch = 1;
            hp = 0x5DC;
            break;
        case 0x20F:
        case 0x210:
        case 0x226:
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x25;
                break;
            case 2:
                hp = 0x33;
                break;
            case 3:
                hp = 0x42;
                break;
            case 4:
                hp = 0x51;
                break;
            case 5:
                hp = 0x60;
                break;
            case 6:
                hp = 0x6F;
                break;
            case 7:
                hp = 0x7D;
                break;
            case 8:
                hp = 0x8C;
                break;
            }
            break;
        case 0x20A:
        case 0x20D:
        case 0x245:
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x94;
                break;
            case 2:
                hp = 0xC0;
                break;
            case 3:
                hp = 0xEC;
                break;
            case 4:
                hp = 0x128;
                break;
            case 5:
                hp = 0x154;
                break;
            case 6:
                hp = 0x18F;
                break;
            case 7:
                hp = 0x1BC;
                break;
            case 8:
                hp = 0x1E8;
                break;
            }
            break;
        case 0x20C:
        case 0x246:
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x94;
                break;
            case 2:
                hp = 0xC0;
                break;
            case 3:
                hp = 0xEC;
                break;
            case 4:
                hp = 0x128;
                break;
            case 5:
                hp = 0x154;
                break;
            case 6:
                hp = 0x18F;
                break;
            case 7:
                hp = 0x1BC;
                break;
            case 8:
                hp = 0x1E8;
                break;
            }
            self->slowFlinch = 1;
            break;
        case 0x218:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x7D0;
            break;
        case 0x247:
        case 0x24F:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x5DC;
            break;
        case 0x205:
        case 0x207:
        case 0x224:
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x6F;
                break;
            case 2:
                hp = 0x94;
                break;
            case 3:
                hp = 0xB9;
                break;
            case 4:
                hp = 0xDE;
                break;
            case 5:
                hp = 0x103;
                break;
            case 6:
                hp = 0x128;
                break;
            case 7:
                hp = 0x14D;
                break;
            case 8:
                hp = 0x172;
                break;
            }
            break;
        case 0x241:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x3E8;
            break;
        case 0x206:
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x175;
                break;
            case 2:
                hp = 0x1F4;
                break;
            case 3:
                hp = 0x26E;
                break;
            case 4:
                hp = 0x2EB;
                break;
            case 5:
                hp = 0x367;
                break;
            case 6:
                hp = 0x3E4;
                break;
            case 7:
                hp = 0x460;
                break;
            case 8:
                hp = 0x4DD;
                break;
            }
            self->unk622 = 1;
            self->slowFlinch = 1;
            break;
        /* GameFlag_test keeps andi 0x8000 and andi 0x4000 apart (0x202FE8, 0x202FF4); with
         * plain & tests, 5890 for 5891 instructions */
        case 0x250:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x3E8;
            if (gameWork_roomArea(&D_007474A0) == 0) {
                hp = 0xBB8;
            }
            if (GameFlag_test(D_007474A0.flags59C, 0x8000)
                || GameFlag_test(D_007474A0.flags59C, 0x4000)) {
                if (D_007474A0.room == 0x45) {
                    hp = D_00755BC4;
                }
            }
            break;
        case 0x251:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x578;
            if (gameWork_roomArea(&D_007474A0) == 0) {
                hp = 0xCE4;
            }
            break;
        case 0x252:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x76C;
            if (gameWork_roomArea(&D_007474A0) == 0) {
                hp = 0xDAC;
            }
            break;
        case 0x256:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0xFA0;
            if (self->unk186B == 8) {
                hp = 0x1388;
            }
            if (gameWork_roomArea(&D_007474A0) == 0) {
                hp = 0x157C;
            }
            break;
        case 0x27E:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x2EE0;
            break;
        case 0x260:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x9C4;
            if (gameWork_roomArea(&D_007474A0) == 0) {
                hp = 0xDAC;
            }
            break;
        case 0x264:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0xD48;
            if (gameWork_roomArea(&D_007474A0) == 0) {
                hp = 0x1194;
            }
            break;
        case 0x265:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0xFA0;
            if (gameWork_roomArea(&D_007474A0) == 0) {
                hp = 0x11F8;
            }
            break;
        case 0x26A:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x2EE0;
            break;
        case 0x214:
        case 0x215:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x244;
            break;
        case 0x21C:
            if (self->unk186B == 4 || self->unk186B == 8) {
                hp = 0x3E8;
            } else {
                hp = 0x320;
            }
            self->unk622 = 1;
            self->slowFlinch = 1;
            break;
        case 0x208:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x41A;
            if (self->unk186B != 4) {
                hp = 0x320;
            }
            break;
        /* 0x20B stores the two flags the other way round (sb 0x622 before 0x17C1, 0x203164);
         * in the other cases' order, 5886 for 5891 instructions */
        case 0x20B:
            self->slowFlinch = 1;
            self->unk622 = 1;
            hp = 0x4C4;
            if (self->unk186B != 4) {
                hp = 0x320;
            }
            break;
        case EM_NO_TWIN_A:
            self->unk622 = 1;
            self->slowFlinch = 1;
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x14A;
                break;
            case 2:
                hp = 0x172;
                break;
            case 3:
                hp = 0x1A4;
                break;
            case 4:
                hp = 0x1CC;
                break;
            case 5:
                hp = 0x1F4;
                break;
            case 6:
                hp = 0x21C;
                break;
            case 7:
                hp = 0x244;
                break;
            case 8:
                hp = 0x26C;
                break;
            }
            break;
        case EM_NO_TWIN_B:
            self->unk622 = 1;
            self->slowFlinch = 1;
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x17C;
                break;
            case 2:
                hp = 0x1A4;
                break;
            case 3:
                hp = 0x1E0;
                break;
            case 4:
                hp = 0x1FE;
                break;
            case 5:
                hp = 0x226;
                break;
            case 6:
                hp = 0x24E;
                break;
            case 7:
                hp = 0x276;
                break;
            case 8:
                hp = 0x29E;
                break;
            }
            break;
        case EM_NO_TWIN_C:
            self->unk622 = 1;
            self->slowFlinch = 1;
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x1AE;
                break;
            case 2:
                hp = 0x1D6;
                break;
            case 3:
                hp = 0x208;
                break;
            case 4:
                hp = 0x230;
                break;
            case 5:
                hp = 0x258;
                break;
            case 6:
                hp = 0x280;
                break;
            case 7:
                hp = 0x2A8;
                break;
            case 8:
                hp = 0x2D0;
                break;
            }
            break;
        case 0x223:
            self->unk622 = 1;
            self->slowFlinch = 1;
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x258;
                break;
            case 2:
                hp = 0x2BC;
                break;
            case 3:
                hp = 0x320;
                break;
            case 4:
                hp = 0x384;
                break;
            case 5:
                hp = 0x3E8;
                break;
            case 6:
                hp = 0x44C;
                break;
            case 7:
                hp = 0x4B0;
                break;
            case 8:
                hp = 0x514;
                break;
            }
            break;
        case 0x209:
            self->unk622 = 1;
            self->slowFlinch = 1;
            switch (self->unk186B) {
            case 1:
            default:
                hp = 0x1C2;
                break;
            case 2:
                hp = 0x21C;
                break;
            case 3:
                hp = 0x26C;
                break;
            case 4:
                hp = 0x2BC;
                break;
            case 5:
                hp = 0x316;
                break;
            case 6:
                hp = 0x366;
                break;
            case 7:
                hp = 0x3B6;
                break;
            case 8:
                hp = 0x3E8;
                break;
            }
            break;
        case 0x21F:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0xFA0;
            break;
        case 0x275:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x834;
            break;
        case 0x276:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x9C4;
            break;
        case EM_NO_WEAPON_HOLDER:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x67C;
            break;
        case 0x270:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x212;
            if (self->unk186B >= 6) {
                hp = 0x2EE;
            }
            break;
        case 0x271:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x258;
            if (self->unk186B >= 6) {
                hp = 0x352;
            }
            break;
        case 0x272:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x1A4;
            if (self->unk186B >= 5) {
                hp = 0x258;
            }
            break;
        case 0x273:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x15E;
            if (self->unk186B >= 5) {
                hp = 0x1E0;
            }
            break;
        case 0x274:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x294;
            if (self->unk186B >= 5) {
                hp = 0x384;
            }
            break;
        case 0x279:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x9C4;
            break;
        case 0x20E:
        case 0x213:
        case 0x217:
        case 0x278:
            self->unk622 = 1;
            self->slowFlinch = 1;
            hp = 0x4E2;
            break;
        }
        if (gameWork_roomArea(&D_007474A0) != 0) {
            unsigned int items = cCoreSave_getGodItemNum(&D_00569B70);
            int step;
            float rate;
            int bonus;

            if (items <= 1) {
                items = 0;
            }
            switch (self->unk186B) {
            case 1:
            default:
                rate = 0.8f;
                step = 0x23;
                break;
            case 2:
                rate = 1.0f;
                step = 0x2D;
                break;
            case 3:
                rate = 1.2f;
                step = 0x32;
                break;
            case 4:
                rate = 1.4f;
                step = 0x3C;
                break;
            case 5:
                rate = 1.6f;
                step = 0x43;
                break;
            case 6:
                rate = 1.8f;
                step = 0x4B;
                break;
            case 7:
                rate = 2.0f;
                step = 0x57;
                break;
            case 8:
                rate = 2.2f;
                step = 0x64;
                break;
            }
            switch (self->emNo) {
            /* /= on its own line: retail divides bonus in its own register (0x203584 to
             * 0x203630); in one expression, 5886 for 5891 instructions */
            default:
                bonus = 0;
                break;
            case 0x250:
            case 0x251:
            case 0x252:
            case 0x256:
            case 0x260:
            case 0x264:
            case 0x265:
                /* two statements: retail multiplies into bonus's register (mult a0 at
                 * 0x203584); as one expression, 18 words differ (of 5891) */
                bonus = step * items;
                bonus += (int)(D_005CB000.cur * rate);
                break;
            case 0x244:
            case 0x24F:
            case 0x275:
            case 0x278:
            case 0x279:
                bonus = step * items + (int)(D_005CB000.cur * rate);
                bonus /= 2;
                break;
            case 0x208:
            case 0x20B:
            case 0x21C:
                bonus = step * items + (int)(D_005CB000.cur * rate);
                bonus /= 3;
                break;
            case 0x214:
            case 0x215:
                bonus = step * items + (int)(D_005CB000.cur * rate);
                bonus /= 4;
                break;
            }
            hp += bonus;
        }
        if (!(D_00569B70.data->flags & 0x04000000)) {
            if (cCoreSave_getGameDifficulty(&D_00569B70) == 0) {
                hp *= 0.8f;
            }
            if (cCoreSave_getGameDifficulty(&D_00569B70) == 2) {
                hp += 0x14;
            }
        }
        self->hpMax = hp;
        cGameObj_setHpClamped((cGameObj *)self, hp);
    }
    self->hitFlash = 5.0f;
    start = 0.0f;
    switch (self->emNo) {
    default:
        EM_MOTION_PAIR(self, motA, motB, 0x98, 0x9C);
        break;
    case 0x202:
    case 0x203:
    case 0x213:
    case 0x216:
    case 0x217:
    case 0x229:
    case 0x22A:
    case 0x24B:
        EM_MOTION_PAIR(self, motA, motB, 0x648, 0x64C);
        break;
    case 0x256:
    case 0x27E:
        EM_MOTION_PAIR(self, motA, motB, 0x25AC, 0x25B0);
        break;
    case 0x242:
    case 0x243:
    case 0x244:
        EM_MOTION_PAIR(self, motA, motB, 0x35CC, 0x35D0);
        break;
    case 0x214:
    case 0x215:
    case 0x21A:
    case 0x21B:
    case 0x21C:
    case 0x21D:
    case 0x21E:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x248:
    case 0x249:
    case 0x24C:
    case 0x24E:
    case 0x25A:
        EM_MOTION_PAIR(self, motA, motB, 0x10A8, 0x10AC);
        break;
    case 0x225:
    case 0x24D:
        EM_MOTION_PAIR(self, motA, motB, 0x3C88, 0x3C8C);
        break;
    case 0x252:
        EM_MOTION_PAIR(self, motA, motB, 0x24EC, 0x24F0);
        break;
    case 0x20A:
    case 0x20B:
    case 0x20D:
    case 0x20E:
    case 0x218:
    case 0x245:
    case 0x246:
    case 0x247:
        EM_MOTION_PAIR(self, motA, motB, 0x828, 0x82C);
        break;
    case 0x278:
    case 0x279:
        EM_MOTION_PAIR(self, motA, motB, 0x1FB0, 0x1FB4);
        break;
    case 0x250:
    case 0x251:
        EM_MOTION_PAIR(self, motA, motB, 0x18F0, 0x18F4);
        break;
    case 0x260:
        EM_MOTION_PAIR(self, motA, motB, 0x3038, 0x303C);
        break;
    case 0x264:
        EM_MOTION_PAIR(self, motA, motB, 0x326C, 0x3270);
        break;
    case 0x265:
        EM_MOTION_PAIR(self, motA, motB, 0x3724, 0x3728);
        break;
    case 0x26A:
        EM_MOTION_PAIR(self, motA, motB, 0x3D34, 0x3D38);
        break;
    case 0x20C:
    case 0x24F:
        EM_MOTION_PAIR(self, motA, motB, 0x1EAC, 0x1EB0);
        break;
    case 0x205:
    case 0x206:
    case 0x207:
    case 0x208:
    case 0x224:
        EM_MOTION_PAIR(self, motA, motB, 0x1560, 0x1564);
        break;
    case 0x241:
        EM_MOTION_PAIR(self, motA, motB, 0x3A00, 0x3A04);
        break;
    case 0x209:
    case 0x21F:
        EM_MOTION_PAIR(self, motA, motB, 0x3418, 0x341C);
        break;
    case 0x20F:
    case 0x210:
    case EM_NO_WEAPON_HOLDER:
    case 0x226:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
        motA = motB = EM_RES_REC(EM_RES(self), 0xFBC);
        break;
    case EM_NO_TWIN_A:
    case EM_NO_TWIN_B:
    case EM_NO_TWIN_C:
        EM_MOTION_PAIR(self, motA, motB, 0x1BC0, 0x1BC4);
        break;
    case 0x223:
        EM_MOTION_PAIR(self, motA, motB, 0x2D38, 0x2D3C);
        break;
    case 0x275:
    case 0x276:
        EM_MOTION_PAIR(self, motA, motB, 0x2274, 0x2278);
        break;
    }
    switch (self->emNo) {
    default:
        switch (self->setData.appPattern) {
        /* listed for table D_0042D6C0 (sltiu 0x24 at 0x203918); without it, 5894 for 5891
         * instructions */
        case 0:
        default:
            cEm00_setAction(self, 0, 1, 0, 0);
            break;
        case 4:
            switch (self->emNo) {
            case 0x214:
            case 0x215:
            case 0x21A:
            case 0x21B:
            case 0x21C:
            case 0x21D:
            case 0x21E:
            case 0x225:
            case 0x22C:
            case 0x22D:
            case 0x22E:
            case 0x22F:
            case 0x248:
            case 0x249:
            case 0x24C:
            case 0x24D:
            case 0x24E:
            case 0x252:
            case 0x25A:
                EM_MOTION_PAIR(self, motA, motB, 0x1418, 0x141C);
                break;
            case 0x20A:
            case 0x20B:
            case 0x20C:
            case 0x20D:
            case 0x20E:
            case 0x218:
            case 0x245:
            case 0x246:
            case 0x247:
            case 0x24F:
                EM_MOTION_PAIR(self, motA, motB, 0x828, 0x82C);
                break;
            case 0x278:
            case 0x279:
                EM_MOTION_PAIR(self, motA, motB, 0x1FB0, 0x1FB4);
                break;
            case 0x250:
            case 0x251:
                EM_MOTION_PAIR(self, motA, motB, 0x18F0, 0x18F4);
                break;
            case 0x260:
                EM_MOTION_PAIR(self, motA, motB, 0x3038, 0x303C);
                break;
            case 0x264:
                EM_MOTION_PAIR(self, motA, motB, 0x326C, 0x3270);
                break;
            case 0x265:
                if (self->emFlags2 & 0x20000000) {
                    EM_MOTION_PAIR(self, motA, motB, 0x38B8, 0x38BC);
                } else {
                    EM_MOTION_PAIR(self, motA, motB, 0x3724, 0x3728);
                }
                break;
            case 0x26A:
                EM_MOTION_PAIR(self, motA, motB, 0x3D34, 0x3D38);
                break;
            case 0x205:
            case 0x206:
            case 0x207:
            case 0x208:
            case 0x224:
            case 0x241:
                EM_MOTION_PAIR(self, motA, motB, 0x1800, 0x1804);
                break;
            case 0x209:
            case 0x21F:
                EM_MOTION_PAIR(self, motA, motB, 0x3418, 0x341C);
                break;
            case 0x20F:
            case 0x210:
            case EM_NO_WEAPON_HOLDER:
            case 0x226:
            case 0x270:
            case 0x271:
            case 0x272:
            case 0x273:
            case 0x274:
                EM_MOTION_PAIR(self, motA, motB, 0xFC4, 0xFC8);
                break;
            /* listed with default: table D_0042D750 spans 0x202 to 0x27E (0x203950); without
             * the two labels, 2 words differ (of 5891) */
            case 0x202:
            case 0x27E:
            default:
                EM_MOTION_PAIR(self, motA, motB, 0x40C, 0x410);
                break;
            }
            cEm00_setAction(self, 0, 1, 0, 1);
            break;
        case 1:
            switch (self->emNo) {
            default:
                EM_MOTION_PAIR(self, motA, motB, 0x3FC, 0x400);
                break;
            case 0x202:
            case 0x203:
            case 0x213:
            case 0x216:
            case 0x217:
            case 0x229:
            case 0x22A:
            case 0x242:
            case 0x243:
            case 0x24B:
            case 0x256:
            case 0x27E:
                EM_MOTION_PAIR(self, motA, motB, 0x3FC, 0x400);
                break;
            case 0x244:
                EM_MOTION_PAIR(self, motA, motB, 0x36F8, 0x36FC);
                break;
            case 0x21A:
            case 0x21B:
            case 0x21C:
            case 0x21D:
            case 0x21E:
            case 0x225:
            case 0x22C:
            case 0x22D:
            case 0x22E:
            case 0x22F:
            case 0x248:
            case 0x249:
            case 0x24C:
            case 0x24D:
            case 0x24E:
            case 0x252:
                EM_MOTION_PAIR(self, motA, motB, 0x1438, 0x143C);
                break;
            case 0x20A:
            case 0x20B:
            case 0x20C:
            case 0x20D:
            case 0x20E:
            case 0x218:
            case 0x245:
            case 0x246:
            case 0x247:
            case 0x24F:
            case 0x278:
            case 0x279:
                EM_MOTION_PAIR(self, motA, motB, 0xBD8, 0xBDC);
                break;
            case 0x250:
            case 0x251:
                EM_MOTION_PAIR(self, motA, motB, 0x18F0, 0x18F4);
                break;
            case 0x260:
                EM_MOTION_PAIR(self, motA, motB, 0x3038, 0x303C);
                break;
            case 0x264:
                EM_MOTION_PAIR(self, motA, motB, 0x326C, 0x3270);
                break;
            case 0x265:
                EM_MOTION_PAIR(self, motA, motB, 0x3724, 0x3728);
                break;
            case 0x26A:
                EM_MOTION_PAIR(self, motA, motB, 0x3D34, 0x3D38);
                break;
            case 0x205:
            case 0x206:
            case 0x207:
            case 0x208:
            case 0x224:
                EM_MOTION_PAIR(self, motA, motB, 0x1560, 0x1564);
                break;
            case 0x241:
                EM_MOTION_PAIR(self, motA, motB, 0x3A00, 0x3A04);
                break;
            case 0x209:
            case 0x21F:
                EM_MOTION_PAIR(self, motA, motB, 0x3418, 0x341C);
                break;
            case 0x20F:
            case 0x210:
            case EM_NO_WEAPON_HOLDER:
            case 0x226:
            case 0x270:
            case 0x271:
            case 0x272:
            case 0x273:
            case 0x274:
                EM_MOTION_PAIR(self, motA, motB, 0xFAC, 0xFB0);
                break;
            case EM_NO_TWIN_A:
            case EM_NO_TWIN_B:
            case EM_NO_TWIN_C:
                EM_MOTION_PAIR(self, motA, motB, 0x1BC0, 0x1BC4);
                break;
            case 0x223:
                EM_MOTION_PAIR(self, motA, motB, 0x2D38, 0x2D3C);
                break;
            }
            cEm00_setAction(self, 0, 1, 0, 2);
            break;
        case 5:
            switch (self->emNo) {
            default:
                EM_MOTION_PAIR(self, motA, motB, 0x3FC, 0x400);
                break;
            case 0x202:
            case 0x203:
            case 0x213:
            case 0x216:
            case 0x217:
            case 0x229:
            case 0x22A:
            case 0x242:
            case 0x243:
            case 0x24B:
            case 0x256:
            case 0x27E:
                EM_MOTION_PAIR(self, motA, motB, 0x3FC, 0x400);
                break;
            case 0x244:
                EM_MOTION_PAIR(self, motA, motB, 0x36F8, 0x36FC);
                break;
            case 0x21A:
            case 0x21B:
            case 0x21C:
            case 0x21D:
            case 0x21E:
            case 0x225:
            case 0x22C:
            case 0x22D:
            case 0x22E:
            case 0x22F:
            case 0x248:
            case 0x249:
            case 0x24C:
            case 0x24D:
            case 0x24E:
            case 0x252:
            case 0x25A:
                EM_MOTION_PAIR(self, motA, motB, 0x1438, 0x143C);
                break;
            case 0x20A:
            case 0x20B:
            case 0x20C:
            case 0x20D:
            case 0x20E:
            case 0x218:
            case 0x245:
            case 0x246:
            case 0x247:
            case 0x24F:
            case 0x278:
            case 0x279:
                EM_MOTION_PAIR(self, motA, motB, 0xBD8, 0xBDC);
                break;
            case 0x250:
            case 0x251:
                EM_MOTION_PAIR(self, motA, motB, 0x18F0, 0x18F4);
                break;
            case 0x260:
                EM_MOTION_PAIR(self, motA, motB, 0x3038, 0x303C);
                break;
            case 0x264:
                EM_MOTION_PAIR(self, motA, motB, 0x326C, 0x3270);
                break;
            case 0x265:
                EM_MOTION_PAIR(self, motA, motB, 0x3724, 0x3728);
                break;
            case 0x26A:
                EM_MOTION_PAIR(self, motA, motB, 0x3D34, 0x3D38);
                break;
            case 0x205:
            case 0x206:
            case 0x207:
            case 0x208:
            case 0x224:
                EM_MOTION_PAIR(self, motA, motB, 0x1560, 0x1564);
                break;
            case 0x241:
                EM_MOTION_PAIR(self, motA, motB, 0x3A00, 0x3A04);
                break;
            case 0x209:
            case 0x21F:
                EM_MOTION_PAIR(self, motA, motB, 0x3418, 0x341C);
                break;
            case 0x20F:
            case 0x210:
            case EM_NO_WEAPON_HOLDER:
            case 0x226:
            case 0x270:
            case 0x271:
            case 0x272:
            case 0x273:
            case 0x274:
                EM_MOTION_PAIR(self, motA, motB, 0xFD4, 0xFD8);
                break;
            case EM_NO_TWIN_A:
            case EM_NO_TWIN_B:
            case EM_NO_TWIN_C:
                EM_MOTION_PAIR(self, motA, motB, 0x1BC0, 0x1BC4);
                break;
            case 0x223:
                EM_MOTION_PAIR(self, motA, motB, 0x2D38, 0x2D3C);
                break;
            }
            cEm00_setAction(self, 0, 1, 0, 3);
            break;
        case 2:
            EM_MOTION_PAIR(self, motA, motB, 0x41C, 0x420);
            cEm00_setAction(self, 0, 0x71, 0, 0);
            break;
        case 3:
            EM_MOTION_PAIR(self, motA, motB, 0xC08, 0xC0C);
            cEm00_setAction(self, 0, 0x67, 0, 0);
            break;
        case 6:
            switch (self->emNo) {
            default:
                EM_MOTION_PAIR(self, motA, motB, 0x98, 0x9C);
                break;
            case 0x202:
            case 0x203:
            case 0x213:
            case 0x216:
            case 0x217:
            case 0x229:
            case 0x22A:
            case 0x24B:
                EM_MOTION_PAIR(self, motA, motB, 0x648, 0x64C);
                break;
            case 0x242:
            case 0x243:
            case 0x244:
                EM_MOTION_PAIR(self, motA, motB, 0x35CC, 0x35D0);
                break;
            case 0x256:
            case 0x27E:
                EM_MOTION_PAIR(self, motA, motB, 0x25AC, 0x25B0);
                break;
            case 0x214:
            case 0x215:
            case 0x21A:
            case 0x21B:
            case 0x21C:
            case 0x21D:
            case 0x21E:
            case 0x22C:
            case 0x22D:
            case 0x22E:
            case 0x22F:
            case 0x248:
            case 0x249:
            case 0x24C:
            case 0x24E:
            case 0x25A:
                EM_MOTION_PAIR(self, motA, motB, 0x10A8, 0x10AC);
                break;
            case 0x225:
            case 0x24D:
                EM_MOTION_PAIR(self, motA, motB, 0x3C88, 0x3C8C);
                break;
            case 0x252:
                EM_MOTION_PAIR(self, motA, motB, 0x24EC, 0x24F0);
                break;
            case 0x20A:
            case 0x20B:
            case 0x20D:
            case 0x20E:
            case 0x218:
            case 0x245:
            case 0x246:
            case 0x247:
                EM_MOTION_PAIR(self, motA, motB, 0x828, 0x82C);
                break;
            case 0x278:
            case 0x279:
                EM_MOTION_PAIR(self, motA, motB, 0x1FB0, 0x1FB4);
                break;
            case 0x250:
            case 0x251:
                EM_MOTION_PAIR(self, motA, motB, 0x18F0, 0x18F4);
                break;
            case 0x260:
                EM_MOTION_PAIR(self, motA, motB, 0x3038, 0x303C);
                break;
            case 0x264:
                EM_MOTION_PAIR(self, motA, motB, 0x326C, 0x3270);
                break;
            case 0x265:
                EM_MOTION_PAIR(self, motA, motB, 0x3724, 0x3728);
                break;
            case 0x26A:
                EM_MOTION_PAIR(self, motA, motB, 0x3D34, 0x3D38);
                break;
            case 0x20C:
            case 0x24F:
                EM_MOTION_PAIR(self, motA, motB, 0x1EAC, 0x1EB0);
                break;
            case 0x205:
            case 0x206:
            case 0x207:
            case 0x208:
            case 0x224:
                EM_MOTION_PAIR(self, motA, motB, 0x1560, 0x1564);
                break;
            case 0x241:
                EM_MOTION_PAIR(self, motA, motB, 0x3A00, 0x3A04);
                break;
            case 0x209:
            case 0x21F:
                EM_MOTION_PAIR(self, motA, motB, 0x3418, 0x341C);
                break;
            case 0x20F:
            case 0x210:
            case EM_NO_WEAPON_HOLDER:
            case 0x226:
            case 0x270:
            case 0x271:
            case 0x272:
            case 0x273:
            case 0x274:
                motA = motB = EM_RES_REC(EM_RES(self), 0xFBC);
                break;
            case EM_NO_TWIN_A:
            case EM_NO_TWIN_B:
            case EM_NO_TWIN_C:
                EM_MOTION_PAIR(self, motA, motB, 0x1BC0, 0x1BC4);
                break;
            case 0x223:
                EM_MOTION_PAIR(self, motA, motB, 0x2D38, 0x2D3C);
                break;
            case 0x275:
            case 0x276:
                EM_MOTION_PAIR(self, motA, motB, 0x2274, 0x2278);
                break;
            }
            cEm00_setAction(self, 0, 2, 0, 0);
            break;
        case 7:
            if (self->emNo == 0x20D) {
                EM_MOTION_PAIR(self, motA, motB, 0x1EAC, 0x1EB0);
                cEm00_setAction(self, 0, 0x26, 0, 0);
            } else {
                motA = motB = EM_RES_REC(EM_RES(self), 0xFBC);
                cEm00_setAction(self, 0, 0x35, 0, 0);
            }
            break;
        case 0x8:
            EM_MOTION_PAIR(self, motA, motB, 0xFD4, 0xFD8);
            cEm00_setAction(self, 0, 0x72, 0, 0);
            break;
        case 0xA:
            EM_MOTION_PAIR(self, motA, motB, 0x434, 0x438);
            cEm00_setAction(self, 0, 0x76, 0, 0);
            break;
        case 0xB:
            EM_MOTION_PAIR(self, motA, motB, 0x18F0, 0x18F4);
            cEm00_setAction(self, 0, 0x77, 0, 0);
            break;
        case 0xC:
            switch (self->emNo) {
            default:
                EM_MOTION_PAIR(self, motA, motB, 0x98, 0x9C);
                break;
            case 0x21C:
                EM_MOTION_PAIR(self, motA, motB, 0x10A8, 0x10AC);
                break;
            case 0x208:
                EM_MOTION_PAIR(self, motA, motB, 0x1560, 0x1564);
                break;
            }
            if (self->emNo != 0x208) {
                cEm00_setGoal(self, -2.47f, 4.5f, -10.0f, 0.0f);
            } else {
                cEm00_setGoal(self, 2.154f, 4.5f, -10.0f, 0.0f);
            }
cEm00_setAction(self, 0, CEM00_PHASE_JUMP, 0, 1);
            break;
        case 0xD:
            EM_MOTION_PAIR(self, motA, motB, 0xCF8, 0xCFC);
            cEm00_setAction(self, 0, 0x7B, 0, 0);
            break;
        case 0xE:
            EM_MOTION_PAIR(self, motA, motB, 0x1560, 0x1564);
            cEm00_setAction(self, 0, 0x7C, 0, 0);
            break;
        case 0xF:
            cEm00_setAction(self, 0, 0x7D, 0, 0);
            EM_MOTION_PAIR(self, motA, motB, 0x10A8, 0x10AC);
            break;
        case 0x10:
            EM_MOTION_PAIR(self, motA, motB, 0x10A8, 0x10AC);
            cEm00_setAction(self, 0, 0x79, 0, 0);
            break;
        case 0x11:
            motA = EM_RES_REC(EM_RES(self), 0xD78);
            motB = 0;
            cEm00_setAction(self, 0, 0x87, 0, 0);
            break;
        case 0x12:
            EM_MOTION_PAIR(self, motA, motB, 0x3538, 0x3540);
            cEm00_setAction(self, 0, 0x8B, 2, 0);
            self->hp = self->hpMax = 0x32;
            /* before the call (0x2040B8); after it, 5890 for 5891 instructions */
            start = 40.0f;
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
            self->emFlags2 |= CEM00_FLAG2_DEATH_EFFECT | 0x2;
            self->kageFlags |= 0x80000000;
            break;
        case 0x13:
            EM_MOTION_PAIR(self, motA, motB, 0x3538, 0x3540);
            cEm00_setAction(self, 0, 0x8B, 2, 1);
            self->hp = self->hpMax = 0x32;
            start = 40.0f;
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
            self->emFlags2 |= CEM00_FLAG2_DEATH_EFFECT | 0x2;
            self->kageFlags |= 0x80000000;
            break;
        case 0x14:
            EM_MOTION_PAIR(self, motA, motB, 0x3538, 0x3540);
            cEm00_setAction(self, 0, 0x8B, 2, 2);
            self->hp = self->hpMax = 0x32;
            start = 40.0f;
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
            self->emFlags2 |= CEM00_FLAG2_DEATH_EFFECT | 0x2;
            self->kageFlags |= 0x80000000;
            break;
        case 0x15:
            EM_MOTION_PAIR(self, motA, motB, 0x3538, 0x3540);
            cEm00_setAction(self, 0, 0x8B, 2, 3);
            self->hp = self->hpMax = 0x32;
            start = 40.0f;
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
            self->emFlags2 |= CEM00_FLAG2_DEATH_EFFECT | 0x2;
            self->kageFlags |= 0x80000000;
            break;
        case 0x16:
            EM_MOTION_PAIR(self, motA, motB, 0x3538, 0x3540);
            cEm00_setAction(self, 0, 0x8B, 2, 4);
            self->hp = self->hpMax = 0x32;
            start = 40.0f;
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
            self->emFlags2 |= CEM00_FLAG2_DEATH_EFFECT | 0x2;
            self->kageFlags |= 0x80000000;
            break;
        case 0x17:
            EM_MOTION_PAIR(self, motA, motB, 0xBE8, 0xBEC);
            cEm00_setAction(self, 0, 0x68, 0, 0);
            self->emFlags |= 0x400000;
            break;
        case 0x1A:
            cEm00_setAction(self, 0, 0x90, 0, 0);
            break;
        case 0x1B:
            cEm00_setAction(self, 0, 0x91, 0, 0);
            break;
        case 0x1C:
            EM_MOTION_PAIR(self, motA, motB, 0xC34, 0xC38);
            /* before the state (0x20414C); after it, 5894 for 5891 instructions */
            start = 80.0f;
            cEm00_setAction(self, 0, 0x92, 0, 0);
            break;
        case 0x1D:
            EM_MOTION_PAIR(self, motA, motB, 0x10A8, 0x10AC);
            cEm00_setAction(self, 0, 0x93, 0, 0);
            break;
        case 0x22:
            EM_MOTION_PAIR(self, motA, motB, 0x1F70, 0x1F74);
            /* retail stores 0x623 before 0x250 (0x2041A0); with objFlags first, 2 words
             * differ (of 5891) */
            cEm00_setAction(self, 0, 0x94, 0, 0);
            self->unk623 = 1;
            self->objFlags |= 2;
            break;
        case 0x23:
            switch (self->emNo) {
            /* listed with default: the tree tests a case above 0x22C (slti at 0x2041BC);
             * without the label, 5890 for 5891 instructions */
            case 0x22D:
            default:
                EM_MOTION_PAIR(self, motA, motB, 0x36F0, 0x36F4);
                break;
            case 0x21C:
                EM_MOTION_PAIR(self, motA, motB, 0x3708, 0x370C);
                break;
            case 0x22C:
                EM_MOTION_PAIR(self, motA, motB, 0x3710, 0x3714);
                break;
            }
            cEm00_setAction(self, 0, 0x95, 0, 0);
            break;
        case 0x1F:
            self->pos->x = 7.403f;
            self->pos->y = 7.129f;
            self->pos->z = 13.5502f;
            cVec_copy3(&self->posA, self->pos);
            self->rot.y = 3.1415927f;
            EM_MOTION_PAIR(self, motA, motB, 0x2FB4, 0x2FB8);
            cEm00_setAction(self, 0, 0x97, 0, 0);
            break;
        case 0x20:
            EM_MOTION_PAIR(self, motA, motB, 0x2148, 0x214C);
            cEm00_setAction(self, 0, 0x98, 0, 0);
            break;
        }
        func_002A8578(self, motA, motB, 0, start, 0, 0);
        break;
    case EM_NO_TWIN_A:
    case EM_NO_TWIN_B:
    case EM_NO_TWIN_C:
        self->emFlags2 |= CEM00_FLAG2_DEATH_EFFECT;
        if (self->setData.appPattern == 0x21) {
            self->emFlags |= EMFLAG_NO_SOLID | 0x20000;
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
            cEm00_setAction(self, 0, 0xA0, 0, 0);
            func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1D80),
                          EM_RES_REC(EM_RES(self), 0x1D84), 0, 0.0f, 0, 0);
            self->hp = self->hpMax = 0x64;
        } else if (self->setData.appPattern == 0x1E) {
            cEm00_setAction(self, 0, 0, 0, 0);
            func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1BC0),
                          EM_RES_REC(EM_RES(self), 0x1BC4), 0, 0.0f, 0, 0);
        } else {
            /* (cObj *) here and below: cEm00 starts with cObj's fields */
            cSnd_SeCall_2CBA48(sndSys(), 0, 5, (cObj *)self, 0, 0, 0, 0);
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
            self->hitFlash = 15.0f;
            func_0026EB00((char *)self);
            if (self->setData.flags & 0x400000) {
                cEm00_setAction(self, 0, 4, 2, 0);
                func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1D78),
                              EM_RES_REC(EM_RES(self), 0x1D7C), 0, 0.0f, 0, 0);
            } else if (self->setData.flags & 0x2000000) {
                self->seqFlags |= 0x200;
                func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1CE8),
                              EM_RES_REC(EM_RES(self), 0x1CEC), 0, 0.0f, 0, 0);
                cEm00_setAction(self, 1, 0xE, 0, 0);
            } else if (self->setData.flags & 0x1000000) {
                func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1CF0),
                              EM_RES_REC(EM_RES(self), 0x1CF4), 0, 0.0f, 0, 0);
                cEm00_setAction(self, 1, 0xE, 0, 0);
            } else {
                cEm00_setAction(self, 0, 4, 0, 0);
                func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1BC0),
                              EM_RES_REC(EM_RES(self), 0x1BC4), 0, 0.0f, 0, 0);
            }
        }
        break;
    case 0x223:
        self->emFlags2 |= CEM00_FLAG2_DEATH_EFFECT;
        if (self->setData.appPattern == 0x1E) {
            cEm00_setAction(self, 0, 0, 0, 0);
            func_002A8578(self, EM_RES_REC(EM_RES(self), 0x2D38),
                          EM_RES_REC(EM_RES(self), 0x2D3C), 0, 0.0f, 0, 0);
        } else {
            cSnd_SeCall_2CBA48(sndSys(), 0, 5, (cObj *)self, 0, 0, 0, 0);
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
            self->hitFlash = 15.0f;
            func_0026EB00((char *)self);
            if (self->setData.flags & 0x400000) {
                cEm00_setAction(self, 0, 4, 4, 0);
                func_002A8578(self, EM_RES_REC(EM_RES(self), 0x2EE4),
                              EM_RES_REC(EM_RES(self), 0x2EE8), 0, 0.0f, 0, 0);
            } else {
                SetEffect(0x7B, 0xB7, (cObj *)self, &param, 1, EFFECT_FOLLOW_OWNER);
                if (self->setData.flags & 0x2000000) {
                    self->seqFlags |= 0x200;
                    func_002A8578(self, EM_RES_REC(EM_RES(self), 0x2E7C),
                                  EM_RES_REC(EM_RES(self), 0x2E80), 0, 0.0f, 0, 0);
                    cEm00_setAction(self, 1, 0xD, 0, 0);
                } else if (self->setData.flags & 0x1000000) {
                    func_002A8578(self, EM_RES_REC(EM_RES(self), 0x2E7C),
                                  EM_RES_REC(EM_RES(self), 0x2E80), 0, 0.0f, 0, 0);
                    cEm00_setAction(self, 1, 0xD, 0, 0);
                } else {
                    cEm00_setAction(self, 0, 4, 0, 0);
                    func_002A8578(self, EM_RES_REC(EM_RES(self), 0x2D38),
                                  EM_RES_REC(EM_RES(self), 0x2D3C), 0, 0.0f, 0, 0);
                }
            }
        }
        break;
    case 0x209:
        if (D_00569B70.data->flags & 0x04000000) {
            cEm00_setAction(self, 0, 0, 0, 0);
            func_002A8578(self, EM_RES_REC(EM_RES(self), 0x3418),
                          EM_RES_REC(EM_RES(self), 0x341C), 0, 0.0f, 0, 0);
        } else if (self->setData.appPattern == 0x1E) {
            cEm00_setAction(self, 0, 0, 0, 0);
            func_002A8578(self, EM_RES_REC(EM_RES(self), 0x3418),
                          EM_RES_REC(EM_RES(self), 0x341C), 0, 0.0f, 0, 0);
        } else {
            cGameObj *obj;

            cSnd_SeCall_2CBA48(sndSys(), 0, 5, (cObj *)self, 0, 0, 0, 0);
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
            self->hitFlash = 15.0f;
            func_0026EB00((char *)self);
            cEm00_setAction(self, 0, 4, 6, 0);
            func_002A8578(self, EM_RES_REC(EM_RES(self), 0x3418),
                          EM_RES_REC(EM_RES(self), 0x341C), 0, 0.0f, 0, 0);
            obj = CreateObj(0x42A, 0xFFFF);
            if (obj != 0) {
                float mtx[16];
                cVec ofs;

                /* zeroed, then set (0x204840, 0x20485C to 0x204870); without it 5890 for 5891 */
                CVEC_ZERO(ofs);
                MtxInitRotY(mtx, self->rot.y);
                ofs.x = 0.0f;
                ofs.y = 0.0f;
                ofs.z = 1.0f;
                cVec_applyMatrix(&ofs, mtx);
                CVEC_ADD_TO(ofs, self->pos);
                cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta);
                cVec_copy3(obj->pos, &ofs);
                cVec_copy3(&obj->posA, &ofs);
                cVec_copy3(&obj->rot, &self->rot);
            }
        }
        break;
    case EM_NO_WEAPON_HOLDER:
        self->unk1738 = self->pos->y;
        cEm00_setAction(self, 0, 0x7F, 0, 0);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xCF8),
                      EM_RES_REC(EM_RES(self), 0xCFC), 0, 0.0f, 0, 0);
        break;
    case 0x26A:
        cEm00_setAction(self, 0, 0x6B, 0, 0);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x3D34),
                      EM_RES_REC(EM_RES(self), 0x3D38), 0, 0.0f, 0, 0);
        SetEffect(0xC2, 0xC, (cObj *)self, &param, 1, EFFECT_FOLLOW_OWNER);
        break;
    case 0x23B:
        cEm00_setAction(self, 0, 0x99, 0, 0);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x2BC),
                      EM_RES_REC(EM_RES(self), 0x2C0), 0, 0.0f, 0, 0);
        break;
    case 0x275:
        if (self->setData.appPattern == 1) {
            cEm00_setAction(self, 0, 0x96, 0, 0);
            func_002A8578(self, EM_RES_REC(EM_RES(self), 0x23F8),
                          EM_RES_REC(EM_RES(self), 0x23FC), 0, 0.0f, 0, 0);
        } else {
            cEm00_setAction(self, 0, 0, 0, 0);
            func_002A8578(self, EM_RES_REC(EM_RES(self), 0x2274),
                          EM_RES_REC(EM_RES(self), 0x2278), 0, 0.0f, 0, 0);
        }
        break;
    }
    if ((D_00569B70.data->flags & 0x04000000) || D_003C2F84->extraGame != 0) {
        self->emFlags2 |= 2;
    }
    moveMotion(self);
    if (self->setData.flags & 0x80000) {
        CEM00_VCALL0(self, startAction);
    }
    /* (cModel *), (cObjBase *), (cEmActor *) from here on: cEm00 starts with their fields */
    cModel_calcParts((cModel *)self);
    IK_InverseKinematics(self->ik, self);
    cModel_calcWorldParts((cModel *)self);
    if (self->emNo != 0x264) {
        cObjBase_KageInit((cObjBase *)self, self->shadowWork, D_003C3F68);
    } else {
        cObjBase_KageInit((cObjBase *)self, self->shadowWork, D_003C3FB0);
    }
    if (self->emNo == 0x214) {
        D_005864F0.unk560[0] = (cEmActor *)self;
    }
    if (self->emNo == 0x215) {
        D_005864F0.unk560[1] = (cEmActor *)self;
    }
    if (self->emNo == 0x208) {
        D_005864F0.unk560[2] = (cEmActor *)self;
    }
    if (self->emNo == 0x20B) {
        D_005864F0.unk560[3] = (cEmActor *)self;
    }
    if (self->emNo == 0x21C) {
        D_005864F0.unk560[4] = (cEmActor *)self;
    }
    if (self->emNo == 0x270) {
        func_00293760(&D_005864F0, (cEmActor *)self);
    }
    if (self->emNo == 0x271) {
        func_00293760(&D_005864F0, (cEmActor *)self);
    }
    if (self->emNo == 0x272) {
        func_00293760(&D_005864F0, (cEmActor *)self);
    }
    if (self->emNo == 0x273) {
        func_00293760(&D_005864F0, (cEmActor *)self);
    }
    if (self->emNo == 0x274) {
        func_00293760(&D_005864F0, (cEmActor *)self);
    }
    if (self->emNo == 0x278) {
        D_005864F0.unk588[0] = (cEmActor *)self;
    }
    if (self->emNo == 0x275) {
        D_005864F0.unk588[1] = (cEmActor *)self;
    }
    if (self->emNo == 0x21F && !(self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT)) {
        D_005864F0.unk588[2] = (cEmActor *)self;
    }
    if (self->emNo == 0x264) {
        D_005864F0.unk588[3] = (cEmActor *)self;
    }
    self->unk16CC = 0.4f;
    switch (self->emNo) {
    default:
        cCollisionSolidManage_CreateUnit(&D_00462FC0, (cGameObj *)self, 5, 0.2f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, 0.0f, 0.5f);
        break;
    case 0x20A:
    case 0x20B:
    case 0x20C:
    case 0x20D:
    case 0x20E:
    case 0x218:
    case 0x245:
    case 0x246:
    case 0x247:
    case 0x24F:
    case 0x250:
    case 0x251:
    case 0x278:
    case 0x279:
        cCollisionSolidManage_CreateUnit(&D_00462FC0, (cGameObj *)self, 5, 0.2f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, 0.0f, 0.7f);
        break;
    case 0x20F:
    case 0x210:
    case EM_NO_WEAPON_HOLDER:
    case 0x226:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
        cCollisionSolidManage_CreateUnit(&D_00462FC0, (cGameObj *)self, 5, 0.2f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, 0.0f, 0.3f);
        break;
    case 0x260:
        cCollisionSolidManage_CreateUnit(&D_00462FC0, (cGameObj *)self, 5, 0.2f);
        {
            cCollisionSolidManage *mng = &D_00462FC0;

            cEm00_addSolidSphere(mng, self, cEm00_childMtx(self, 0), 0.0f, 0.0f, 0.0f, 1.5f);
        }
        self->unk16CC = 1.0f;
        break;
    case 0x264:
        cCollisionSolidManage_CreateUnit(&D_00462FC0, (cGameObj *)self, 0, 0.2f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, -0.2f, 1.4f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, 0.6f, 1.0f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, 1.0f, 1.0f);
        self->unk16CC = 1.0f;
        break;
    case 0x265:
        cCollisionSolidManage_CreateUnit(&D_00462FC0, (cGameObj *)self, 0, 0.2f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, 0.0f, 1.8f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, -0.8f, 1.0f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, -1.4f, 1.0f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, -2.0f, 1.0f);
        cEm00_addSolidSphere(&D_00462FC0, self, self->mtx, 0.0f, 0.5f, -2.6f, 1.0f);
        self->unk16CC = 2.5f;
        break;
    case 0x26A:
        cCollisionSolidManage_CreateUnit(&D_00462FC0, (cGameObj *)self, 0, 0.2f);
        {
            cCollisionSolidManage *mng = &D_00462FC0;

            cEm00_addSolidSphere(mng, self, cEm00_childMtx(self, 16), 0.0f, 0.2f, 0.0f, 2.5f);
        }
        {
            cCollisionSolidManage *mng = &D_00462FC0;

            cEm00_addSolidSphere(mng, self, cEm00_childMtx(self, 9), 0.0f, 0.1f, 0.0f, 2.5f);
        }
        {
            cCollisionSolidManage *mng = &D_00462FC0;

            cEm00_addSolidSphere(mng, self, cEm00_childMtx(self, 14), 0.0f, 0.1f, 0.0f, 2.5f);
        }
        self->unk16CC = 1.0f;
        break;
    }
    switch (self->emNo) {
    default:
        cEm00_setAlphaMode(self, 1);
        break;
    case 0x20E:
    case 0x213:
    case 0x217:
    case 0x218:
    case 0x21F:
    case 0x250:
    case 0x251:
    case 0x252:
    case 0x256:
    case 0x264:
    case 0x265:
    case 0x26A:
    case 0x275:
    case 0x276:
    case 0x278:
    case 0x279:
    case 0x27E:
        cEm00_setAlphaMode(self, 0);
        break;
    }
    if (self->setData.flags & 0x20000) {
        cEm00_setAlphaMode(self, 0);
    }
    switch (self->emNo) {
    case EM_NO_TWIN_A:
        self->unk614 = 1;
        self->unk531 = 5;
        SetEffect(0x58, 3, (cObj *)self, &param, 1, EFFECT_FOLLOW_OWNER);
        cEm00_setAlphaMode(self, 0);
        break;
    case EM_NO_TWIN_B:
        self->unk614 = 1;
        self->unk531 = 5;
        SetEffect(0x58, 0x3C, (cObj *)self, &param, 1, EFFECT_FOLLOW_OWNER);
        cEm00_setAlphaMode(self, 0);
        break;
    case EM_NO_TWIN_C:
        self->unk614 = 1;
        self->unk531 = 5;
        SetEffect(0x58, 0x3B, (cObj *)self, &param, 1, EFFECT_FOLLOW_OWNER);
        cEm00_setAlphaMode(self, 0);
        break;
    case 0x250:
    case 0x251:
        SetEffect(0xA8, 1, (cObj *)self, &param, 1, EFFECT_FOLLOW_OWNER);
        self->unk531 = 6;
        cEm00_setAlphaMode(self, 0);
        break;
    case 0x264:
        SetEffect(0xBC, 0x20, (cObj *)self, &param, 1, EFFECT_FOLLOW_OWNER);
        self->unk531 = 6;
        cEm00_setAlphaMode(self, 0);
        break;
    case 0x223:
        self->unk614 = 1;
        self->unk531 = 5;
        cEm00_setAlphaMode(self, 0);
        break;
    case 0x21F:
        self->unk615 = 1;
        self->unk531 = 6;
        cEm00_setAlphaMode(self, 0);
        if (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) {
            self->unk615 = 0;
        }
        break;
    case 0x21C:
        if (gameWork_roomArea(&D_007474A0) == 8) {
            break;
        }
        /* fall through */
    case 0x208:
    case 0x20B:
    case 0x20E:
    case 0x213:
    case 0x214:
    case 0x215:
    case 0x217:
    case 0x244:
    case 0x24F:
    case 0x252:
    case 0x256:
    case 0x260:
    case 0x265:
    case 0x26A:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
    case 0x275:
    case 0x276:
    case 0x278:
    case 0x279:
    case 0x27E:
        self->unk531 = 6;
        cEm00_setAlphaMode(self, 0);
        break;
    case EM_NO_WEAPON_HOLDER:
        SetEffect(0x69, 1, (cObj *)self, &param, 1, EFFECT_FOLLOW_OWNER);
        SetEffect(0x69, 3, (cObj *)self, &param, 9, EFFECT_FOLLOW_OWNER);
        self->kageFlags |= 0x80000000;
        self->emFlags2 |= 0x20;
        cEm00_setAlphaMode(self, 0);
        break;
    }
    self->unk16F0 = 1.0f;
    switch (self->emNo) {
    case 0x208:
    case 0x209:
    case 0x20B:
    case 0x20E:
    case EM_NO_WEAPON_HOLDER:
    case 0x213:
    case 0x214:
    case 0x215:
    case 0x217:
    case 0x21C:
    case 0x21F:
    case EM_NO_TWIN_A:
    case EM_NO_TWIN_B:
    case EM_NO_TWIN_C:
    case 0x223:
    case 0x250:
    case 0x251:
    case 0x252:
    case 0x256:
    case 0x25B:
    case 0x260:
    case 0x264:
    case 0x265:
    case 0x26A:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
    case 0x275:
    case 0x276:
    case 0x278:
    case 0x279:
    case 0x27E:
        break;
    default: {
        int limit;
        /* set in each case: retail loads a0 before each branch (0x20550C, 0x205534, 0x205558);
         * with &D_005864F0 in the call, 5890 for 5891 instructions */
        cEmManage *mgr;

        switch (self->emNo) {
        default:
            mgr = &D_005864F0;
            limit = 0x20;
            break;
        case 0x204:
        case 0x227:
        case 0x228:
        case 0x229:
        case 0x22A:
        case 0x22B:
        case 0x22C:
        case 0x22D:
        case 0x22E:
        case 0x22F:
        case 0x23A:
        case 0x24A:
        case 0x24B:
        case 0x25A:
            mgr = &D_005864F0;
            limit = 0x12;
            break;
        }
        if (TickObj_stepToLimit(mgr, limit) || (self->setData.flags & 0x8000000)) {
            self->emFlags |= 0x200;
        }
        if (self->setData.flags & 0x4000000) {
            /* lui/ori mask (0x2055A8); as &= ~0x200, 5890 for 5891 instructions */
            self->emFlags &= 0xFFFFFDFF;
        }
        break;
    }
    }
    self->unk1774[0] = cModel_getMeshPtr_14B730((cModel *)self, D_0042C9E0);
    self->unk1774[1] = cModel_getMeshPtr_14B730((cModel *)self, D_0042C9E8);
    self->unk1774[2] = cModel_getMeshPtr_14B730((cModel *)self, D_0042C9F0);
    self->unk1780[0] = cModel_getMeshPtr_14B730((cModel *)self, D_0042C9F8);
    self->unk1780[1] = cModel_getMeshPtr_14B730((cModel *)self, D_0042CA00);
    self->unk1780[2] = cModel_getMeshPtr_14B730((cModel *)self, D_0042CA08);
    self->tintMesh[0] = cModel_getMeshPtr_14B730((cModel *)self, D_0042CA10);
    self->tintMesh[1] = cModel_getMeshPtr_14B730((cModel *)self, D_0042CA18);
    self->tintMesh[2] = cModel_getMeshPtr_14B730((cModel *)self, D_0042CA28);
    cModelNode_hide(self->tintMesh[2]);
    self->unk1798 = 0;
    switch (self->emNo) {
    case 0x250:
    case 0x251:
        self->unk1798 = cModel_getMeshPtr_14B730((cModel *)self, D_0042CA30);
        break;
    case 0x20B:
        self->unk1798 = cModel_getMeshPtr_14B730((cModel *)self, D_0042CA38);
        break;
    }
    switch (self->emNo) {
    /* Two more cases above 0x24A that only break: retail has a compare tree rooted at 0x242
     * (0x2056DC). Which numbers they are is a guess; with one of them, 5894 for 5891
     * instructions, with neither, cc1 makes one jump table more. */
    case 0x278:
    case 0x279:
        break;
    case 0x22B:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA40));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA48));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA58));
        break;
    case 0x204:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA58));
        break;
    case 0x24A:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA60));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA68));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA78));
        break;
    case 0x240:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA78));
        break;
    case 0x228:
    case 0x201:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA88));
        break;
    case 0x242:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA90));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA98));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CAA0));
        break;
    case 0x243:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA90));
        break;
    case 0x244:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CA90));
        break;
    }
    self->unk179C = cModel_getMeshPtr_14B730((cModel *)self, D_0042CAB0);
    cModelNode_hide(self->unk179C);
    cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CAB8));
    if (self->emNo == 0x251) {
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CAC8));
    }
    if (self->emNo == 0x265) {
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CAD0));
    }
    self->unk17C3 = 0;
    if (self->setData.flags & 0x20000000) {
        self->unk17C3 = 1;
        self->motionFlags |= 2;
    }
    if (self->emNo == EM_NO_TWIN_B) {
        if (irand() & 1) {
            cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CAD8));
            cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CAE0));
            self->motionFlags |= 2;
            self->unk17C3 = 1;
            self->emFlags |= 0x10000000;
        } else {
            cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CAE8));
            cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_0042CAF0));
            self->unk17C3 = 0;
            self->motionFlags &= ~2;
        }
    }
    switch (self->emNo) {
    case 0x215:
    case 0x242:
    case 0x243:
    case 0x244:
    case 0x256:
    case 0x25B:
        self->unk17C3 = 1;
        self->motionFlags |= 2;
        break;
    }
    /* (cOmWeapon *) here and below: func_0026AA30 returns the object as char * */
    if ((self->setData.flags & 0x1) && self->unk6EC == 0) {
        func_0026AB20(self, (cOmWeapon *)func_0026AA30(self, 0x361), 0x361);
    }
    if ((self->setData.flags & 0x2) && self->unk6EC == 0) {
        func_0026AB20(self, (cOmWeapon *)func_0026AA30(self, 0x362), 0x362);
    }
    if ((self->setData.flags & 0x4) && self->unk6EC == 0) {
        func_0026AB20(self, (cOmWeapon *)func_0026AA30(self, 0x363), 0x363);
    }
    if ((self->setData.flags & 0x10) && self->unk6EC == 0) {
        func_0026AB20(self, (cOmWeapon *)func_0026AA30(self, 0x368), 0x368);
    }
    if ((self->setData.flags & 0x20) && self->unk6EC == 0) {
        func_0026AB20(self, (cOmWeapon *)func_0026AA30(self, 0x3B7), 0x3B7);
    }
    if ((self->setData.flags & 0x8) && self->weapon366 == 0) {
        func_0026AB20(self, (cOmWeapon *)func_0026AA30(self, 0x366), 0x366);
    }
    if ((self->setData.flags & 0x40) && self->unk6EC == 0) {
        func_0026AB20(self, (cOmWeapon *)func_0026AA30(self, 0x379), 0x379);
    }
    if ((self->setData.flags & 0x80) && self->unk6EC == 0) {
        func_0026AB20(self, (cOmWeapon *)func_0026AA30(self, 0x380), 0x380);
    }
    self->fx2 = 0;
    self->fx3 = 0;
    self->fx4 = 0;
    self->fx6 = 0;
    self->weapon375 = 0;
    self->gotoEffect = 0;
    /* (int), (void *), (cOmBase *) below: the members keep the objects as int; cEm00 starts
     * with cOmBase's fields */
    switch (self->emNo) {
    case 0x205:
    case 0x207:
    case 0x224:
        self->fx2 = (int)func_0026AA30(self, 0x365);
        cOmBase_attachWeaponGripB((cOmBase *)self, (void *)self->fx2, 0);
        self->fx3 = (int)func_0026AA30(self, 0x365);
        cOmBase_attachWeaponGripB((cOmBase *)self, (void *)self->fx3, 1);
        break;
    case 0x225:
    case 0x24D:
        self->fx2 = (int)func_0026AA30(self, 0x37D);
        cOmBase_attachWeaponGripB((cOmBase *)self, (void *)self->fx2, 0);
        self->fx3 = (int)func_0026AA30(self, 0x37D);
        cOmBase_attachWeaponGripB((cOmBase *)self, (void *)self->fx3, 1);
        break;
    case 0x208:
        self->fx4 = (int)func_0026AA30(self, 0x367);
        SetOrientByType_26AF20(self, self->fx4, 0);
        break;
    case 0x21E:
        self->fx4 = (int)func_0026AA30(self, 0x36C);
        SetOrientByType_26AF20(self, self->fx4, 2);
        break;
    case 0x22F:
        self->fx4 = (int)func_0026AA30(self, 0x370);
        SetOrientByType_26AF20(self, self->fx4, 2);
        break;
    case 0x21B:
    case 0x22D:
        if (self->weapon366 == 0) {
            self->fx4 = (int)func_0026AA30(self, 0x37F);
            SetOrientByType_26AF20(self, self->fx4, 0xA);
        }
        break;
    case 0x276:
        self->fx4 = (int)func_0026AA30(self, 0x36E);
        SetOrientByType_26AF20(self, self->fx4, 4);
        break;
    case 0x217:
        self->fx6 = (int)func_0026AA30(self, 0x36F);
        SetOrientByType_26AF20(self, self->fx6, 5);
        if (self->fx6 != 0) {
            Obj1D00_ClearState_7((cOmBase *)self->fx6);
        }
        break;
    case 0x213:
        self->fx6 = (int)func_0026AA30(self, 0x37A);
        SetOrientByType_26AF20(self, self->fx6, 5);
        if (self->fx6 != 0) {
            Obj1D00_ClearState_7((cOmBase *)self->fx6);
        }
        break;
    case 0x260:
        self->fx4 = (int)func_0026AA30(self, 0x374);
        SetOrientByType_26AF20(self, self->fx4, 7);
        if (self->fx4 != 0) {
            cOmWeapon_setWing((cOmBase *)self->fx4);
        }
        break;
    }
    if (self->emNo == 0x224) {
        self->weapon375 = (cOmWeapon *)func_0026AA30(self, 0x375);
        SetOrientByType_26AF20(self, (int)self->weapon375, 8);
    }
    if (self->emNo == 0x209) {
        self->weapon375 = (cOmWeapon *)func_0026AA30(self, 0x377);
        func_0026AB20(self, self->weapon375, 0x377);
    }
    if (self->emNo == 0x21F) {
        self->weapon375 = (cOmWeapon *)func_0026AA30(self, 0x378);
        func_0026AB20(self, self->weapon375, 0x378);
    }
    self->weapon369 = 0;
    if (self->emNo == 0x252) {
        func_0026AB20(self, (cOmWeapon *)func_0026AA30(self, 0x369), 0x369);
    }
    self->weapon36D = 0;
    if (self->emNo == 0x223) {
        func_0026AB20(self, (cOmWeapon *)func_0026AA30(self, 0x36D), 0x36D);
    }
    self->unk17D4 = 4.0f;
    self->unk70C = 0;
    /* (cObj *), (char *): the member and parameter types */
    self->obj212 = 0;
    if (self->emNo == EM_NO_WEAPON_HOLDER) {
        cGameObj *obj = CreateObj(0x212, 0xFFFF);

        self->obj212 = (cObj *)obj;
        if (obj != 0) {
            if (cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta)) {
                cEm12_SetParent((char *)self->obj212, (char *)self, 2);
            } else {
                self->obj212 = 0;
            }
        }
    }
    self->obj27A = 0;
    if (self->emNo == 0x279) {
        cGameObj *obj = CreateObj(0x27A, 0xFFFF);

        self->obj27A = (cObj *)obj;
        if (obj != 0) {
            if (cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta)) {
                func_00283BE8((char *)self->obj27A, (char *)self, 2);
            } else {
                self->obj27A = 0;
            }
        }
    }
    self->obj253 = 0;
    if (self->emNo == 0x252) {
        cGameObj *obj = CreateObj(0x253, 0xFFFF);

        self->obj253 = (cObj *)obj;
        if (obj != 0) {
            if (cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta)) {
                cEm53_SetParent((char *)self->obj253, (char *)self, 2);
            } else {
                self->obj253 = 0;
            }
        }
        self->unk73C = 0;
        {
            cGameObj *obj = CreateObj(0x103, 0xFFFF);

            self->unk73C = (cObj *)obj;
            if (obj != 0) {
                cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta);
            }
        }
    }
    /* (int) on an object: the member keeps it as int */
    self->subA = 0;
    if (self->emNo == 0x264) {
        cGameObj *obj = CreateObj(0x263, 0xFFFF);

        self->subA = (int)obj;
        if (obj != 0) {
            if (cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta)) {
                cVec va;
                cVec vb;

                /* Here and below retail zeroes the vectors, then stores each component (0x206230 to
                 * 0x206260); without cVec_zero, 5882 for 5891 instructions. */
                cVec_zero(&va);
                cVec_zero(&vb);
                va.x = 0.0f;
                va.y = 0.5398f;
                va.z = 0.0f;
                vb.x = 0.0f;
                vb.y = 0.0f;
                vb.z = 0.0f;
                func_0027D1D0((char *)self->subA, (char *)self, 0x26, &va.x, &vb.x);
            } else {
                self->subA = 0;
            }
        }
    }
    self->unk744 = 0;
    if (self->emNo == 0x265) {
        cGameObj *obj = CreateObj(0x266, 0xFFFF);

        self->unk744 = obj;
        if (obj != 0) {
            if (cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta)) {
                cVec va;
                cVec vb;

                cVec_zero(&va);
                cVec_zero(&vb);
                va.x = 0.0f;
                va.y = 0.0f;
                va.z = 0.0f;
                vb.x = 0.0f;
                vb.y = 0.0f;
                vb.z = 0.0f;
                func_0027E6B8((char *)self->unk744, (char *)self, 0x20, &va.x, &vb.x);
            } else {
                self->unk744 = 0;
            }
        }
    }
    self->sub0 = 0;
    if (self->emNo == 0x26A) {
        cGameObj *obj = CreateObj(0x26B, 0xFFFF);

        self->sub0 = (int)obj;
        if (obj != 0) {
            if (cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta)) {
                cVec va;
                cVec vb;

                cVec_zero(&va);
                cVec_zero(&vb);
                va.x = 0.0f;
                va.y = 0.0f;
                va.z = 0.0f;
                vb.x = 0.0f;
                vb.y = 0.0f;
                vb.z = 0.0f;
                func_00280BE0((char *)self->sub0, (char *)self, 0x10, &va.x, &vb.x);
            } else {
                self->sub0 = 0;
            }
        }
    }
    self->sub1 = 0;
    if (self->emNo == 0x26A) {
        cGameObj *obj = CreateObj(0x26C, 0xFFFF);

        self->sub1 = (int)obj;
        if (obj != 0) {
            if (cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta)) {
                cVec va;
                cVec vb;

                cVec_zero(&va);
                cVec_zero(&vb);
                va.x = 0.0f;
                va.y = 0.0f;
                va.z = 0.0f;
                vb.x = 0.0f;
                vb.y = 0.0f;
                vb.z = 0.0f;
                func_00282F40((char *)self->sub1, (char *)self, 9, &va.x, &vb.x);
            } else {
                self->sub1 = 0;
            }
        }
    }
    self->sub2 = 0;
    if (self->emNo == 0x26A) {
        cGameObj *obj = CreateObj(0x26C, 0xFFFF);

        self->sub2 = (int)obj;
        if (obj != 0) {
            if (cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta)) {
                cVec va;
                cVec vb;

                cVec_zero(&va);
                cVec_zero(&vb);
                va.x = 0.0f;
                va.y = 0.0f;
                va.z = 0.0f;
                vb.x = 0.0f;
                vb.y = 0.0f;
                vb.z = 0.0f;
                func_00282F40((char *)self->sub2, (char *)self, 0xE, &va.x, &vb.x);
                func_002831A0((void *)self->sub2);
            } else {
                self->sub2 = 0;
            }
        }
    }
    self->obj257 = 0;
    if (self->emNo == 0x256) {
        if (self->actorId == 0x258) {
            self->obj257 = (cObj *)CreateObj(0x259, 0xFFFF);
        } else {
            self->obj257 = (cObj *)CreateObj(0x257, 0xFFFF);
        }
        if (self->obj257 != 0) {
            /* (cGameObj *): CreateObj's result, kept as cObj */
            cGameObj *obj = (cGameObj *)self->obj257;

            if (cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta)) {
                cEm57_SetParent((char *)self->obj257, (char *)self, 0x11);
            } else {
                self->obj257 = 0;
            }
        }
    }
    self->obj27F = 0;
    if (self->emNo == 0x27E) {
        cGameObj *obj = CreateObj(0x27F, 0xFFFF);

        self->obj27F = (cObj *)obj;
        if (obj != 0) {
            if (cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta)) {
                func_002844C0((char *)self->obj27F, (char *)self, 0x11);
            } else {
                self->obj27F = 0;
            }
        }
    }
    self->idleTimer = fRand0_1() * 5.0f * 30.0f + 150.0f;
    self->unk1720 = fRand0_1() * 5.0f * 30.0f + 150.0f;
    self->unk1724 = fRand0_1() * 5.0f * 30.0f + 150.0f;
    switch (self->emNo) {
    default:
        self->unk1869 = 0;
        break;
    case 0x275:
    case 0x276:
        self->unk1869 = 4;
        break;
    case 0x264:
    case 0x265:
        self->idleTimer = 0.0f;
        break;
    case 0x26A:
        self->idleTimer = 90.0f;
        break;
    }
    switch (self->emNo) {
    default:
        self->counterReady = 1;
        break;
    case 0x204:
    case 0x208:
    case 0x20B:
    case 0x213:
    case 0x218:
    case 0x21C:
    case EM_NO_TWIN_A:
    case EM_NO_TWIN_B:
    case EM_NO_TWIN_C:
    case 0x223:
    case 0x244:
    case 0x24F:
    case 0x252:
    case 0x256:
    case 0x25B:
    case 0x278:
    case 0x279:
    case 0x27E:
        self->counterReady = 3;
        break;
    case 0x21F:
        if (!(self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT)) {
            self->counterReady = 2;
            break;
        }
        /* fall through */
    case 0x202:
    case 0x203:
    case 0x20A:
    case 0x20F:
    case 0x241:
    case 0x245:
    case 0x247:
    case 0x264:
    case 0x265:
    case 0x26A:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
        self->counterReady = 0;
        break;
    case 0x205:
    case 0x206:
    case 0x207:
    case 0x209:
    case 0x20C:
    case 0x20D:
    case 0x210:
    case EM_NO_WEAPON_HOLDER:
    case 0x217:
    case 0x224:
    case 0x225:
    case 0x226:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x23A:
    case 0x242:
    case 0x243:
    case 0x246:
    case 0x24A:
    case 0x24B:
    case 0x24D:
    case 0x250:
    case 0x251:
    case 0x25A:
    case 0x260:
    case 0x275:
    case 0x276:
        self->counterReady = 2;
        break;
    }
    switch (self->emNo) {
    default:
        self->counterChance = 1;
        break;
    case 0x21F:
        if (!(self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT)) {
            self->counterChance = 2;
            break;
        }
        /* fall through */
    case 0x20F:
    case 0x260:
    case 0x264:
    case 0x265:
    case 0x26A:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
        self->counterChance = 0;
        break;
    case 0x204:
    case 0x205:
    case 0x206:
    case 0x207:
    case 0x208:
    case 0x209:
    case 0x20B:
    case 0x20C:
    case 0x20D:
    case 0x20E:
    case 0x210:
    case EM_NO_WEAPON_HOLDER:
    case 0x213:
    case 0x217:
    case 0x21C:
    case 0x224:
    case 0x226:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x23A:
    case 0x241:
    case 0x24A:
    case 0x24B:
    case 0x24F:
    case 0x250:
    case 0x251:
    case 0x252:
    case 0x256:
    case 0x25A:
    case 0x25B:
    case 0x275:
    case 0x276:
    case 0x278:
    case 0x279:
    case 0x27E:
        self->counterChance = 2;
        break;
    }
    self->unk17BA = 0;
    switch (self->emNo) {
    case 0x200:
    case 0x201:
    case 0x202:
    case 0x203:
    case 0x216:
    case 0x23B:
    case 0x240:
        self->unk17BA = 1;
        break;
    case 0x204:
    case 0x256:
    case 0x25B:
    case 0x27E:
        self->unk17BA = 3;
        break;
    case 0x21F:
        if (!(self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT)) {
            self->unk17BA = 2;
            break;
        }
        /* fall through */
    default:
        self->unk17BA = 0;
        break;
    case 0x213:
    case 0x214:
    case 0x215:
    case 0x217:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x23A:
    case 0x242:
    case 0x243:
    case 0x244:
    case 0x24A:
    case 0x24B:
    case 0x250:
    case 0x251:
    case 0x279:
        self->unk17BA = 2;
        break;
    }
    self->unk17BD = 0;
    switch (self->emNo) {
    default:
        self->unk17BD = 1;
        break;
    case 0x21F:
        if (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) {
            self->unk17BD = 0;
        } else {
            self->unk17BD = 2;
        }
        break;
    case 0x204:
    case 0x206:
    case 0x208:
    case 0x209:
    case 0x20B:
    case 0x20C:
    case 0x20D:
    case 0x20E:
    case 0x20F:
    case EM_NO_WEAPON_HOLDER:
    case 0x213:
    case 0x217:
    case 0x21C:
    case 0x225:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x23A:
    case 0x24A:
    case 0x24B:
    case 0x24D:
    case 0x24F:
    case 0x250:
    case 0x251:
    case 0x252:
    case 0x256:
    case 0x25A:
    case 0x25B:
    case 0x260:
    case 0x264:
    case 0x265:
    case 0x26A:
    case 0x275:
    case 0x276:
    case 0x27E:
        self->unk17BD = 2;
        break;
    }
    self->unk17BB = 1;
    switch (self->emNo) {
    case 0x21F:
        if (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) {
            self->unk17BB = 0;
            break;
        }
        /* fall through */
    default:
        self->unk17BB = 1;
        break;
    case 0x20F:
    case 0x210:
    case EM_NO_WEAPON_HOLDER:
    case 0x223:
    case 0x226:
    case 0x260:
    case 0x264:
    case 0x265:
    case 0x26A:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
    case 0x275:
    case 0x276:
        self->unk17BB = 0;
        break;
    }
    self->unk17BC = 0;
    switch (self->emNo) {
    case 0x200:
    case 0x201:
    case 0x202:
    case 0x203:
    case 0x216:
    case 0x23B:
    case 0x240:
    case 0x242:
        self->unk17BC = 1;
        break;
    case 0x204:
    case 0x213:
    case 0x217:
    case 0x225:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x23A:
    case 0x24A:
    case 0x24B:
    case 0x24D:
    case 0x250:
    case 0x251:
    case 0x25B:
    case 0x260:
        self->unk17BC = 2;
        break;
    }
    if (self->emNo == 0x218 && D_007474A0.room == 1) {
        self->counterReady = 0;
        self->counterChance = 0;
        self->unk17BA = 0;
        self->unk17BB = 0;
        self->unk17BC = 0;
    }
    switch (self->emNo) {
    case 0x208:
    case 0x20B:
    case 0x20E:
    case EM_NO_WEAPON_HOLDER:
    case 0x213:
    case 0x214:
    case 0x215:
    case 0x217:
    case 0x21C:
    case 0x250:
    case 0x251:
    case 0x252:
    case 0x256:
    case 0x260:
    case 0x264:
    case 0x265:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
    case 0x275:
    case 0x278:
    case 0x279:
    case 0x27E:
        cEm00_setNoLost(self);
        break;
    }
    switch (D_007474A0.room) {
    case 0x803:
    case 0x804:
    case 0x805:
        cEm00_setNoLost(self);
        break;
    }
    {
        int scaled = 0;

        self->unk76C = 1.0f;
        switch (self->emNo) {
        default:
        case 0x200:
        case 0x212:
        case 0x219:
        case 0x230:
        case 0x231:
        case 0x232:
        case 0x233:
        case 0x234:
        case 0x235:
        case 0x236:
        case 0x237:
        case 0x238:
        case 0x239:
        case 0x23C:
        case 0x23D:
        case 0x23E:
        case 0x23F:
        case 0x24E:
        case 0x253:
        case 0x254:
        case 0x255:
        case 0x257:
        case 0x258:
        case 0x259:
        case 0x25C:
        case 0x25D:
        case 0x25E:
        case 0x25F:
        case 0x261:
        case 0x262:
        case 0x263:
        case 0x266:
        case 0x267:
        case 0x268:
        case 0x269:
        case 0x26B:
        case 0x26C:
        case 0x26D:
        case 0x26E:
        case 0x26F:
        case 0x277:
        case 0x27A:
        case 0x27B:
        case 0x27C:
        case 0x27D:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x202:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x203:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x20A:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x20F:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x227:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x229:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x214:
            self->unk76C = 2.0f;
            scaled = 1;
            break;
        case 0x215:
            self->unk76C = 2.0f;
            scaled = 1;
            break;
        case 0x201:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x205:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x206:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x21A:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x20C:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x228:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x208:
            self->unk76C = 2.0f;
            scaled = 1;
            break;
        case 0x20B:
            self->unk76C = 2.0f;
            scaled = 1;
            break;
        case 0x21C:
            self->unk76C = 2.0f;
            scaled = 1;
            break;
        case 0x21E:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x245:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x22B:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x22C:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x22F:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x207:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x20D:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x21D:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x240:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x249:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x22E:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x24A:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x241:
            self->unk76C = 2.0f;
            scaled = 1;
            break;
        case 0x216:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x21B:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x242:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x24C:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x248:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x246:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x22A:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x22D:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x243:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x24B:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x210:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x225:
            self->unk76C = 1.65f;
            scaled = 1;
            break;
        case 0x24D:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x224:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x226:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x23A:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x204:
            self->unk76C = 2.0f;
            scaled = 1;
            break;
        case 0x244:
            self->unk76C = 4.0f;
            scaled = 1;
            break;
        case 0x247:
            self->unk76C = 2.0f;
            scaled = 1;
            break;
        case 0x24F:
            self->unk76C = 4.0f;
            scaled = 1;
            break;
        case 0x20E:
            self->unk76C = 2.0f;
            scaled = 1;
            break;
        case 0x213:
            self->unk76C = 3.0f;
            scaled = 1;
            break;
        case 0x217:
            self->unk76C = 2.0f;
            scaled = 1;
            break;
        case EM_NO_TWIN_A:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case EM_NO_TWIN_B:
            self->unk76C = 1.25f;
            scaled = 1;
            break;
        case EM_NO_TWIN_C:
            self->unk76C = 1.5f;
            scaled = 1;
            break;
        case 0x223:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x270:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x271:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x272:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x273:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case 0x274:
            self->unk76C = 1.0f;
            scaled = 1;
            break;
        case EM_NO_WEAPON_HOLDER:
            self->unk76C = 1.0f;
            break;
        case 0x209:
            self->unk76C = 1.5f;
            break;
        case 0x250:
            self->unk76C = 1.0f;
            break;
        case 0x251:
            self->unk76C = 1.0f;
            break;
        case 0x252:
            self->unk76C = 2.5f;
            scaled = 1;
            break;
        case 0x256:
            self->unk76C = 0.8f;
            break;
        case 0x260:
            self->unk76C = 1.0f;
            break;
        case 0x264:
            self->unk76C = 1.0f;
            break;
        case 0x265:
            self->unk76C = 1.0f;
            break;
        case 0x26A:
            self->unk76C = 1.0f;
            break;
        case 0x275:
            self->unk76C = 1.2f;
            break;
        case 0x276:
            self->unk76C = 1.8f;
            break;
        case 0x279:
            self->unk76C = 4.0f;
            break;
        case 0x218:
            self->unk76C = 6.0f;
            break;
        case 0x23B:
            self->unk76C = 0.0f;
            break;
        case 0x21F:
        case 0x25A:
        case 0x25B:
        case 0x278:
        case 0x27E:
            self->unk76C = 2.0f;
            break;
        }
        if (scaled) {
            switch (self->unk186B) {
            case 1:
                break;
            case 2:
                self->unk76C *= 1.2f;
                break;
            case 3:
                self->unk76C *= 1.4f;
                break;
            case 4:
                self->unk76C *= 1.6f;
                break;
            case 5:
                self->unk76C *= 1.9f;
                break;
            case 6:
                self->unk76C *= 2.1f;
                break;
            case 7:
                self->unk76C *= 2.3f;
                break;
            case 8:
                self->unk76C *= 2.5f;
                break;
            }
        }
    }
    if (self->emNo == 0x256 && self->unk186B == 8) {
        self->unk76C = 1.5f;
    }
    if (D_007474A0.room == 0x801) {
        self->unk76C = 1.0f;
    }
    if (self->emNo == 0x21F && (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT)) {
        self->unk76C = 1.0f;
    }

    if (gameWork_roomArea(&D_007474A0) == 0) {
        switch (self->emNo) {
        case 0x250:
            self->unk76C = 2.3f;
            break;
        case 0x251:
            self->unk76C = 2.3f;
            break;
        case 0x252:
            self->unk76C = 5.7f;
            break;
        case 0x260:
            self->unk76C = 1.2f;
            break;
        case 0x264:
            self->unk76C = 1.1f;
            break;
        case 0x265:
            self->unk76C = 1.0f;
            break;
        }
        /* GameFlag_test keeps the two bit tests apart (0x206ECC, 0x206ED8); with plain &
         * tests, 5888 for 5891 instructions */
        if ((GameFlag_test(D_00747A2C.flags59C, 0x8000)
             || GameFlag_test(D_00747A2C.flags59C, 0x4000))
            && D_00747A2C.room == 0x45 && self->emNo == 0x250) {
            self->unk76C = 1.0f;
        }
    }
    /* (cOmBase *), (cGameObj *) here and below: cEm00 starts with their fields */
    switch (self->emNo) {
    case 0x208:
    case 0x20B:
    case 0x20E:
    case EM_NO_WEAPON_HOLDER:
    case 0x213:
    case 0x214:
    case 0x215:
    case 0x217:
    case 0x23B:
    case 0x244:
    case 0x24F:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
    case 0x275:
    case 0x276:
    case 0x278:
    case 0x279:
        func_0013F558(&Cockpit->track, (cOmBase *)self);
        self->active = 1;
        break;
    case 0x21C:
        if (gameWork_roomArea(&D_007474A0) != 8) {
            func_0013F558(&Cockpit->track, (cOmBase *)self);
            self->active = 1;
        }
        break;
    case 0x21F:
        if (!(self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT)) {
            func_0013F558(&Cockpit->track, (cOmBase *)self);
        }
        self->active = 1;
        break;
    case 0x250:
        if (D_007474A0.room == 0x504) {
            break;
        }
    case 0x251:
    case 0x252:
    case 0x256:
    case 0x260:
    case 0x264:
    case 0x265:
    case 0x27E:
        Cockpit->bossBar.boss = (cGameObj *)self;
        self->unk615 = 1;
        break;
    case 0x26A:
        {
            cCockLastBossBar *bar = &Cockpit->lastBossBar;

            bar->boss = (cGameObj *)self;
            bar->flags &= ~1;
            bar->flag79 = 0;
            bar->flag7A = 0;
            bar->flag7B = 0;
            bar->flag7C = 0;
        }
        self->unk615 = 1;
        break;
    }
    self->take = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
    if (self->take != 0) {
        self->sphereId[4] = -1;
        switch (self->emNo) {
        default:
            self->sphereId[0] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 1), 0.0f, 0.0f, 0.0f, 0.4f);
            self->sphereId[1] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 3), 0.0f, 0.0f, 0.0f, 0.3f);
            self->sphereId[2] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x13), 0.0f, 0.0f, 0.0f, 0.3f);
            self->sphereId[3] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x17), 0.0f, 0.0f, 0.0f, 0.3f);
            break;
        case 0x223:
            self->sphereId[0] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 1), 0.0f, 0.0f, 0.0f, 0.3f);
            self->sphereId[1] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 2), 0.0f, 0.0f, 0.0f, 0.3f);
            self->sphereId[2] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 3), 0.0f, 0.0f, 0.0f, 0.3f);
            self->sphereId[3] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x22), 0.0f, 0.0f, 0.0f, 0.3f);
            self->sphereId[4] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 4), 0.0f, 0.0f, 0.0f, 0.5f);
            break;
        case 0x260:
            self->sphereId[0] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 1), 0.0f, 0.0f, 0.2f, 0.6f);
            self->sphereId[1] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 2), 0.0f, 0.0f, 0.2f, 0.6f);
            self->sphereId[2] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x13), 0.0f, 0.0f, 0.0f, 0.3f);
            self->sphereId[3] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x17), 0.0f, 0.0f, 0.0f, 0.3f);
            break;
        case 0x264:
            self->sphereId[0] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x25), 0.0f, 0.0f, 0.0f, 0.5f);
            self->sphereId[1] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0xA), 0.0f, 0.0f, 0.4f, 0.8f);
            self->sphereId[2] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x15), 0.0f, 0.0f, 0.0f, 0.5f);
            self->sphereId[3] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x1F), 0.0f, 0.0f, 0.0f, 0.5f);
            self->sphereId[4] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 2), 0.0f, -0.5f, 0.0f, 1.0f);
            break;
        case 0x265:
            self->sphereId[0] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 2), 0.0f, -0.3f, 0.0f, 0.7f);
            self->sphereId[1] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x13), 0.0f, -0.3f, 0.4f, 0.8f);
            self->sphereId[2] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x20), 0.0f, 0.0f, 0.0f, 0.7f);
            self->sphereId[3] = cEm00_takeSphere(
                self, self->mtx, 0.0f, 0.5f, -2.0f, 0.8f);
            self->sphereId[4] = cEm00_takeSphere(
                self, self->mtx, 0.0f, 0.5f, -3.0f, 0.6f);
            break;
        case 0x26A:
            self->sphereId[0] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x10), 0.0f, 0.2f, -0.01f, 0.14f);
            self->sphereId[1] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0x10), 0.0f, 0.2f, -0.12f, 0.14f);
            self->sphereId[2] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 9), 0.0f, 0.1f, 0.0f, 0.15f);
            self->sphereId[3] = cEm00_takeSphere(
                self, cEm00_childMtx(self, 0xE), 0.0f, 0.1f, 0.0f, 0.15f);
            self->take->flags |= 1;
            break;
        }
    }
    /* (cDamageUnit *) below: a give starts with a unit's fields */
    /* One block for all five volumes: with a block each the vectors get new stack slots, retail
     * reuses sp+0x80, 0x90 and 0xA0 (0x207B14 to 0x207CE4); so, 5898 for 5891 instructions. */
    {
        cVec ofs;
        cVec rot;
        cVec size;

        self->give[0].give = cDamageManage_CreateDamageGive(&D_00574380, 1, (cGameObj *)self);
        cVec_set4(&ofs, 0.0f, 1.3f, 0.75f, 1.0f);
        self->give[0].colIdx = cDamageUnit_AddDamageCollSphere(
            (cDamageUnit *)self->give[0].give, (const struct cMatrix *)self->mtx, &ofs, 0.5f);
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[0].give, 0);
        self->give[1].give = cDamageManage_CreateDamageGive(&D_00574380, 1, (cGameObj *)self);
        cVec_set4(&ofs, 0.0f, 1.3f, 0.75f, 1.0f);
        cVec_set4(&rot, 1.5707964f, 0.0f, 0.0f, 1.0f);
        self->give[1].colIdx = cDamageUnit_AddDamageCollCylinder(
            (cDamageUnit *)self->give[1].give, (const struct cMatrix *)self->mtx, &ofs, &rot,
            2.0f, 0.5f);
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[1].give, 0);
        self->give[2].give = cDamageManage_CreateDamageGive(&D_00574380, 1, (cGameObj *)self);
        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        self->give[2].colIdx = cDamageUnit_AddDamageCollSphere(
            (cDamageUnit *)self->give[2].give, (const struct cMatrix *)self->mtx, &ofs, 1.2f);
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[2].give, 0);
        self->give[3].give = cDamageManage_CreateDamageGive(&D_00574380, 1, (cGameObj *)self);
        cVec_set4(&ofs, 0.0f, 1.3f, 0.0f, 1.0f);
        cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        cVec_set4(&size, 1.0f, 0.5f, 1.0f, 1.0f);
        self->give[3].colIdx = func_001FD9D8(
            (cDamageUnit *)self->give[3].give, (const struct cMatrix *)self->mtx, &ofs, &rot,
            &size);
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 0);
        self->give[4].give = cDamageManage_CreateDamageGive(&D_00574380, 0, (cGameObj *)self);
        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        cVec_set4(&size, 1.0f, 0.5f, 1.0f, 1.0f);
        self->give[4].colIdx = func_001FD9D8(
            (cDamageUnit *)self->give[4].give, (const struct cMatrix *)self->mtx, &ofs, &rot,
            &size);
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[4].give, 0);
    }
    self->unk1710 = 0.0f;
    self->unk170C = 0.02f;
    {
        int i;

        for (i = 0; i < 2; i++) {
            self->unk754[i] = 0;
        }
    }
    Spawner_spawnChild((char *)self); /* (char *): the parameter's type */
    self->dropItem = 0xFFFF;
    self->unk1728 = 0.0f;
    self->unk17A4 = 0;
    self->unk17A8 = 0;
    self->unk17BE = 0;
    self->unk624 = 0;
    switch (self->emNo) {
    case 0x204:
    case 0x225:
    case 0x227:
    case 0x228:
    case 0x229:
    case 0x22A:
    case 0x22B:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x23A:
    case 0x243:
    case 0x244:
    case 0x24A:
    case 0x24B:
    case 0x24D:
    case 0x25A:
    case 0x25B:
        if (irand() & 1) {
            self->dropItem = 0x3C3;
        } else {
            self->dropItem = 0x9C1;
        }
        break;
    }
    if (self->emNo == 0x26A) {
        self->actorGroup &= ~0x40000000;
        cWorldLight_Init_SatanLight(&D_00604700, (int)self); /* (int): the parameter's type */
    }
    cVec_copy3(&self->keepPos, self->pos);
    self->unk1670 = self->rot.y;
    self->keepLength = 30.0f;
    self->unk172C = 450.0f;
    self->unk174C = 300.0f;
    self->unk617 = 0;
    self->unk1730 = 0.0f;
    self->splashed = 0;
    self->unk1750 = 0.0f;
    self->unk1754 = 0.0f;
    self->unk1758 = 0.0f;
    self->unk17BF = irand() % 3;
    self->unk770 = 0.0f;
    self->unk1718 = 0;
    self->unk17C0 = 0;
    self->unk1764 = 0.0f;
    self->unk1768 = 0.0f;
    self->unk16E0 = 0;
    if (self->emNo == 0x26A) {
        self->unk16E0 = 300;
        self->idleTimer = 2700.0f;
    }
    return 1;
}
