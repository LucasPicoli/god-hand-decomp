/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/libm.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

#define DODGE_TURN 0.3926991f       /* pi/8, turn per frame of steps 1 and 5 at speed rate 1 */

/* Whether the enemy is number no. A helper is our guess: retail builds the result with xori
 * before it branches (0x218584, 0x2185E4). With the test written out, 7 words differ
 * (of 1202). */
static __inline__ int Em_isNo(cEm00 *self, int no)
{
    return self->emNo == no;
}

/* |turn|, with turn itself handed back through sign. The helper is our guess: retail builds the
 * magnitude in a second register and keeps a copy of the signed turn for the last test (0x2180F8
 * to 0x218160). With absf and a plain copy, 1201 instructions for 1202. */
static __inline__ float Turn_split(float turn, float *sign)
{
    *sign = turn;
    if (turn < 0.0f)
        turn = -turn;
    return turn;
}

/* The dodge (phase 0x12). Every call sets emFlags bits 0x8000400; then, by step:
 * 0: picks posB, the spot to reappear at. With emFlags bit 0x200000 set and the player less than
 *    1 away in height, facing wallPoint: after stepArg 1, a spot 7 back, moved to a side or to 7
 *    ahead when ChkLine returns 1 for the lines tried; otherwise a spot 6 ahead and to a side,
 *    replaced (player within 7, or a coin toss) by unk16A0, or one time in four of those by the
 *    point at z = -2 in the player's matrix. Else unk16A0. Then stepArg = where the spot lies from
 *    the direction to the player (0 within 45 degrees, 1 beyond 135, 2 or 3 by side), starts that
 *    motion and a sound, and goes on to 1.
 * 1: turns to the player until the motion ends.
 * 2: turns see-through and sets home to a third of the way to posB (the way capped at 10, or cut
 *    by 1 when posB is the point from the player's matrix), and goes on to 3.
 * 3: slides by home for 3 frames.
 * 4: starts the reappear motion for stepArg (unk17C3 picks the side: for stepArg 0 and 1 it is
 *    drawn at random unless the enemy is 0x221), and goes on to 5.
 * 5: turns and fades in. When the motion ends: returns if func_0024BB68 or func_0024BDA0 takes
 *    over; switches to phase 0x4B and returns when the player is within 2.5, less than 0.1 away
 *    in height, with the enemy at his back, and func_00270D00 allows; else step 6.
 * 6: starts the waiting motion, sets the wait in unk568 by game level (30 on a coin toss, shorter
 *    when the player is within 2), and goes on to 7.
 * 7: turns, moves and fades in; returns if func_0024BB68 or func_0024BDA0 takes over. When the
 *    wait ends: returns if func_00262AA8 takes over; with the player within 5, counts unk56A down
 *    first. Then, after stepArg 1, it may dodge again or switch to phase 0x6B; else
 *    func_002705D8. */
__attribute__((section(".text.cEm00_stepVanish")))
void cEm00_stepVanish(cEm00 *self)
{
    float mtx[16];
    cVec v;
    cVec dir;
    CVEC_TEMPS;                 /* also the two ends of the line checks in step 0 */
    float dy, blend, t;
    int back;
    unsigned short sel;
    int motA, motB;

    CVEC_ZERO(v);
    CVEC_ZERO(dir);
    back = 0;
    blend = 0.0f;
    dy = Getplayer()->pos->y - self->pos->y;
    if (dy < 0.0f)
        dy = -dy;
    self->emFlags |= 0x8000400;
    switch (self->step) {
    case 0:
        if ((self->emFlags & 0x200000) && dy < 1.0f) {
            float ry = self->rot.y;     /* one read (0x217A64); read twice, 10 words */

            MtxInitRotY(mtx, Adjust_theta(ry + Turn_dest(&self->pos->x, ry, &self->wallPoint.x,
                                                         3.1415927f)));
            if (self->stepArg == 1) {
                /* unsigned: no slti before the test for 0 (0x217CA4); as int, 2 words */
                unsigned int blocked;

                CVEC_ZERO(ret_);
                CVEC_ZERO(tmp_);
                blocked = 0;
                CVEC_ASSIGN(ret_, self->pos);
                ret_.y += 0.5f;
                tmp_.x = 0.0f;
                tmp_.y = 0.0f;
                tmp_.z = -4.0f;
                cVec_applyMatrix(&tmp_, mtx);
                CVEC_ADD_TO(tmp_, self->pos);
                tmp_.y += 0.5f;
                if (ChkLine(&ret_, &tmp_, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
                    blocked = 1;
                    tmp_.x = -4.0f;
                    tmp_.y = 0.0f;
                    tmp_.z = -2.0f;
                    cVec_applyMatrix(&tmp_, mtx);
                    CVEC_ADD_TO(tmp_, self->pos);
                    tmp_.y += 0.5f;
                    if (ChkLine(&ret_, &tmp_, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
                        blocked = 2;
                        tmp_.x = 4.0f;
                        tmp_.y = 0.0f;
                        tmp_.z = -2.0f;
                        cVec_applyMatrix(&tmp_, mtx);
                        CVEC_ADD_TO(tmp_, self->pos);
                        tmp_.y += 0.5f;
                        if (ChkLine(&ret_, &tmp_, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 1)
                            blocked = 3;
                    }
                }
                switch (blocked) {
                case 0:
                default:
                    v.x = fRand1_1() * 2.0f;
                    v.y = 0.0f;
                    v.z = -7.0f;
                    break;
                case 1:
                    v.x = -5.0f;
                    v.y = 0.0f;
                    v.z = -7.0f;
                    self->stepArg = 2;
                    break;
                case 2:
                    v.x = 5.0f;
                    v.y = 0.0f;
                    v.z = -7.0f;
                    self->stepArg = 3;
                    break;
                case 3:
                    v.x = 0.0f;
                    v.y = 0.0f;
                    v.z = 7.0f;
                    self->stepArg = 0;
                    break;
                }
                cVec_applyMatrix(&v, mtx);
                CVEC_ADD_TO(v, self->pos);
                cVec_copy3(&self->posB, &v);
                self->hitFlash = 10.0f;
                blend = 2.0f;
            } else {
                if (Turn_dest(&self->wallPoint.x, Getplayer()->rot.y, &self->pos->x,
                              3.1415927f) < 0.0f) {
                    if (self->playerDist < 100.0f)
                        v.x = fRand0_1() * -0.5f + -1.0f;
                    else
                        v.x = -fRand0_1() + -1.5f;
                    v.y = 0.0f;
                    v.z = 6.0f;
                    self->stepArg = 2;
                } else {
                    if (self->playerDist < 100.0f)
                        v.x = fRand0_1() * 0.5f + 1.0f;
                    else
                        v.x = fRand0_1() + 1.5f;
                    v.y = 0.0f;
                    v.z = 6.0f;
                    self->stepArg = 3;
                }
                cVec_applyMatrix(&v, mtx);
                CVEC_ADD_TO(v, self->pos);
                cVec_copy3(&self->posB, &v);
                if (self->playerDist < 49.0f || (irand() & 1)) {
                    cVec_copy3(&self->posB, &self->unk16A0);
                    if ((irand() & 3) == 0) {
                        v.x = 0.0f;
                        v.y = 0.0f;
                        v.z = -2.0f;
                        cVec_applyMatrix(&v, Getplayer()->mtx);
                        cVec_copy3(&self->posB, &v);
                        back = 1;
                    }
                    self->stepArg = 0;
                }
            }
            cVec_copy3(&self->unk5E0, &self->wallPoint);
        } else {
            cVec_copy3(&self->posB, &self->unk16A0);
            cVec_copy3(&self->unk5E0, &self->unk16A0);
        }
        CVEC_SET_SUB_BOUND(self->home, &self->posB, self->pos);
        self->tint.w = 1.0f;
        self->unk568 = back;
        self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        {
            /* the spot's heading, then its turn from the player's direction: retail keeps
             * both in f20 (0x218094, 0x218110); as two variables, 6 words differ (of 1202) */
            float turn = capVu0Atan2(self->home.x, self->home.z);
            float signedTurn, mag;

            CVEC_SUB(Getplayer()->pos, self->pos);
            cVec_copy3(&dir, &ret_);
            turn = Turn_dest_dir(capVu0Atan2(dir.x, dir.z), turn, 3.1415927f);
            mag = Turn_split(turn, &signedTurn);
            if (mag < 0.7853982f)
                self->stepArg = 0;
            else if (mag > 2.3561945f)
                self->stepArg = 1;
            else if (signedTurn < 0.0f)
                self->stepArg = 2;
            else
                self->stepArg = 3;
        }
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->stepArg) {
        default:
        case 0:
            EM_MOTION_PAIR(self, motA, motB, 0x1BE8, 0x1BEC);
            break;
        case 1:
            EM_MOTION_PAIR(self, motA, motB, 0x1BF8, 0x1BFC);
            break;
        case 2:
            if (self->unk17C3 == 0) {
                EM_MOTION_PAIR(self, motA, motB, 0x1C08, 0x1C0C);
            } else {
                EM_MOTION_PAIR(self, motA, motB, 0x1C18, 0x1C1C);
            }
            break;
        case 3:
            if (self->unk17C3 != 0) {
                EM_MOTION_PAIR(self, motA, motB, 0x1C08, 0x1C0C);
            } else {
                EM_MOTION_PAIR(self, motA, motB, 0x1C18, 0x1C1C);
            }
            break;
        }
        func_002A8578(self, motA, motB, 2, blend, sel, 0);
        /* (cObj *), (cGameObj *), (cObjBase *): cEm00 starts with those classes' fields. */
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xA, (cObj *)self,
                           0, 0, 0, 0);
        self->step++;
    case 1:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * DODGE_TURN);
        if (moveMotion(self) != 0)
            self->step++;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 0.75f);
        break;
    case 2:
        {
            float len;

            self->tint.w = 0.0f;
            self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0x21, (cObj *)self,
                           0, 0, 0, 0);
            CVEC_SET_SUB_BOUND(self->home, &self->posB, self->pos);
            self->home.y = 0.0f;
            len = sqrtf(capVu0LengthSq(&self->home));
            if (self->unk568 == 0) {
                if (len > 10.0f)
                    len = 10.0f;
            } else {
                len -= 1.0f;
                if (len < 0.0f)
                    len = 0.0f;
            }
            {
                /* retail forms &ret_ before the call (0x2183CC) and tests home against it after
                 * the copy (0x218440); with CVEC_SET_UNIT, 19 words differ (of 1202) */
                cVec *unit = &ret_;

                cVec_unitOf(&tmp_, &self->home);
                CVEC_COPY(*unit, &tmp_);
                cVec_copy3(&self->home, &ret_);
            }
            CVEC_MUL_SCALAR(self->home, len);
            self->timer = 3.0f;
            CVEC_MUL_SCALAR(self->home, 1.0f / 3.0f);
            self->step++;
        }
    case 3:
        CVEC_INIT_MUL_S_COPY(ret_, tmp_, &self->home, self->speedRate);
        CVEC_ADD_TO(*self->pos, &ret_);
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, 3.1415927f);
        moveMotion(self);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f)
            self->step++;
        break;
    case 4:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->stepArg) {
        default:
        case 0:
            if (!Em_isNo(self, EM_NO_TWIN_B)) {
                sel = 0;
                if (irand() & 1)
                    self->unk17C3 = 0;
                else
                    self->unk17C3 = 1;
            } else if (self->emFlags & 0x10000000) {
                self->unk17C3 = 1;
            } else {
                self->unk17C3 = 0;
            }
            sel |= Obj0000_Get_Byte_17C3_NZ_2_276468(self);
            EM_MOTION_PAIR(self, motA, motB, 0x1BF0, 0x1BF4);
            break;
        case 1:
            if (!Em_isNo(self, EM_NO_TWIN_B)) {
                sel = 0;
                if (irand() & 1)
                    self->unk17C3 = 0;
                else
                    self->unk17C3 = 1;
            }
            sel |= Obj0000_Get_Byte_17C3_NZ_2_276468(self);
            EM_MOTION_PAIR(self, motA, motB, 0x1C00, 0x1C04);
            break;
        case 2:
            if (self->unk17C3 == 0) {
                EM_MOTION_PAIR(self, motA, motB, 0x1C10, 0x1C14);
            } else {
                EM_MOTION_PAIR(self, motA, motB, 0x1C20, 0x1C24);
            }
            break;
        case 3:
            if (self->unk17C3 != 0) {
                EM_MOTION_PAIR(self, motA, motB, 0x1C10, 0x1C14);
            } else {
                EM_MOTION_PAIR(self, motA, motB, 0x1C20, 0x1C24);
            }
            break;
        }
        func_002A8578(self, motA, motB, 2, 0.0f, sel, 0);
        self->step++;
    case 5:
        if ((self->emFlags & 0x200000) && dy < 1.0f)
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * DODGE_TURN);
        else
            cGameObj_SetTgtTurn((cGameObj *)self, &self->unk16A0, self->speedRate * DODGE_TURN);
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        self->tint.w += self->speedRate * 0.2f;
        if (self->tint.w > 1.0f) {
            self->tint.w = 1.0f;
            self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
        if (moveMotion(self) != 0) {
            cVec *playerPos;    /* loaded before the second call (0x21879C) */

            if (func_0024BB68(self) != 0)
                return;
            if (func_0024BDA0(self) != 0)
                return;
            playerPos = Getplayer()->pos;
            t = Turn_dest(&playerPos->x, Getplayer()->rot.y, &self->pos->x, 3.1415927f);
            if (t < 0.0f)
                t = -t;
            if (self->playerDist < 6.25f && dy < 0.1f && func_00270D00(self) != 0
                && t > 2.3561945f) {
                cEm00_setAction(self, 0, 0x4B, 0, 0);
                cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
                cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
                return;
            }
            self->step = 6;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 0.75f);
        break;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        EM_MOTION_PAIR(self, motA, motB, 0x1BC0, 0x1BC4);
        func_002A8578(self, motA, motB, 0xA, 0.0f, sel, 0);
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        default:
        case 1:
            self->unk568 = 45;
            break;
        case 2:
            self->unk568 = 35;
            break;
        case 3:                 /* as case 4: retail keeps two arms (0x218920, 0x218928) */
            self->unk568 = 10;
            break;
        case 4:
            self->unk568 = 10;
            break;
        case 5:
            self->unk568 = 5;
            break;
        }
        if (irand() & 1)
            self->unk568 = 30;
        if (self->playerDist < 4.0f) {
            switch (cCoreSave_getGameLevel(&D_00569B70)) {
            default:
            case 1:
                self->unk568 = 15;
                break;
            case 2:
                self->unk568 = 10;
                break;
            case 3:
            case 4:
                self->unk568 = 5;
                break;
            case 5:
                self->unk568 = 0;
                break;
            }
        }
        self->unk56A = 0;
        self->step++;
    case 7:
        if ((self->emFlags & 0x200000) && dy < 1.0f)
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos,
                                self->speedRate * EM_TURN_RATE_FAST);
        else
            cGameObj_SetTgtTurn((cGameObj *)self, &self->unk16A0,
                                self->speedRate * EM_TURN_RATE_FAST);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (func_0024BB68(self) != 0)
            return;
        if (func_0024BDA0(self) != 0)
            return;
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        self->tint.w += self->speedRate * 0.2f;
        if (self->tint.w > 1.0f) {
            self->tint.w = 1.0f;
            self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
        if (--self->unk568 <= 0) {
            if (func_00262AA8(self) != 0)
                return;
            if (self->playerDist < 25.0f && self->unk56A != 0) {
                self->unk56A--;
                return;
            }
            if (self->stepArg == 1) {
                if (self->playerDist < 100.0f && (irand() & 1) && D_005CB010 == 0
                    && !(self->speedRate < 1.0f)    /* c.lt.s at 0x218B9C; >= is c.le.s */) {
                    cEm00_setAction(self, 0, 0x12, 0, 1);
                    break;
                }
                if (self->playerDist > 49.0f && (irand() & 1)) {
                    cEm00_setAction(self, 0, 0x6B, 0, 0);
                    break;
                }
            }
            func_002705D8(self);
        }
        break;
    }
}
