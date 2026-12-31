/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/cSnd.h"
#include "godhand/cCamera.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cGameObjFn.h"
#include "godhand/player.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"

/* Nonzero on a partner leap. A macro: as a static inline function, 828 instructions for 812. */
#define PARTNER(self, foe) ((self)->stepArg != 0 && (foe) != 0)

/* Scale unk590 by 1/11, 1/14, 1/17 or 1/19 for step arguments 1 to 4. A helper (our guess): the
 * arms share one multiply (0x22EE14), which the other arguments skip. case 0 is listed here and
 * in the two switches on stepArg below: all three jump tables have five entries. */
static __inline__ void scaleLeapVel(cEm00 *e)
{
    float k;

    switch (e->stepArg) {
    case 0:
    default:
        return;
    case 1:
        k = 0.09090909f;
        break;
    case 2:
        k = 0.071428575f;
        break;
    case 3:
        k = 0.05882353f;
        break;
    case 4:
        k = 0.05263158f;
        break;
    }
    CVEC_MUL_SCALAR(e->unk590, k);
}

/* Move by unk590 times speedRate. This helper and the two below are our guess. _BOUND: with
 * CVEC_INIT_MUL_S, 20 words differ of 812. */
static __inline__ void moveByVel(cEm00 *e)
{
    CVEC_TEMPS;

    CVEC_INIT_MUL_S_BOUND(ret_, tmp_, &e->unk590, e->speedRate);
    CVEC_ADD_TO(*e->pos, &ret_);
}

/* unk590 = *to - the own position. _SPLIT_BOUND: with CVEC_SUB_SPLIT, 4 words differ of 812. */
static __inline__ void aimVelAt(cEm00 *e, cVec *to)
{
    CVEC_TEMPS;

    CVEC_SUB_SPLIT_BOUND(to, e->pos);
    cVec_copy3(&e->unk590, &ret_);
}

/* Take the foe's position raised by timer2, turning toward the player while unk568. */
static __inline__ void rideFoe(cEm00 *e, cEm00 *foe)
{
    if (e->unk568 != 0)
        cGameObj_SetTgtTurn((cGameObj *)e, Getplayer()->pos, e->speedRate * 0.19634955f);
    cVec_copy3(e->pos, foe->pos);
    e->pos->y += e->timer2;
}

/* An enemy's leap, alone or with a partner (foe), by the step byte (0x2F6, table D_00438DE0);
 * listed at 0x3BF3CC. The step argument (0x2F7) picks the variant; a partner leap is a nonzero
 * argument with foe set. self is cast to the cGameObj, cObjBase or cObj a callee takes: cEm00
 * starts with cGameObj's fields. Steps 0, 2, 4, 6 and 8 run on into the next.
 * - Every frame: unk1724 = 300, emFlags2 bit 0x4, collision off; with a step argument,
 *   unk617 = 1 and hitFlash = 2.
 * - 0 (0x22EA80): motion 0x215C; unk590 = 0.04 of the way to unk580; clears timerA; with no foe,
 *   clears the step argument (0x22EB24).
 * - 1 (0x22EB34): hitFlash = 2. While seqFlags bit 0x4 is set, turns toward unk580, moves by
 *   unk590 and sets timerA; else turns toward the foe (timerA set on a partner leap) or the
 *   player. Motion end goes to 2.
 * - 2 (0x22EC6C): the argument's motion (table D_00438E10); unk580 = the own position, or the
 *   foe's on a partner leap; aims unk590 there, scaled for arguments 1 to 4 (D_00438E30);
 *   clears timerA.
 * - 3 (0x22EE38): hitFlash = 2; a partner leap sets EMFLAG_NO_SOLID, else turns toward the
 *   player (0x22EE94). With seqFlags bit 0x4, moves by unk590 and sets timerA; else, on a
 *   partner leap, with timerA set turns to the foe's yaw and closes a tenth of the ground
 *   distance times speedRate (0x22EF2C), with it clear turns toward unk580. At motion end
 *   timer2 = the height above the foe (0 alone) and goes to 4 (0x22F040).
 * - 4 (0x22F044): motion 0x21EC/0x21F0 with unk568 set, else 0x21CC as both records; stores
 *   timer2 again.
 * - 5 (0x22F0C4): a partner leap sets EMFLAG_NO_SOLID and takes the foe's position raised by
 *   timer2, turning toward the player while unk568. Motion end goes to 6.
 * - 6 (0x22F1AC): motion 0x21E4 or 0x21D4 by unk568; timer = 180, timer3 = the yaw,
 *   unk590 = (0, 0, 0.15), unk60C = 0.
 * - 7 (0x22F22C): a partner leap sets EMFLAG_NO_SOLID and rides as in 5. Alone: while
 *   playerDist (squared) is over 16, turns timer3 toward the player; sound 0x26 each time
 *   unk60C runs out (reset to 10); moves by unk590 turned by timer3; goes to 8 when timer
 *   runs out.
 * - 8 (0x22F4A0): motion 0x21DC, unk5B4 = 99999, func_0026F120.
 * - 9 (0x22F4EC): collision on; func_00270C78 at motion end.
 * - Steps 1, 3, 5, 7 and 9 end with the two cObjBase_addNullSpeed calls.
 * - Then, with no step argument, motion end calls StoreMotionParamsBoth_2609A8 and func_00260B30
 *   (0x22F560). On a partner leap from step 3 on, once the foe's mode is nonzero, or it is mode
 *   0, phase 0x40 at step 8 or later (0x22F594), turns by +50, -50, +100 or -100 degrees for
 *   arguments 1 to 4 (D_00438E50) and goes to mode 1, phase 3, step argument 1 (0x22F660). */
__attribute__((section(".text.func_0022E9E8")))
void func_0022E9E8(cEm00 *self)
{
    cEm00 *foe;

    self->unk1724 = 300.0f;
    foe = self->foe;
    self->emFlags2 |= 4;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
    if (self->stepArg != 0) {
        self->unk617 = 1;
        self->hitFlash = 2.0f;
    }

    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        {
            int a;
            int b;

            EM_MOTION_PAIR(self, a, b, 0x215C, 0x2160);
            func_002A8578(self, a, b, 3, 1.0f, 0, 0);
        }
        aimVelAt(self, &self->unk580);
        CVEC_MUL_SCALAR(self->unk590, 0.04f);
        self->timerA = 0;
        if (foe == 0)
            self->stepArg = 0;
        self->step++;
    case 1:
        self->hitFlash = 2.0f;
        if (self->seqFlags & 4) {
            cGameObj_SetTgtTurn((cGameObj *)self, &self->unk580, self->speedRate * 0.5235988f);
            moveByVel(self);
            self->timerA = 1;
        } else if (self->timerA != 0) {
            if (!PARTNER(self, foe))
                cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos,
                                    self->speedRate * 0.5235988f);
            else
                cGameObj_SetTgtTurn((cGameObj *)self, foe->pos, self->speedRate * 0.5235988f);
        } else {
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * 0.5235988f);
        }
        if (moveMotion(self) != 0)
            self->step++;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 2:
        {
            int a;
            int b;

            switch (self->stepArg) {
            case 0:
            default:
                EM_MOTION_PAIR(self, a, b, 0x219C, 0x21A0);
                break;
            case 1:
                EM_MOTION_PAIR(self, a, b, 0x21AC, 0x21B0);
                break;
            case 2:
                EM_MOTION_PAIR(self, a, b, 0x21B4, 0x21B8);
                break;
            case 3:
                EM_MOTION_PAIR(self, a, b, 0x21BC, 0x21C0);
                break;
            case 4:
                EM_MOTION_PAIR(self, a, b, 0x21C4, 0x21C8);
                break;
            }
            func_002A8578(self, a, b, 3, 0.0f, 0, 0);
        }
        cVec_copy3(&self->unk580, self->pos);
        if (PARTNER(self, foe))
            cVec_copy3(&self->unk580, foe->pos);
        aimVelAt(self, &self->unk580);
        scaleLeapVel(self);
        self->timerA = 0;
        self->step++;
    case 3:
        if (PARTNER(self, foe))
            self->emFlags |= EMFLAG_NO_SOLID;
        self->hitFlash = 2.0f;
        if (!PARTNER(self, foe))
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * 0.5235988f);
        if (self->seqFlags & 4) {
            moveByVel(self);
            self->timerA = 1;
        } else if (PARTNER(self, foe)) {
            if (self->timerA != 0) {
                cVec v;
                CVEC_TEMPS;

                self->rot.y += Turn_dest_dir(self->rot.y, foe->rot.y,
                                             self->speedRate * 0.5235988f);
                self->rot.y = Adjust_theta(self->rot.y);
                CVEC_ZERO(v);
                /* _SPLIT: with CVEC_SET_SUB, 4 words differ of 812 */
                CVEC_SET_SUB_SPLIT(v, foe->pos, self->pos);
                v.y = 0.0f;
                CVEC_MUL_SCALAR(v, self->speedRate * 0.1f);
                CVEC_ADD_TO(*self->pos, &v);
            } else {
                cGameObj_SetTgtTurn((cGameObj *)self, &self->unk580,
                                    self->speedRate * 0.5235988f);
            }
        }
        if (moveMotion(self) != 0) {
            self->timer2 = 0.0f;
            if (PARTNER(self, foe))
                self->timer2 = self->pos->y - foe->pos->y;
            self->step = 4;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 4:
        {
            int a;
            int b;

            if (self->unk568 != 0) {
                EM_MOTION_PAIR(self, a, b, 0x21EC, 0x21F0);
            } else {
                EM_MOTION_PAIR(self, a, b, 0x21CC, 0x21CC);
            }
            self->timer2 = 0.0f;
            if (PARTNER(self, foe))
                self->timer2 = self->pos->y - foe->pos->y;
            func_002A8578(self, a, b, 3, 0.0f, 0, 0);
        }
        self->step++;
    case 5:
        if (PARTNER(self, foe))
            self->emFlags |= EMFLAG_NO_SOLID;
        if (moveMotion(self) != 0)
            self->step++;
        if (PARTNER(self, foe))
            rideFoe(self, foe);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 6:
        {
            int a;
            int b;

            if (self->unk568 != 0) {
                EM_MOTION_PAIR(self, a, b, 0x21E4, 0x21E8);
            } else {
                EM_MOTION_PAIR(self, a, b, 0x21D4, 0x21D8);
            }
            func_002A8578(self, a, b, 3, 0.0f, 0, 0);
        }
        self->timer = 180.0f;
        self->timer3 = self->rot.y;
        self->unk590.x = 0.0f;
        self->unk590.y = 0.0f;
        self->unk590.z = 0.15f;
        self->unk60C = 0.0f;
        self->step++;
    case 7:
        if (PARTNER(self, foe))
            self->emFlags |= EMFLAG_NO_SOLID;
        if (!PARTNER(self, foe)) {
            if (self->playerDist > 16.0f) {
                /* a local: retail reads pos before the Getplayer call (lw $s0 at 0x22F284);
                 * written in the call's arguments it is read after (7 words differ of 812) */
                cVec *from = self->pos;

                self->timer3 += Turn_dest(&from->x, self->timer3, &Getplayer()->pos->x,
                                          self->speedRate * 0.15707964f);
                self->timer3 = Adjust_theta(self->timer3);
            }
            self->unk60C -= self->speedRate;
            if (self->unk60C <= 0.0f) {
                self->unk60C = 10.0f;
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x26, (cObj *)self, 0, 0, 0, 0);
            }
        }
        if (PARTNER(self, foe))
            rideFoe(self, foe);
        if (!PARTNER(self, foe)) {
            cVec v;
            CVEC_TEMPS;
            float m[4][4];

            CVEC_ZERO(v);
            MtxInitRotY(&m[0][0], self->timer3);
            CVEC_APPLY(&m[0][0], &self->unk590);
            CVEC_FROM_RET(v);
            CVEC_MUL_SCALAR(v, self->speedRate);
            CVEC_ADD_TO(*self->pos, &v);
        }
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (!PARTNER(self, foe)) {
            self->timer -= self->speedRate;
            if (self->timer <= 0.0f)
                self->step = 8;
        }
        break;
    case 8:
        {
            int a;
            int b;

            EM_MOTION_PAIR(self, a, b, 0x21DC, 0x21E0);
            func_002A8578(self, a, b, 0, 0.0f, 0, 0);
        }
        self->unk5B4 = 99999;
        func_0026F120(self);
        self->step++;
    case 9:
        cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 1);
        if (moveMotion(self) != 0)
            func_00270C78(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    if (self->stepArg == 0 && (self->seqFlags & GAMEOBJ_MOTION_END)) {
        StoreMotionParamsBoth_2609A8(self, 0x50, 0x25, 0x3E, -1, 0);
        func_00260B30(self);
    }
    if (foe != 0 && self->step >= 3 && self->stepArg != 0) {
        /* two ifs: retail tests mode and phase together (ld at 0x22F598) even once turn is set */
        int turn = 0;

        if (foe->mode != 0)
            turn = 1;
        if (foe->mode == 0 && foe->phase == 0x40 && foe->step >= 8)
            turn = 1;
        if (turn) {
            switch (self->stepArg) {
            case 0:
                break;
            case 1:
                self->rot.y += 0.87266463f;
                self->rot.y = Adjust_theta(self->rot.y);
                break;
            case 2:
                self->rot.y += -0.87266463f;
                self->rot.y = Adjust_theta(self->rot.y);
                break;
            case 3:
                self->rot.y += 1.7453293f;
                self->rot.y = Adjust_theta(self->rot.y);
                break;
            case 4:
                self->rot.y += -1.7453293f;
                self->rot.y = Adjust_theta(self->rot.y);
                break;
            }
            cEm00_setState(self, 1, 3, 1);
        }
    }
}
