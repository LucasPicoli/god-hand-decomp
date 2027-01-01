/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/cEmManage.h"
#include "godhand/cGameObj.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/emPhaseTable.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* The enemy's frame update. unk16D8 takes the count of enemies nearer the player (0x20F3F4),
 * changed by enemy number (table at 0x432D60) and, at game levels 1 and 2, by the unk175C and
 * unk1760 timers. With emFlags 0x8000, unk16A0 takes a point directly (0x20F580..0x20F5C8).
 * Otherwise, on its frames (go), it picks a turn goal for func_002A74E0: unk16B0 while slideTime
 * runs, the player when near, or a point by game level and unk17D0 around the player
 * (0x20F710..0x20FA1C). Both paths then run the phase handler and end the frame (0x20FA64). */

/* At game levels 1 and 2: unk175C counts up while unk16D8 equals num; past 150 it starts the
 * unk1760 countdown, which keeps unk16D8 at 0. Retail has the body twice (0x20F4C0, 0x20F4F0);
 * the helper is our guess. */
static __inline__ void Em_stepNearerTimer(cEm00 *self, unsigned int num)
{
    if (self->unk1760 > 0.0f) {
        self->unk16D8 = 0;
    } else if (self->unk16D8 == num) {
        self->unk175C += self->speedRate;
        if (self->unk175C > 150.0f) {
            self->unk175C = 0.0f;
            self->unk1760 = 90.0f;
        }
    } else {
        self->unk175C = 0.0f;
    }
}

__attribute__((section(".text.func_0020F3C0")))
void func_0020F3C0(cEm00 *self)
{
    /* (cEmActor *): the manager's entries start with the enemy (002894b8.c:69). */
    self->unk16D8 = cEmManage_countEmNearerPlayer(&D_005864F0, (cEmActor *)self);
    switch (self->emNo) {
    default:
        if (cEmManage_DarkWorldCk(&D_005864F0))
            self->unk16D8 += 3;
        break;
    case 0x205: case 0x207: case 0x208: case 0x224: case 0x241:
        if (self->unk16D8 >= 2 && self->unk16D8 <= 5)
            self->unk16D8 = 6;
        break;
    case 0x20F:
        if (self->unk16D8 < 6)
            self->unk16D8 += 6;
        break;
    case EM_NO_WEAPON_HOLDER:
        self->unk16D8 = 6;
        break;
    case 0x209: case EM_NO_TWIN_A: case EM_NO_TWIN_B: case EM_NO_TWIN_C: case 0x223:
    case 0x250: case 0x251: case 0x252: case 0x256: case 0x260: case 0x264: case 0x265:
    case EM_NO_SCREEN_GHOST: case 0x27E:
        self->unk16D8 = 0;
        break;
    }
    switch (cCoreSave_getGameLevel(&D_00569B70)) {
    case 1:
        Em_stepNearerTimer(self, 1);
        break;
    case 2:
        Em_stepNearerTimer(self, 2);
        break;
    default:
        self->unk175C = 0.0f;
        break;
    }
    if (self->emFlags & 0x8000) {
        self->emFlags &= ~0x200000;
        if (self->slideTime > 0.0f) {
            cVec_copy3(&self->unk16A0, &self->unk16B0);
        } else {
            cVec_copy3(&self->unk16A0, Getplayer()->pos);
        }
    } else {
        int go = (D_007474A0.frame & 7) == (self->unk17D0 & 7);

        switch (self->emNo) {
        case 0x208: case 0x209: case 0x20B: case 0x20E: case EM_NO_WEAPON_HOLDER: case 0x213:
        case 0x217: case 0x21C: case 0x21F: case EM_NO_TWIN_A: case EM_NO_TWIN_B:
        case EM_NO_TWIN_C: case 0x250: case 0x251: case 0x252: case 0x256: case 0x260: case 0x264:
        case 0x265: case EM_NO_SCREEN_GHOST: case 0x275: case 0x276: case 0x278: case 0x279:
        case 0x27E:
            go = 1;
            break;
        }
        if (self->emFlags2 & 1)
            go = 1;
        self->emFlags2 &= ~1;
        if (go) {
            cVec tgt;

            func_0026F328(self);
            if (self->slideTime > 0.0f) {
                self->emFlags2 &= ~CEM00_FLAG2_STORED_WAIT;
                /* (cGameObj *): cEm00 starts with cGameObj's fields (and below) */
                func_002A74E0((cGameObj *)self, &self->unk16B0, 1);
                if (func_002A7CA0((cGameObj *)self, &self->unk16A0))
                    self->emFlags2 |= CEM00_FLAG2_STORED_WAIT;
            } else {
                float dy;

                cVec_zero(&tgt);
                dy = Getplayer()->pos->y - self->pos->y;
                dy = dy < 0.0f ? -dy : dy;    /* with absf: 510 instructions for 509 */
                if (self->playerDist < 9.0f && dy < 1.5f) {
                    cVec_copy3(&tgt, Getplayer()->pos);
                } else {
                    unsigned int r;

                    tgt.y = 0.0f;
                    tgt.z = 0.0f;
                    /* (unsigned int): retail divides unsigned (divu at 0x20F768). */
                    switch (cCoreSave_getGameLevel(&D_00569B70)) {
                    default:
                    case 1: case 2:
                        r = (unsigned int)self->unk17D0 % 3;
                        break;
                    case 3: case 4:
                        r = (unsigned int)self->unk17D0 % 5;
                        break;
                    case 5:
                        r = (unsigned int)self->unk17D0 % 7;
                        break;
                    }
                    switch (r) {
                    default:                /* out of range goes to case 0 (0x20F774) */
                    case 0:
                        tgt.x = 0.0f;
                        break;
                    case 1:
                        tgt.x = 1.0f;
                        tgt.z = 1.0f;
                        break;
                    case 2:
                        tgt.x = -1.0f;
                        tgt.z = 1.0f;
                        break;
                    case 3:
                        tgt.x = 1.5f;
                        tgt.z = 1.5f;
                        break;
                    case 4:
                        tgt.x = -1.5f;
                        tgt.z = 1.5f;
                        break;
                    case 5:
                        tgt.x = 2.0f;
                        tgt.z = 2.0f;
                        break;
                    case 6:
                        tgt.x = -2.0f;
                        tgt.z = 2.0f;
                        break;
                    }
                    cVec_applyMatrix(&tgt, Getplayer()->mtx);
                    {
                        cVec from;
                        cVec to;
                        cVec hit;

                        CVEC_ZERO(from);
                        CVEC_ZERO(to);
                        CVEC_ZERO(hit);
                        cVec_copy3(&from, Getplayer()->pos);
                        cVec_copy3(&to, &tgt);
                        from.y += 0.5f;
                        to.y += 0.5f;
                        if (ChkLine(&from, &to, &hit, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
                            cVec push;
                            CVEC_TEMPS;
                            CVEC_ZERO(push);
                            CVEC_SET_SUB_BOUND_VIA_T(push, &from, &hit);
                            cVec_unitOf(&tmp_, &push);
                            CVEC_COPY(ret_, &tmp_);
                            {
                                /* retail forms &push ahead of the copy (0x20F9A0) and adds
                                 * through it (0x20F9E4); added by name, 15 words differ */
                                cVec *p = &push;

                                cVec_copy3(&push, &ret_);
                                CVEC_MUL_SCALAR(push, 0.3f);
                                CVEC_ADD(&hit, p);
                            }
                            cVec_copy3(&tgt, &ret_);
                            tgt.y -= 0.5f;
                        }
                    }
                }
                self->emFlags2 &= ~CEM00_FLAG2_STORED_WAIT;
                func_002A74E0((cGameObj *)self, &tgt, 1);
                if (func_002A7CA0((cGameObj *)self, &self->unk16A0))
                    self->emFlags2 |= CEM00_FLAG2_STORED_WAIT;
            }
        }
    }
    if (self->phase >= 0xAE)
        self->phase = 0;
    EM_PHASE_RUN(&D_003BF1C8, self, self->phase)
    if (self->emFlags & 0x08008000) {
        if (self->playerDist < 400.0f)
            func_002A87E8((cGameObj *)self, 0);
    } else if (!cEm00_stepFadeIn(self)) {
        if (self->emNo == EM_NO_SCREEN_GHOST)
            func_00276478(self);
        else
            func_002A87E8((cGameObj *)self, 0);
    }
    self->unk1866 = 0;
    self->hitCount = 0;
    func_0028ED78(self);
}

