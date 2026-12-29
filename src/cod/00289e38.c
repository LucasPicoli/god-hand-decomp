/* sn-2.95.3-136 matched TU. */
/* 0x289E38, 1196 bytes, cEma5: the per-frame move: takes hits, runs the mode handler, fades the
 * enemy out when far, then keeps it in bounds and on the floor. */
#include "godhand/cEma5.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/capVu0.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"
#include "godhand/cVec.h"
#include "godhand/emPhaseTable.h"

/* Local: other files declare it on a void *, which a header prototype would clash with. */
extern void cObjBase_SetSeqEffect(cObjBase *self);

extern EmPhaseTable D_003C0468;        /* cEma5's per-mode handlers */

/* Ours: one step of the tint alpha, down (and hide at the end) when dist is over 900, else up. */
static __inline__ void fadeStep(cEma5 *self, float dist)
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

__attribute__((section(".text.func_00289E38")))
void func_00289E38(cEma5 *self)
{
    cVec pos;
    struct AK_HIT_INFO *wall;
    struct AK_HIT_INFO *floorInfo;

    if (D_00747A78 & GAMEFLAG_FREEZE)
        return;
    /* (float *): the helper takes the x of each position */
    self->playerDist = capVu0MagnitudeSqXZ(
        (float *)Getplayer()->pos, (float *)self->base.pos); /* (float *): as above */
    func_0028A2E8(self);
    self->flags &= ~0x10020;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 1);
    if (self->unk15AC > 0.0f)
        self->unk15AC -= self->base.speedRate;
    EM_PHASE_RUN(&D_003C0468, self, self->base.mode);
    /* (unsigned int): the signed ~CMODEL_F_SHOWN gives 298 for 299 instructions */
    self->base.objFlags &= ~(unsigned int)CMODEL_F_SHOWN;
    if (!(self->base.mode == 2 && self->base.phase == 1)) {
        if (self->playerDist > 900.0f && (self->flags & 1) && self->unk15F4)
            fadeStep(self, self->playerDist);
        else
            fadeStep(self, 0.0f);
    }
    CVEC_ZERO(pos);
    cVec_copy3(&pos, self->base.pos);
    if (self->playerDist > 900.0f && (self->flags & 1) && self->unk15F4) {
        cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    } else {
        /* (cObjBase *), (cModel *): an enemy starts with their fields */
        cObjBase_SetSeqEffect((cObjBase *)self);
        cModel_calcParts((cModel *)self);
        IK_InverseKinematics(self->base.ik, self);
        cModel_calcWorldParts((cModel *)self);
        func_0028AE18(self);
        cCollisionSolidManage_ChkHit(&D_00462FC0, &self->base);
        if (!(self->flags & 0x20)) {
            cVec hit;

            CVEC_ZERO(hit);
            if (ChkCollScrWall(&self->base, 0.4f, &hit, 0, &wall, 0, 0) != 0) {
                self->base.pos->x = hit.x;
                self->base.pos->z = hit.z;
            }
        }
        if (!(self->flags & 0x10000)) {
            float y = self->base.pos->y;
            cVec hit;

            CVEC_ZERO(hit);
            if (func_001329C0(&self->base, &hit, 0, &floorInfo, 10.0f) != 0)
                y = hit.y;
            self->unk15A8 -= self->unk15A4;
            self->base.pos->y += self->unk15A8;
            if (self->base.pos->y < y) {
                self->base.pos->y = y;
                self->unk15A8 = 0.0f;
            }
        }
    }
    {
        CVEC_TEMPS;

        /* vel = *pos - pos of before the collision work. cur is read before tmp_ is zeroed, as
         * retail does (0x28A258); with self->base.pos in the call: 9 words differ (of 299); with
         * CVEC_INIT_SUB, 12. */
        cVec *cur = self->base.pos;

        VU0_SQC2_VF0_MEM(&tmp_, 0);
        VU0_VSUB_XYZ_MEM(&tmp_, 0, cur, &pos);
        VU0_LQC2(4, &tmp_, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        cVec_copy3(&self->base.vel, &ret_);
    }
    cVec_copy3(&self->base.posA, self->base.pos);
}
