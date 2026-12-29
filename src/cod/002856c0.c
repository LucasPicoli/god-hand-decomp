/* sn-2.95.3-136 matched TU. */
#include "godhand/cEma2.h"
#include "godhand/cObjBase.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/player.h"
#include "godhand/vu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/gameWork.h"
#include "godhand/capVu0.h"
#include "godhand/emPhaseTable.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"

/* Local: other files declare it on a void *, which a header prototype would clash with. */
extern void cObjBase_SetSeqEffect(cObjBase *a0);
extern EmPhaseTable D_003C03E0;        /* cEma2's per-mode handlers, three entries */

/* Ours: one step of the tint alpha, down when dist is over 900 and up otherwise. Down starts
 * from at most 1.0 and is see-through; at 0.15 or below, alpha 0 and CMODEL_F_SHOWN instead
 * (0x2858E8..0x2859E0). Up is see-through until it reaches 1.0 (0x2859A0..0x2859EC). Retail
 * keeps the test of dist where the caller passes playerDist (0x2858E8). */
static __inline__ void cEma2_fadeStep(cEma2 *self, float dist)
{
    if (dist > 900.0f) {
        if (self->base.tint.w > 1.0f)
            self->base.tint.w = 1.0f;
        self->base.tint.w -= 0.1f;
        self->base.objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        if (self->base.tint.w <= 0.15f) {
            self->base.objFlags |= CMODEL_F_SHOWN;
            self->base.tint.w = 0.0f;
            self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
    } else {
        self->base.tint.w += 0.1f;
        if (self->base.tint.w >= 1.0f) {
            self->base.tint.w = 1.0f;
            self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        } else {
            self->base.objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        }
    }
}

/* cEma2's per-frame update, slot 0x448CF4 of its table D_00448CA0. Nothing while
 * GAMEFLAG_FREEZE is set (0x2856EC). It stores the player distance (0x28570C), runs the hit
 * reaction func_00285C58 (0x285710), clears flags 0x10022 (0x285730) and turns its collision on
 * (0x285734). unk15BC and unk15C0 count down by speedRate while above 0 (0x28573C..0x285780);
 * a target from func_00291010 within 10 units and pi of its facing sets unk15C0 to 150
 * (0x2857BC, 0x2857D8). It clears unk258 bit 31 (0x2857F8), runs the handler for its mode from
 * D_003C03E0 (0x28586C) and clears CMODEL_F_SHOWN (0x285884). Unless mode and phase are both
 * 2 (0x28589C), alpha fades out while the squared ground distance to the player is over 900,
 * flags bit 0 and unk1604 are set and flags bit 0x10 is clear (0x2858A4..0x2858E0), and fades
 * in otherwise; flags bit 0x10 puts alpha back to 1.0 (0x2859F0). unk623 sets CMODEL_F_SHOWN
 * (0x285A20). On the same far test (0x285A60..0x285A90) its collision goes off (0x285AA8);
 * otherwise it builds its parts and IK (0x285AB8..0x285AD4), runs func_002890A0 (0x285ADC) and
 * checks hits (0x285AE8). Then, unless flags 0x30 is set (0x285AF0), it is pushed out of walls
 * (0x285B24); and, unless flags 0x10000 is set (0x285B48), its fall speed unk15B8 drops by
 * unk15B4 and is added to pos.y, which stops at the floor func_001329C0 finds (0x285B7C..
 * 0x285BC8). vel is set to pos minus its value before this collision work (0x285BCC..0x285C00),
 * and posA to pos (0x285C24). */
__attribute__((section(".text.func_002856C0")))
void func_002856C0(cEma2 *self)
{
    cVec prev;
    cVec d;
    cVec v;
    struct AK_HIT_INFO *info;
    struct AK_HIT_INFO *info2;
    float floorY;

    if (D_00747A78 & GAMEFLAG_FREEZE)
        return;
    self->playerDist = capVu0MagnitudeSqXZ(&Getplayer()->pos->x, &self->base.pos->x);
    func_00285C58(self);
    self->flags &= ~(EMA2_F_SELF_HIT | 0x20 | 0x10000);
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 1);
    if (self->unk15BC > 0.0f)
        self->unk15BC -= self->base.speedRate;
    if (self->unk15C0 > 0.0f)
        self->unk15C0 -= self->base.speedRate;
    CVEC_COPY(prev, self->base.pos);
    if (func_00291010(&D_005864F0, &prev, self->base.rot.y, 10.0f, 3.1415927f, 0, 1, 0) != 0)
        self->unk15C0 = 150.0f;
    self->base.unk258 &= 0x7FFFFFFF;
    EM_PHASE_RUN(&D_003C03E0, self, self->base.mode);
    /* (unsigned int): the signed ~CMODEL_F_SHOWN gives 357 for 358 instructions */
    self->base.objFlags &= ~(unsigned int)CMODEL_F_SHOWN;
    if (self->base.mode != 2 || self->base.phase != 2) {
        if (self->playerDist > 900.0f && (self->flags & 1) && self->unk1604 != 0 &&
            !(self->flags & 0x10)) {
            cEma2_fadeStep(self, self->playerDist);
        } else {
            cEma2_fadeStep(self, 0.0f);
        }
        if (self->flags & 0x10) {
            self->base.tint.w = 1.0f;
            self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
    }
    if (self->unk623 != 0)
        self->base.objFlags |= CMODEL_F_SHOWN;
    CVEC_ZERO(prev);
    cVec_copy3(&prev, self->base.pos);
    if (self->playerDist > 900.0f && (self->flags & 1) && self->unk1604 != 0 &&
            !(self->flags & 0x10)) {
        cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    } else {
        /* (cObjBase *), (cModel *): cGameObj starts with cObjBase's fields (cGameObj.h:100),
         * which start with cModel's (cObjBase.h:102, cObj.h:33) */
        cObjBase_SetSeqEffect((cObjBase *)self);
        cModel_calcParts((cModel *)self);
        IK_InverseKinematics(self->base.ik, self);
        cModel_calcWorldParts((cModel *)self);
        func_002890A0(self);
        cCollisionSolidManage_ChkHit(&D_00462FC0, &self->base);
        if (!(self->flags & 0x30)) {
            CVEC_ZERO(d);
            if (ChkCollScrWall(&self->base, 0.4f, &d, 0, &info, 0, 0) != 0) {
                self->base.pos->x = d.x;
                self->base.pos->z = d.z;
            }
        }
        if (!(self->flags & 0x10000)) {
            floorY = self->base.pos->y;
            CVEC_ZERO(d);
            if (func_001329C0(&self->base, &d, 0, &info2, 10.0f) != 0)
                floorY = d.y;
            self->unk15B8 -= self->unk15B4;
            self->base.pos->y += self->unk15B8;
            if (self->base.pos->y < floorY) {
                self->base.pos->y = floorY;
                self->unk15B8 = 0.0f;
            }
        }
    }
    /* vel = *pos - prev through v and d. With pos written in the call, not through a_: 9 words of
     * 358 differ. */
    {
        cVec *a_ = self->base.pos;
        VU0_SQC2_VF0_MEM(&v, 0);
        VU0_VSUB_XYZ_MEM(&v, 0, a_, &prev);
        VU0_LQC2(4, &v, 0);
        VU0_SQC2_MEM(4, &d, 0);
    }
    cVec_copy3(&self->base.vel, &d);
    cVec_copy3(&self->base.posA, self->base.pos);
}
