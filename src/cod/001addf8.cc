/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmBase.h"
#include "godhand/cOmOpenClose.h"
#include "godhand/cVec.h"
#include "godhand/cVecOps.h"
#include "godhand/cVecType.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
/* cSnd.h after cEmManage.h: its aligned cVecQuad typedef changes cVec under SN C++. */
#include "godhand/cSnd.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/angle.h"
#include "godhand/gameWork.h"
#include "godhand/vu0.h"

/* 1 while m is in mode 0, phase 0 with its timer run out. A helper is our guess; the long flag
 * masked at the test is cOmBase_inRange's form (andi 0xFF). */
static __inline__ long cOmOpenClose_isIdle(const cOmOpenClose *m)
{
    long idle = 0;

    if (m->base.mode == 0 && m->base.phase == 0) {
        int clear = m->timer == 0;

        idle = clear;
    }
    return idle;
}

/* The pair's per-frame update: stop its sound outside step 2, measure the player against the two
 * members, turn toward the player and start the picked member's attack, and hand over to the
 * other one in step 3. */
__attribute__((section(".text.func_001ADDF8")))
void func_001ADDF8(cOmOpenClosePair *self)
{
    cVecOp memberPos[2];
    cVecOp dir;
    cVec ret_;
    float turn;
    int frame0[3];
    int frame1[3];
    if (self->se != 0 && (self->base.step != 2 || func_001AE630((char *)self) != 0)) {
        cSnd_SeStop(&D_005FEE00, self->se);
        self->se = 0;
    }
    self->unk60C = 0;
    if (Getplayer()->hp <= 0)
        return;
    if (cEmManage_CkPlSorry(&D_005864F0) != 0)
        return;
    if (cEmManage_CkPlCatched(&D_005864F0) != 0)
        return;
    if (GAMEWORK_AT(flags5E4) & 0x1000000)
        return;
    if (func_001AE630((char *)self) != 0)
        return;
    if (!(self->flags & 0x40000000)) {
        if (self->playerDistSq > 90.0f && (self->flags & 0x20000000))
            self->base.step = 3;
    }
    if (self->base.step < 3) {
        self->playerDistSq = capVu0MagnitudeSqXZ(&Getplayer()->pos->x, &self->base.pos->x);
        if (self->playerDistSq > 500.0f) {
            self->base.step = 0;
        } else {
            if (self->member[0] != 0 && self->member[0]->flags >= 0) {
                cOmBase *child = cOmBase_childAt(&self->member[0]->base, frame0, 1);
                cVec_set4(&ret_, ((cParts *)child)->mtx[12], ((cParts *)child)->mtx[13],
                          ((cParts *)child)->mtx[14], 1.0f);
                cVec_copy3(&memberPos[0], &ret_);
                self->memberDistSq[0] = capVu0MagnitudeSqXZ(&Getplayer()->pos->x, &memberPos[0].x);
            } else {
                self->memberDistSq[0] = 5000.0f;
            }
            if (self->member[1] != 0 && self->member[1]->flags >= 0) {
                cOmBase *child = cOmBase_childAt(&self->member[1]->base, frame1, 1);
                cVec_set4(&ret_, ((cParts *)child)->mtx[12], ((cParts *)child)->mtx[13],
                          ((cParts *)child)->mtx[14], 1.0f);
                cVec_copy3(&memberPos[1], &ret_);
                self->memberDistSq[1] = capVu0MagnitudeSqXZ(&Getplayer()->pos->x, &memberPos[1].x);
            } else {
                self->memberDistSq[1] = 5000.0f;
            }
            if (self->memberDistSq[0] <= self->memberDistSq[1])
                self->cur = 0;
            else
                self->cur = 1;
        }
    }
    switch (self->base.step) {
    case 0:
        if (self->playerDistSq < 500.0f) {
            self->cur = 0;
            self->base.step++;
        }
        break;
    case 1: {
        cVec_copy3(&dir, &self->member[self->cur]->base.rot);
        turn = Turn_dest(&self->base.pos->x, dir.y, &Getplayer()->pos->x, 3.14159265f);
        /* Retail tests the member twice (0x1AE1F8, 0x1AE214). */
        if (absf(turn) > 0.0872664601f
            || !(cOmOpenClose_isIdle(self->member[self->cur]) & 0xFF)) {
            self->base.step = 2;
        } else if (cOmOpenClose_isIdle(self->member[self->cur]) & 0xFF) {
            cGameObj_setState((struct cGameObj *)self->member[self->cur], 1, 0,
                              func_001AE700(self));
            self->base.step = 2;
        }
        break;
    }
    case 2:
        if (self->se == 0)
            self->se = cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x7D, (struct cObj *)self, 0, 0, 0, 0);
        cVec_copy3(&dir, &self->member[self->cur]->base.rot);
        {
            const cVec *playerPos = Getplayer()->pos;    /* kept in s0, 0x1AE2C8 */
            turn = Turn_dest(&self->base.pos->x, dir.y, &playerPos->x,
                             cGameObj_getLevelSpeedScale((cGameObj *)self));
            self->base.rot.y = Adjust_theta(self->base.rot.y + turn);
        }
        {
            turn = Turn_dest(&self->base.pos->x, dir.y, &Getplayer()->pos->x, 3.14159265f);
            if (absf(turn) < 0.0872664601f) {
                if (cOmOpenClose_isIdle(self->member[self->cur]) & 0xFF)
                    cGameObj_setState((struct cGameObj *)self->member[self->cur], 1, 0,
                                      func_001AE700(self));
            }
        }
        break;
    case 3:
        self->flags |= 0x40000000;
        if (self->member[self->cur ^ 1] != 0 && self->member[self->cur ^ 1]->flags >= 0) {
            cOmOpenClose *m = self->member[self->cur];
            if (m->base.mode == 0 && m->base.phase != 0)
                cGameObj_setState((struct cGameObj *)m, 2, 0, m->base.stepArg);
            cGameObj_setPhase((struct cGameObj *)self->member[self->cur ^ 1], 0, 3, 0);
            self->base.stepArg = 0;
            self->cur ^= 1;
            self->base.step++;
        } else {
            cOmOpenClose *m = self->member[self->cur];
            if (cOmOpenClose_isIdle(m) & 0xFF) {
                cGameObj_setPhase((struct cGameObj *)m, 0, 3, 0);
                self->base.stepArg = 0;
                self->base.step++;
            } else if (m->base.mode == 0 && m->base.phase != 0) {
                cGameObj_setState((struct cGameObj *)m, 2, 0, m->base.stepArg);
            }
        }
        break;
    case 4:
        turn = Adjust_theta(self->base.rot.y + D_00428018);
        self->base.rot.y = turn;
        if (++self->base.stepArg >= 61) {
            cOmOpenClose *m;
            self->flags &= ~0x40000000;
            m = self->member[self->cur];
            if (m->base.mode == 0 && m->base.phase == 3) {
                m->base.mode = 0;
                m->base.phase = 3;
                m->base.step = 3;
                m->base.stepArg = 0;
            }
            self->base.step = 1;
        }
        break;
    }
}

}
