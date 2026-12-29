/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, 329 words differ (of 334). */
extern "C" {

/* cEmManage.h and cCollisionSolid.h come before cSnd.h: cSnd.h's cVecQuad gives struct cVec
 * 16-byte alignment in C++, and their size checks fail after it. */
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/cEmManage.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmGiveTake.h"
#include "godhand/angle.h"
#include "godhand/mtx.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/vu0.h"

/* No header prototype: many files declare it themselves. */
extern int cOmBase_checkDamage(cOmBase *self, cDamageTake *take);

/* Mode 0 of the object (D_003BDD98), stepped by phase (0x1B8A7C..0x1B8AB0):
 * - 0: SetEffect id 0x13 following itself, home = pos, timer 90 when launched is 0 (and
 *   launched is set), else 180 (0x1B8AC0..0x1B8B14); phase 1, then on into it.
 * - 1: while the timer is above 0 it counts down (0x1B8C64). After that it waits while bit 0 of
 *   flags2 is clear (0x1B8B3C). Then it starts sound 0x1A, takes as target (0, 0, 4) turned by
 *   the player's rot.y, plus the player's pos, plus fRand1_1 * 8 in x and in z, adds
 *   func_002DA7A8(pos, target, rot.y) to rot.y, sets vel with cOmBase_calcParabolaVector
 *   (0x1B8B68..0x1B8C30), turns its take on if it has one (0x1B8C40), timer 15, phase 2.
 * - 2: when cOmBase_checkDamage returns 1 (0x1B8C80), vel = knock * 0.08, vel.y gains
 *   0.099999994 and the take goes off (0x1B8C88..0x1B8CF8). It moves by vel * speed rate and
 *   vel.y falls by 0.01 * rate (0x1B8D00..0x1B8D64). With the timer above 0 it only counts down
 *   (0x1B8F24). Else it lands when ChkLine from posA to pos hits, or when it is more than 10
 *   below the player (0x1B8D68..0x1B8DFC; the hit point is then pos): the sound stops,
 *   KillEffect, the give goes on at the hit point if there is one, sounds 0x5B and 0x17,
 *   SetEffectPos 0x14, the take goes off if there is one, pos = home, timer 2, phase 3
 *   (0x1B8E08..0x1B8F20). Not landed, nothing more (0x1B8E00).
 * - 3: once the timer is 0 or less, phase 0 and the give off if there is one
 *   (0x1B8F30..0x1B8F4C); the timer counts down on every call (0x1B8F54).
 * Other phases do nothing (0x1B8A98, 0x1B8AB0).
 * (cObj *)self: cOmBase begins with cObj's fields (cGameObj.h, cObjBase.h, cObj.h).
 * (cDamageUnit *): a give and a take begin with the unit's fields (CDAMAGE_UNIT_FIELDS). */
__attribute__((section(".text.func_001B8A50")))
void func_001B8A50(cOmGiveTake *self)
{
    switch (self->base.phase) {
    case 0:
        /* (cObj *): see the upcast note above */
        SetEffect(0, 0x13, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        cVec_copy3(&self->home, self->base.pos);
        if (self->launched == 0) {
            self->timer = 90;
            self->launched = 1;
        } else {
            self->timer = 180;
        }
        self->base.step = 0;
        self->base.phase = 1;
        self->base.stepArg = 0;
    case 1:
        if (self->timer <= 0) {
            /* long from an unsigned read: retail loads flags2 with lwu (0x1B8B34). Without the
             * cast, 1 word differs (of 334). cOmGiveTake_init clears this bit
             * (OM_F2_HIT_OFF, 00129430.c). */
            long f2 = (unsigned int)self->base.flags2;

            if ((f2 & 1) == 0) {
                break;
            }
            /* (cObj *): the same upcast */
            self->se = cSnd_SeCall_2CBA48(sndSys(), 2, 0x1A, (cObj *)self, 0, 0, 0, 0);
            {
                cVec target;

                CVEC_INIT_XYZ(target, 0.0f, 0.0f, 4.0f);
                VecRotY(&target, &target, Getplayer()->rot.y);
                CVEC_ADD_TO(target, Getplayer()->pos);
                target.x += fRand1_1() * 8.0f;
                target.z += fRand1_1() * 8.0f;
                self->base.rot.y += func_002DA7A8(&self->base.pos->x, &target.x, self->base.rot.y);
                cOmBase_calcParabolaVector(&self->base, &self->vel, self->base.pos, &target, 1.0f,
                                           -0.01f);
            }
            if (self->take != 0) {
                cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 1);
            }
            self->timer = 15;
            self->base.phase = 2;
            self->base.step = 0;
            self->base.stepArg = 0;
        } else {
            self->timer--;
        }
        break;
    case 2: {
        float rate;

        if (cOmBase_checkDamage(&self->base, self->take) == 1) {
            {
                CVEC_TEMPS;

                /* ret_ = knock * 0.08. Each block has its own return slot and temporary: one
                 * pair for the whole of case 2 makes 335 instructions for 334. */
                CVEC_INIT_MUL_S(ret_, &self->base.knock, 0.08f);
                cVec_copy3(&self->vel, &ret_);
            }
            self->vel.y += 0.099999994f;
            cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 0);
        }
        rate = cEmManage_GetSpeedRate(&D_005864F0);
        {
            CVEC_TEMPS;

            /* ret_ = vel * rate. The last copy is one statement: with CVEC_INIT_MUL_S(ret_,
             * &self->vel, rate) here, 8 words differ (of 334). */
            CVEC_COPY(tmp_, &self->vel);
            CVEC_MUL_SCALAR(tmp_, rate);
            VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
            CVEC_ADD_TO(*self->base.pos, &ret_);
        }
        self->vel.y += rate * -0.01f;
        if (self->timer <= 0) {
            cVec hit;
            int landed;

            CVEC_ZERO(hit);
            landed = 0;
            if (ChkLine(&self->base.posA, self->base.pos, &hit, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1)
                != 0) {
                landed = 1;
            }
            if (Getplayer()->pos->y - 10.0f > self->base.pos->y) {
                cVec_copy3(&hit, self->base.pos);
                landed = 1;
            }
            if (landed == 1) {
                cSnd_SeStop(sndSys(), self->se);
                KillEffect(self, 0, 2);
                if (self->give != 0) {
                    cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give, &hit);
                    cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 1);
                }
                /* (cGameObj *): upcast; (char *): the virtual call's delta is in bytes */
                cSnd_SeCall(sndSys(), 0, 0x5B,
                            &cGameObj_vt((cGameObj *)self)->lockOn((char *)self +
                                /* (cGameObj *): the same upcast */
                                cGameObj_vt((cGameObj *)self)->lockOnDelta)->x, 0, 0);
                /* (cGameObj *), (char *): as above */
                cSnd_SeCall(sndSys(), 2, 0x17,
                            &cGameObj_vt((cGameObj *)self)->lockOn((char *)self +
                                /* (cGameObj *): the same upcast */
                                cGameObj_vt((cGameObj *)self)->lockOnDelta)->x, 0, 0);
                SetEffectPos(0, 0x14, 0, &hit, 1.0f, -1);
                if (self->take != 0) {
                    cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 0);
                }
                cVec_copy3(self->base.pos, &self->home);
                self->base.phase = 3;
                self->base.step = 0;
                self->base.stepArg = 0;
                self->timer = 2;
            }
        } else {
            self->timer--;
        }
        break;
    }
    case 3:
        if (self->timer <= 0) {
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
            if (self->give != 0) {
                cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 0);
            }
        }
        self->timer--;
        break;
    }
}
}
