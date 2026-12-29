/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cEmManage.h"
#include "godhand/cEma2.h"
#include "godhand/cObjBaseFn.h"

#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cSnd.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/capVu0.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/pl00.h"

/* The step machine of an enemy sent by a goto. It waits for EMA2_F_GOTO in gotoFlags, then walks to
 * gotoPos (steps 2, 3) and goes to step 4 within 1 of it in the ground plane (squared) and in
 * height. It turns to a fixed point and clears that bit (4, 5), waits 90 frames (6, 7),
 * walks to the player and, when playerDist is under 4, the height under 0.5 and
 * cEma2_startHitCooldown is not 0, calls func_00129718 and goes on (8, 9). Steps 10 to 15:
 * three motions, adding the player's vel to pos for the first 15 frames of step 11; step 15
 * then turns toward the player and does not leave. While walking to gotoPos, a kind 4 search
 * result (not at x > 0) sends it to step 16; steps 16 to 19 hold until 15 frames of step 19
 * find none, then steps 20, 21 go back to step 2. Steps 17 and 19 play sound 0x5A each time
 * unk15BC is 0 or less and set it to 90..180. */
__attribute__((section(".text.func_002873B8")))
void func_002873B8(cEma2 *self)
{
    cGameObj *player = Getplayer();
    cGameObj *found;
    cVec at;
    float dy;

    /* (cGameObj *), (cModel *), (cObj *), here and below: cEm00 starts with their fields */
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    /* (cEma2 *), here and at step 9: cEm00.h and cEma2.h both view this class; unk1604 is only in
     * cEma2.h */
    self->unk1604 = 0;
    cVec_copy3(&self->escPos, self->base.pos);
    switch (self->base.step) {
    case 0:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x140),
                      EM_RES_REC(EM_RES(&self->base), 0x144), 10, 0.0f, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 1:
        moveMotion(self);
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        if (self->flags & EMA2_F_GOTO) {
            self->base.step++;
        }
        break;
    case 2:
        if (self->base.hp < self->base.hpMax) {
            if (self->base.emNo != 0x2A7 && self->base.emNo != 0x2AB) {
                func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xB8),
                              EM_RES_REC(EM_RES(&self->base), 0xBC),
                              10, 0.0f, 0, 0);
            } else {
                func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x40),
                              EM_RES_REC(EM_RES(&self->base), 0x44),
                              10, 0.0f, 0, 0);
            }
        } else if (self->base.emNo != 0x2A7 && self->base.emNo != 0x2AB) {
            if (irand() & 1) {
                func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x38),
                              EM_RES_REC(EM_RES(&self->base), 0x3C),
                              10, 0.0f, 0, 0);
            } else {
                func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x40),
                              EM_RES_REC(EM_RES(&self->base), 0x44),
                              10, 0.0f, 0, 0);
            }
        } else {
            func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x38),
                          EM_RES_REC(EM_RES(&self->base), 0x3C), 10,
                          0.0f, 0, 0);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x5A, (cObj *)self, 0, 0, 0, 0);
        self->unk15BC = fRand0_1() * 90.0f + 90.0f;
        self->base.step++;
        /* fallthrough */
    case 3:
        func_002A74E0(&self->base, &self->goal, 1);
        func_002A7CA0(&self->base, &self->unk1570);
        cGameObj_SetTgtTurn(&self->base, &self->unk1570, 0.0981747732f);
        moveMotion(self);
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        if (capVu0MagnitudeSqXZ(&self->goal.x, &self->base.pos->x) < 1.0f) {
            /* two statements: as dy = absf(a - b) at both height checks,
             * 676 for 677 instructions */
            dy = self->escPos.y - self->base.pos->y;
            dy = absf(dy);
            if (dy < 1.0f) {
                self->base.step = 4;
            }
        }
        CVEC_COPY(at, self->base.pos);
        found = func_00291010(&D_005864F0, &at, self->base.rot.y, 100.0f, 3.14159274f, 0, 4, 0);
        if (found != 0 && found->pos->x > 0.0f) {
            found = 0;
        }
        if (found != 0) {
            self->base.step = 0x10;
        }
        break;
    case 4:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x138),
                      EM_RES_REC(EM_RES(&self->base), 0x13C), 3, 0.0f, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 5:
        self->home.x = -9.55799961f;
        self->home.y = 1.0f;
        self->home.z = 25.2280006f;
        cGameObj_SetTgtTurn(&self->base, &self->home, 0.0981747732f);
        if (moveMotion(self) != 0) {
            /* unsigned mask, as retail builds it: with the signed ~EMA2_F_GOTO, 675 for 677
             * instructions */
            self->flags &= ~EMA2_F_GOTO;
            self->base.step++;
        }
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        break;
    case 6:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x140),
                      EM_RES_REC(EM_RES(&self->base), 0x144), 10, 0.0f, 0, 0);
        self->timer = 90.0f;
        self->base.step++;
        /* fallthrough */
    case 7:
        moveMotion(self);
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        self->timer -= self->base.speedRate;
        if (self->timer <= 0.0f) {
            self->base.step++;
        }
        break;
    case 8:
        if (self->base.hp < self->base.hpMax) {
            if (self->base.emNo != 0x2A7 && self->base.emNo != 0x2AB) {
                func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xB8),
                              EM_RES_REC(EM_RES(&self->base), 0xBC),
                              10, 0.0f, 0, 0);
            } else {
                func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x40),
                              EM_RES_REC(EM_RES(&self->base), 0x44),
                              10, 0.0f, 0, 0);
            }
        } else if (self->base.emNo != 0x2A7 && self->base.emNo != 0x2AB) {
            if (irand() & 1) {
                func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x38),
                              EM_RES_REC(EM_RES(&self->base), 0x3C),
                              10, 0.0f, 0, 0);
            } else {
                func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x40),
                              EM_RES_REC(EM_RES(&self->base), 0x44),
                              10, 0.0f, 0, 0);
            }
        } else {
            func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x38),
                          EM_RES_REC(EM_RES(&self->base), 0x3C), 10,
                          0.0f, 0, 0);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x5A, (cObj *)self, 0, 0, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 9:
        func_002A74E0(&self->base, Getplayer()->pos, 1);
        func_002A7CA0(&self->base, &self->unk1570);
        cGameObj_SetTgtTurn(&self->base, &self->unk1570, 0.0981747732f);
        moveMotion(self);
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        if (self->playerDist < 4.0f) {
            dy = self->escPos.y - self->base.pos->y;
            dy = absf(dy);
            if (dy < 0.5f && cEma2_startHitCooldown(self) != 0) {
                func_00129718(player, self, 0x28);
                self->base.step++;
            }
        }
        break;
    case 10:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x150),
                      EM_RES_REC(EM_RES(&self->base), 0x154), 3, 0.0f, 0, 0);
        self->base.unk56E = 15;
        self->flags |= EMA2_F_KISS;
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x33, (cObj *)self, 0, 0, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 11:
        if (self->base.unk56E != 0) {
            self->base.unk56E--;
            CVEC_ADD_TO(*self->base.pos, &player->vel);
        }
        if (moveMotion(self) != 0) {
            self->base.step++;
        }
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        break;
    case 12:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x158),
                      EM_RES_REC(EM_RES(&self->base), 0x15C), 3, 0.0f, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 13:
        if (moveMotion(self) != 0) {
            self->base.step++;
        }
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        break;
    case 14:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0xE0),
                      EM_RES_REC(EM_RES(&self->base), 0xE4), 10, 0.0f, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 15:
        cGameObj_SetTgtTurn(&self->base, Getplayer()->pos, self->base.speedRate * 0.0490873866f);
        cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 1);
        moveMotion(self);
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        break;
    case 16:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x48),
                      EM_RES_REC(EM_RES(&self->base), 0x4C), 10, 0.0f, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 17:
        self->base.hitFlash = 3.0f;
        self->flags |= 1;
        if (moveMotion(self) != 0) {
            self->base.step++;
        }
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        if (self->unk15BC <= 0.0f) {
            self->unk15BC = fRand0_1() * 90.0f + 90.0f;
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x5A, (cObj *)self, 0, 0, 0, 0);
        }
        break;
    case 18:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x28),
                      EM_RES_REC(EM_RES(&self->base), 0x2C), 10, 0.0f, 0, 0);
        self->base.unk568 = 15;
        self->base.step++;
        /* fallthrough */
    case 19:
        self->base.hitFlash = 3.0f;
        moveMotion(self);
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        CVEC_COPY(at, self->base.pos);
        found = func_00291010(&D_005864F0, &at, self->base.rot.y, 100.0f, 3.14159274f, 0, 4, 0);
        if (found != 0 && found->pos->x > 0.0f) {
            found = 0;
        }
        if (found == 0) {
            if (--self->base.unk568 <= 0) {
                self->base.step++;
            }
        } else {
            self->base.unk568 = 15;
        }
        if (self->unk15BC <= 0.0f) {
            self->unk15BC = fRand0_1() * 90.0f + 90.0f;
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x5A, (cObj *)self, 0, 0, 0, 0);
        }
        break;
    case 20:
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x30),
                      EM_RES_REC(EM_RES(&self->base), 0x34), 10, 0.0f, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 21:
        if (moveMotion(self) != 0) {
            self->base.step = 2;
        }
        cModel_calcNullPart((cModel *)self);
        Add_nullspeed((cObjBase *)self);
        break;
    }
}
