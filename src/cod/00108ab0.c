/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/gameWork.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageManage.h"
#include "godhand/cEmManage.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cHeatSys.h"
#include "godhand/cScenario.h"
#include "godhand/DispMgr.h"
#include "godhand/cModelFn.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/pl00Fn.h"
#include "godhand/emPhaseTable.h"
#include "godhand/effectPos.h"
#include "godhand/debugPrint.h"
#include "godhand/cObjBaseFn.h"

/* The player's per-frame update: read the two sticks and the pad buttons, count down the frame
 * timers, set the speed scale unk600 by level, pick the enemy at unk690, run the handler of the
 * current mode from D_003BD0B8, keep the player against walls and on the floor, lower child part 0
 * with the ground's slope, and pass hp and vital to the save. */
__attribute__((section(".text.func_00108AB0")))
void func_00108AB0(pl00 *self)
{
    cVec dir;
    CVEC_TEMPS;
    cVec unit;
    struct AK_HIT_INFO *wall;
    struct AK_HIT_INFO *ground;
    float prev;
    int ok;
    float b;
    int btn;
    float y;
    float k;
    unsigned char lv;
    int flags;
    cOmBase *child;
    if (GAMEWORK_AT(flags5D8) < 0)
        return;
    if (cDamageManage_CkHitStop(&D_00574380) != 0)
        return;
    prev = self->unk60C;
    self->unk60C = D_007474A0.axis[0] * D_007474A0.axis[0]
                   + D_007474A0.axis[1] * D_007474A0.axis[1];
    b = self->unk604 = capVu0Atan2(-D_007474A0.axis[0], D_007474A0.axis[1]);
    if (b < 0.0f)
        b = -b;
    self->unk608 = b;
    if (prev <= 100.0f && self->unk60C > 100.0f)
        self->unk61C = 1;
    else
        self->unk61C = 0;
    if (prev <= 10000.0f && self->unk60C > 10000.0f)
        self->unk61D = 1;
    else
        self->unk61D = 0;
    if (self->unk60C > 100.0f)
        self->unk61F = 1;
    else
        self->unk61F = 0;
    prev = self->unk618;
    self->unk618 = D_007474A0.axis[2] * D_007474A0.axis[2]
                   + D_007474A0.axis[3] * D_007474A0.axis[3];
    b = self->unk610 = capVu0Atan2(-D_007474A0.axis[2], D_007474A0.axis[3]);
    if (b < 0.0f)
        b = -b;
    self->unk614 = b;
    if (prev <= 100.0f && self->unk618 > 100.0f)
        self->unk61E = 1;
    else
        self->unk61E = 0;
    if (self->unk618 > 100.0f)
        self->unk620 = 1;
    else
        self->unk620 = 0;
    if (self->unk5F8 != 0)
        self->unk5F8--;
    else
        self->unk5F4 = 0;
    if (self->unk626 != 0)
        self->unk626--;
    if (self->unk621 != 0)
        self->unk621--;
    if (self->unk622 != 0)
        self->unk622--;
    if (self->unk623 != 0)
        self->unk623--;
    if (self->unk624 != 0)
        self->unk624--;
    if (self->unk625 != 0)
        self->unk625--;
    if (self->unk627 != 0)
        self->unk627--;
    if (self->unk628 != 0)
        self->unk628--;
    if (self->unk15D0 != 0.0f)
        self->unk15D0 -= 1.0f;
    self->clothPush = 0.0f;
    if (self->unk5FC != 0) {
        self->unk5FC--;
        if (self->unk5FC <= 0)
            KillEffect(Getplayer(), 5, 2);
    }
    {
        GameWork *g = &D_007474A0;  /* retail forms its address to read room (0x108E24) */

        lv = ROOM_AREA(g->room);
    }
    if ((D_00569B70.data->flags & 0x4000000) || D_003C2F84->extraGame != 0)
        lv = D_005864F0.unk5B4;
    self->unk600 = 1.0f;
    switch (lv) {
    case 1:
        break;
    case 2:
        self->unk600 = 1.2f;
        break;
    case 3:
        self->unk600 = 1.4f;
        break;
    case 4:
        self->unk600 = 1.6f;
        break;
    case 5:
        self->unk600 = 1.8f;
        break;
    case 6:
        self->unk600 = 2.0f;
        break;
    case 7:
        self->unk600 = 2.2f;
        break;
    case 8:
        self->unk600 = 2.4f;
        break;
    }
    if (D_007474A0.padBtn & 0x80)
        self->unk621 = 3;
    if (D_007474A0.padBtn & 0x10)
        self->unk622 = 3;
    if (D_007474A0.padBtn & 0x20)
        self->unk625 = 3;
    if (D_007474A0.padBtn & 0x40)
        self->unk623 = 3;
    if (D_007474A0.padBtn & 0x8)
        self->unk624 = 3;
    if (D_007474A0.language == 0)
        btn = D_007474A0.padBtn & 0x40;
    else
        btn = D_007474A0.padBtn & 0x10;
    if (btn != 0)
        self->unk626 = 3;
    if (self->unk61D != 0 && self->unk608 < 1.0471976f) {
        if (self->unk628 != 0) {
            self->unk628 = 0;
            self->unk627 = 2;
        } else {
            self->unk628 = 10;
        }
    }
    cEm00_updateSlotCooldown((struct EmSlotObj *)self);
    CVEC_ZERO(dir);
    CVEC_SET_SUB(dir, &D_005CAFF0->target, &D_005CAFF0->eye);
    {
        float dz = dir.z;           /* retail loads z before x (0x109064, 0x10906C) */

        self->unk15F8 = capVu0Atan2(dir.x, dz);
    }
    if (self->unk61F != 0)
        self->unk15FC = Adjust_theta(self->unk15F8 + self->unk604);
    printf_2E0D60(8, 0x10, 0x28, 0x118, 0, 0x19, D_0041B900, self->unk15F8);
    printf_2E0D60(8, 0x10, 0x28, 0x12C, 0, 0x19, D_0041B910, self->unk15FC);
    if (self->unk648 != 0)
        self->unk648--;
    if (self->unk1600 != 0)
        self->unk1600--;
    if (self->unk1601 != 0)
        self->unk1601--;
    if (self->unk1602 != 0)
        self->unk1602--;
    if (self->comboTimer != 0)
        self->comboTimer--;
    if (self->unk1618 != 0)
        self->unk1618--;
    if (self->unk1603 != 0)
        self->unk1603--;
    func_00124C30((char *)self, 0);
    if (self->unk690 != 0) {
        CVEC_COPY(ret_, self->base.pos);
        self->unk690 = func_00291010(&D_005864F0, &ret_, self->base.rot.y, 26.0f, 0.61086524f,
                                     0, 0, 0);
        if (self->unk690 == 0) {
            CVEC_COPY(ret_, self->base.pos);
            self->unk690 = func_00291010(&D_005864F0, &ret_, self->base.rot.y, 10.0f,
                                         3.1415927f, 0, 0, 0);
        }
    } else {
        CVEC_COPY(ret_, self->base.pos);
        self->unk690 = func_00291010(&D_005864F0, &ret_, self->base.rot.y, 24.0f, 0.5235988f,
                                     0, 0, 0);
        if (self->unk690 == 0) {
            CVEC_COPY(ret_, self->base.pos);
            self->unk690 = func_00291010(&D_005864F0, &ret_, self->base.rot.y, 8.0f,
                                         3.1415927f, 0, 0, 0);
        }
    }
    if (self->unk5D8 == 4) {
        self->unk15F0 = D_003BD46C;
    } else {
        self->unk15F0 = D_003BD468;
    }
    func_00123460(self);
    func_00109928(self);
    self->unk15F4 &= 0xFE000076;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 1);
    self->base.objFlags &= ~0x10000;
    DmgObj_stopDamageVolumes((struct DmgObj *)self);
    self->unk1610 = 1.0f;
    EM_PHASE_RUN(&D_003BD0B8, self, self->base.mode);
    if (D_005CB000.mode != 0)
        self->base.hitFlash = 5.0f;
    if (self->damage != 0) {
        if (self->unk1603 != 0) {
            cDamageUnit_SetDamageCollActive_1FD610((char *)self->damage, self->unk67C[0], 0);
            cDamageUnit_SetDamageCollActive_1FD610((char *)self->damage, self->unk67C[1], 0);
            cDamageUnit_SetDamageCollActive_1FD610((char *)self->damage, self->unk67C[2], 0);
        } else {
            cDamageUnit_SetDamageCollActive_1FD610((char *)self->damage, self->unk67C[0], 1);
            cDamageUnit_SetDamageCollActive_1FD610((char *)self->damage, self->unk67C[1], 1);
            cDamageUnit_SetDamageCollActive_1FD610((char *)self->damage, self->unk67C[2], 1);
        }
    }
    FxObj_updateStateEffect((struct FxObj *)self);
    func_001236E8(self);
    func_00123908(self);
    CVEC_ZERO(ret_);
    CVEC_ASSIGN(ret_, self->base.pos);
    cCollisionSolidManage_ChkHit(&D_00462FC0, &self->base);
    flags = self->unk15F4;
    ok = 1;
    if (flags & 0x1000)
        ok = 0;
    if (flags & 0x2000)
        ok = 0;
    if (ok) {
        CVEC_ZERO(tmp_);
        if (ChkCollScrWall(&self->base, 0.4f, &tmp_, (flags & 0x80) ? 0x224 : 0x200, &wall,
                           0, 0) != 0) {
            self->base.pos->x = tmp_.x;
            self->base.pos->z = tmp_.z;
        }
    }
    self->base.groundKind = 0;
    self->base.unk480.x = 0.0f;
    self->base.unk480.y = 1.0f;
    self->base.unk480.z = 0.0f;
    if (!(self->unk15F4 & 0x80)) {
        y = self->base.pos->y;
        CVEC_ZERO(tmp_);
        if (func_001329C0(&self->base, &tmp_, &self->base.unk480, &ground, 20.0f) != 0) {
            y = tmp_.y;
            self->base.groundKind = ground->kind;
        } else {
            self->base.unk480.y = 1.0f;
            self->base.unk480.x = 0.0f;
            self->base.unk480.z = 0.0f;
        }
        /* Retail has both copies of the fall step (0x10958C and 0x1095B4). */
        if (self->unk1608 == 0.0f) {
            if (self->base.pos->y < y + 0.4f) {
                self->base.pos->y = y;
                self->unk1608 = 0.0f;
            } else {
                self->unk1608 -= self->unk1604;
                self->base.pos->y += self->unk1608;
            }
        } else {
            self->unk1608 -= self->unk1604;
            self->base.pos->y += self->unk1608;
        }
        if (self->base.pos->y < y) {
            self->base.pos->y = y;
            self->unk1608 = 0.0f;
        }
    }
    cObjBase_SetSeqEffect((cObjBase *)self);
    self->base.unk258 &= 0x7FFFFFFF;
    if ((self->base.seqFlags & 0x404) || (self->unk15F4 & 0x80))
        self->base.unk258 |= 0x80000000;
    self->base.unk258 &= 0xBFFFFFFF;
    if (self->unk15F4 & 0x40000)
        self->base.unk258 |= 0x40000000;
    /* (int *): retail stores the count, which nothing reads, in tmp_'s slot (0x109668). With an int
     * of its own the compiler drops the store: 924 for 925 instructions. */
    child = cGameObj_childAt(&self->base, (int *)&tmp_, 0);
    if (child != 0) {
        cVec_unitOf(&unit, &self->base.unk480);
        VU0_LQC2(4, &unit, 0);
        VU0_SQC2_MEM(4, &tmp_, 0);
        CVEC_PUT(&self->base.unk480, tmp_);
        k = (1.0f - self->base.unk480.y) * 1.2f * 0.5f;
        if (k > 0.06f)
            k = 0.06f;
        if (self->base.seqFlags & 0xC)
            k = 0.0f;
        D_003BD470 = D_003BD470 * 0.85f + k * 0.15f;
        if (D_003BD470 < 0.0f)
            D_003BD470 = 0.0f;
        child->anchor->y -= D_003BD470;
    }
    cModel_calcParts((struct cModel *)self);
    IK_InverseKinematics(self->base.ik, self);
    cModel_calcWorldParts((struct cModel *)self);
    func_00123160(self);
    /* vel = *pos - ret_, the position before the collision checks; unit is the temporary. */
    VU0_ZERO_VSUB_XYZ_MEM(&unit, 0, self->base.pos, &ret_);
    VU0_LQC2(4, &unit, 0);
    VU0_SQC2_MEM(4, &tmp_, 0);
    cVec_copy3(&self->base.vel, &tmp_);
    cVec_copy3(&self->unk630, &self->base.posA);
    cVec_copy3(&self->base.posA, self->base.pos);
    ClearLinkedTarget_12CC00((char *)self);
    cCoreSave_updateVitalMax(&D_00569B70);
    self->base.hpMax = cCoreSave_getVitalMax(&D_00569B70);
    cCoreSave_setVital(&D_00569B70, self->base.hp);
    cHeatSys_UpdateHeatMax(&D_005CB000, 120.0f);
    if (self->sub698 != 0 || self->sub6A0 != 0)
        cCockPrintData_setMode(&Cockpit->gold, 1);
    switch (cCoreSave_getCostumeNo(&D_00569B70)) {
    case 4:
    case 5:
        self->clothPush = 0.0f;
        break;
    }
}

