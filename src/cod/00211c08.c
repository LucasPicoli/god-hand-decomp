/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cVec.h"
#include "godhand/drawQueue.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"

/* The enemy's walk toward the player and the choice of its next action, one step of the step byte
 * per call. Every call sets emFlags bit 0x400.
 * 0: sets emFlags bit 2, clears bit 0x8000 and starts the walk motion of the enemy's number (the
 *    pair at 0x44C while it holds a weapon), then runs on into 1. 0x279 lets go of unk6EC first;
 *    0x265 picks one of two pairs at random and passes the choice to its child enemy (unk744).
 * 1: at the motion's end, with the player alive, some numbers may at random switch to phase 0x67,
 *    0xC or 0x11 with nothing held. Unless it is 0x264 or 0x265, goes to 2 once the player is
 *    more than 20 degrees off its heading. Else 0x20F switches to phase 7 with the player near,
 *    and so does any enemy within 4 of the player when the player is caught; when the player is
 *    "sorry" (cEmManage_CkPlSorry) and more than 3 away it switches to phase 0x6C and returns.
 * 2: starts the turn motion to the player's side and runs on into 3.
 * 3: turns toward the player and goes back to 0 within 5 degrees.
 * Then, unless the player has no hp, unk5B5 of the manager is set, the player is caught or
 * func_00262AA8 takes over:
 * - With CEM00_FLAG2_STORED_WAIT, unk16D8 below 3, the player within 4 and unk768 at least pi/3:
 *   phase 9, its step argument by the sign of unk764. Not for 0x220..0x222, 0x264 and 0x265.
 * - If the player is farther than a limit that depends on the game level, unk16D8 and the number:
 *   counts timerB down; at 0, 0x220..0x222 switch to phase 0x12 and others but 0x211 to phase 8
 *   (unk16A0 more than 90 degrees off), 0xB (0x250 and 0x251 far off), 6 or 5. Nearer, timerB
 *   is set again to 60..240.
 * - Within 3 of the player, once unk16D8 has reached the level's count: phase 0x12 for
 *   0x220..0x222, else phase 7.
 * - With CEM00_FLAG2_STORED_WAIT, on one frame in eight and not for 0x220..0x222: if
 *   func_00291010 finds an object just ahead, phase 9, its step argument by the object's side.
 * - Else, unless 0x211's func_0026E7D8 or func_0024BB68 takes over, calls func_0024BDA0.
 * All phases are entered in mode 0. The cObjBase and cGameObj casts are there because cEm00
 * starts with those classes' fields. Distances above are playerDist's square roots. */
__attribute__((section(".text.func_00211C08")))
void func_00211C08(cEm00 *self)
{
    cVec dir;
    cVec at;
    unsigned short sel;
    int motA;
    int motB;
    float d;
    float ad;
    float lim;
    struct cGameObj *near;

    self->emFlags |= 0x400;
    switch (self->step) {
    case 0:
        self->emFlags |= 2;
        self->emFlags &= ~0x8000;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            EM_MOTION_PAIR(self, motA, motB, 0x98, 0x9C);
            break;
        case 0x202: case 0x203: case 0x213: case 0x216: case 0x217:
        case 0x229: case 0x22A: case 0x24B:
            EM_MOTION_PAIR(self, motA, motB, 0x648, 0x64C);
            break;
        case 0x242: case 0x243: case 0x244:
            EM_MOTION_PAIR(self, motA, motB, 0x35CC, 0x35D0);
            break;
        case 0x256: case 0x27E:
            EM_MOTION_PAIR(self, motA, motB, 0x25AC, 0x25B0);
            break;
        case 0x214: case 0x215: case 0x21A: case 0x21B: case 0x21C:
        case 0x21D: case 0x21E: case 0x22C: case 0x22D: case 0x22E:
        case 0x22F: case 0x248: case 0x249: case 0x24C: case 0x24E:
        case 0x25A:
            EM_MOTION_PAIR(self, motA, motB, 0x10A8, 0x10AC);
            break;
        case 0x225: case 0x24D:
            EM_MOTION_PAIR(self, motA, motB, 0x3C88, 0x3C8C);
            break;
        case 0x252:
            EM_MOTION_PAIR(self, motA, motB, 0x24EC, 0x24F0);
            break;
        case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218:
        case 0x245: case 0x246: case 0x247:
            EM_MOTION_PAIR(self, motA, motB, 0x828, 0x82C);
            break;
        case 0x278: case 0x279:
            EM_MOTION_PAIR(self, motA, motB, 0x1FB0, 0x1FB4);
            if (self->emNo == 0x279)
                ReleaseField6ECByTag564_26B1E8(self);
            break;
        case 0x20C: case 0x24F:
            EM_MOTION_PAIR(self, motA, motB, 0x1EAC, 0x1EB0);
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
            EM_MOTION_PAIR(self, motA, motB, 0x1560, 0x1564);
            break;
        case 0x241:
            EM_MOTION_PAIR(self, motA, motB, 0x3A00, 0x3A04);
            break;
        case 0x209:
            EM_MOTION_PAIR(self, motA, motB, 0x3418, 0x341C);
            break;
        case 0x21F: {
            EM_MOTION_PAIR(self, motA, motB, 0x3418, 0x341C);
            if (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) {
                EM_MOTION_PAIR(self, motA, motB, 0x350C, 0x3510);
            }
            break;
        }
        case 0x250: case 0x251:
            EM_MOTION_PAIR(self, motA, motB, 0x18F0, 0x18F4);
            break;
        case 0x260:
            EM_MOTION_PAIR(self, motA, motB, 0x3038, 0x303C);
            break;
        case 0x264:
            EM_MOTION_PAIR(self, motA, motB, 0x326C, 0x3270);
            break;
        case 0x265:
            if (irand() & 1) {
                EM_MOTION_PAIR(self, motA, motB, 0x3724, 0x3728);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0);
            } else {
                EM_MOTION_PAIR(self, motA, motB, 0x372C, 0x3730);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 1);
            }
            break;
        case 0x26A:
            EM_MOTION_PAIR(self, motA, motB, 0x3D34, 0x3D38);
            break;
        case 0x20F: case 0x210: case 0x226: case 0x270: case 0x271:
        case 0x272: case 0x273: case 0x274:
            EM_MOTION_PAIR(self, motA, motB, 0xCF8, 0xCFC);
            break;
        case 0x211:
            EM_MOTION_PAIR(self, motA, motB, 0x244C, 0x2450);
            break;
        case 0x220: case 0x221: case 0x222:
            EM_MOTION_PAIR(self, motA, motB, 0x1BC0, 0x1BC4);
            break;
        case 0x223:
            EM_MOTION_PAIR(self, motA, motB, 0x2D38, 0x2D3C);
            break;
        case 0x275: case 0x276:
            EM_MOTION_PAIR(self, motA, motB, 0x2274, 0x2278);
            break;
        }
        if (self->unk6EC != 0)
            EM_MOTION_PAIR(self, motA, motB, 0x44C, 0x450);
        func_002A8578(self, motA, motB, 10, 0.0f, sel, 0);
        self->step++;
    case 1:
        if (moveMotion(self) != 0) {
            if (Getplayer()->hp <= 0)
                break;
            switch (self->emNo) {
            case 0x20A: case 0x245:
                if ((irand() & 1) && self->unk6EC == 0) {
                    cEm00_setState(self, 0, 0x67, 0);
                }
                break;
            case 0x205: case 0x207: case 0x224: case 0x241:
                if ((irand() & 1) && self->unk6EC == 0 && func_00294A78(&D_005864F0) == 0
                    && (irand() & 1) && self->playerDist > 16.0f) {
                    D_005864F0.unk541 = 0x5A;
                    switch (irand() & 1) {
                    case 0:
                    default:
                        cEm00_setState(self, 0, 0xC, 0);
                        break;
                    case 1:
                        cEm00_setState(self, 0, 0x11, 0);
                        break;
                    }
                }
                break;
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->emNo != 0x264 && self->emNo != 0x265) {
            /* A guess, as are the other three "from": retail loads pos before it calls
             * Getplayer (0x2120A8). With &self->pos->x here, 2 words differ (of 1024). */
            cVec *from = self->pos;

            d = Turn_dest(&from->x, self->rot.y, &Getplayer()->pos->x, 3.1415927f);
            ad = absf(d);
            if (ad > 0.34906584f) {
                self->step = 2;
                break;
            }
        }
        if (self->emNo == 0x20F && self->playerDist < 16.0f) {
            cEm00_setState(self, 0, 7, 1);
        }
        if (cEmManage_CkPlSorry(&D_005864F0) != 0 && self->playerDist > 9.0f) {
            cEm00_setState(self, 0, 0x6C, 1);
            return;
        }
        if (cEmManage_CkPlCatched(&D_005864F0) != 0 && self->playerDist < 16.0f) {
            cEm00_setState(self, 0, 7, 1);
        }
        break;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        {
            /* With &self->pos->x in the call, 658 words differ (of 1024) (0x2121E4). */
            cVec *from = self->pos;

            if (Turn_dest(&from->x, self->rot.y, &Getplayer()->pos->x, 3.1415927f) < 0.0f) {
                switch (self->emNo) {
                default:
                    EM_MOTION_PAIR(self, motA, motB, 0xB0, 0xB4);
                    break;
                case 0x202: case 0x203: case 0x213: case 0x216: case 0x217:
                case 0x229: case 0x22A: case 0x24B:
                    EM_MOTION_PAIR(self, motA, motB, 0x650, 0x654);
                    break;
                case 0x242: case 0x243: case 0x244:
                    EM_MOTION_PAIR(self, motA, motB, 0x35D4, 0x35D8);
                    break;
                case 0x256: case 0x27E:
                    EM_MOTION_PAIR(self, motA, motB, 0x25DC, 0x25E0);
                    break;
                case 0x214: case 0x215: case 0x21A: case 0x21B: case 0x21C:
                case 0x21D: case 0x21E: case 0x22C: case 0x22D: case 0x22E:
                case 0x22F: case 0x248: case 0x249: case 0x24C: case 0x24E:
                case 0x252: case 0x25A:
                    EM_MOTION_PAIR(self, motA, motB, 0x10B0, 0x10B4);
                    break;
                case 0x225: case 0x24D:
                    EM_MOTION_PAIR(self, motA, motB, 0x3C90, 0x3C94);
                    break;
                case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218:
                case 0x245: case 0x246: case 0x247:
                    EM_MOTION_PAIR(self, motA, motB, 0x830, 0x834);
                    break;
                case 0x278: case 0x279:
                    EM_MOTION_PAIR(self, motA, motB, 0x1FB8, 0x1FBC);
                    break;
                case 0x20C: case 0x24F:
                    EM_MOTION_PAIR(self, motA, motB, 0x1EB4, 0x1EB8);
                    break;
                case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
                    EM_MOTION_PAIR(self, motA, motB, 0x1568, 0x156C);
                    break;
                case 0x241:
                    EM_MOTION_PAIR(self, motA, motB, 0x3A08, 0x3A0C);
                    break;
                case 0x209: case 0x21F:
                    EM_MOTION_PAIR(self, motA, motB, 0x3420, 0x3424);
                    break;
                case 0x250: case 0x251:
                    EM_MOTION_PAIR(self, motA, motB, 0x18F8, 0x18FC);
                    break;
                case 0x260:
                    EM_MOTION_PAIR(self, motA, motB, 0x3040, 0x3044);
                    break;
                case 0x264:
                    EM_MOTION_PAIR(self, motA, motB, 0x3274, 0x3278);
                    break;
                case 0x265: {
                    EM_MOTION_PAIR(self, motA, motB, 0x3734, 0x3738);
                    if (self->unk744 != 0)
                        ForwardAnimParamPairByIndex_27EA50(self->unk744, 4);
                    break;
                }
                case 0x26A:
                    EM_MOTION_PAIR(self, motA, motB, 0x3D34, 0x3D38);
                    break;
                case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270:
                case 0x271: case 0x272: case 0x273: case 0x274:
                    EM_MOTION_PAIR(self, motA, motB, 0xD18, 0xD1C);
                    break;
                case 0x220: case 0x221: case 0x222:
                    EM_MOTION_PAIR(self, motA, motB, 0x1BC8, 0x1BCC);
                    break;
                case 0x223:
                    EM_MOTION_PAIR(self, motA, motB, 0x2D48, 0x2D4C);
                    break;
                case 0x275: case 0x276:
                    EM_MOTION_PAIR(self, motA, motB, 0x227C, 0x2280);
                    break;
                }
            } else {
                switch (self->emNo) {
                default:
                    EM_MOTION_PAIR(self, motA, motB, 0xB0, 0xB4);
                    break;
                case 0x202: case 0x203: case 0x213: case 0x216: case 0x217:
                case 0x229: case 0x22A: case 0x24B:
                    EM_MOTION_PAIR(self, motA, motB, 0x650, 0x654);
                    break;
                case 0x242: case 0x243: case 0x244:
                    EM_MOTION_PAIR(self, motA, motB, 0x35D4, 0x35D8);
                    break;
                case 0x256: case 0x27E:
                    EM_MOTION_PAIR(self, motA, motB, 0x25DC, 0x25E0);
                    break;
                case 0x214: case 0x215: case 0x21A: case 0x21B: case 0x21C:
                case 0x21D: case 0x21E: case 0x22C: case 0x22D: case 0x22E:
                case 0x22F: case 0x248: case 0x249: case 0x24C: case 0x24E:
                case 0x252: case 0x25A:
                    EM_MOTION_PAIR(self, motA, motB, 0x10B0, 0x10B4);
                    break;
                case 0x225: case 0x24D:
                    EM_MOTION_PAIR(self, motA, motB, 0x3C90, 0x3C94);
                    break;
                case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218:
                case 0x245: case 0x246: case 0x247:
                    EM_MOTION_PAIR(self, motA, motB, 0x830, 0x834);
                    break;
                case 0x278: case 0x279:
                    EM_MOTION_PAIR(self, motA, motB, 0x1FB8, 0x1FBC);
                    break;
                case 0x20C: case 0x24F:
                    EM_MOTION_PAIR(self, motA, motB, 0x1EB4, 0x1EB8);
                    break;
                case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
                    EM_MOTION_PAIR(self, motA, motB, 0x1568, 0x156C);
                    break;
                case 0x241:
                    EM_MOTION_PAIR(self, motA, motB, 0x3A08, 0x3A0C);
                    break;
                case 0x209: case 0x21F:
                    EM_MOTION_PAIR(self, motA, motB, 0x3420, 0x3424);
                    break;
                case 0x250: case 0x251:
                    EM_MOTION_PAIR(self, motA, motB, 0x18F8, 0x18FC);
                    break;
                case 0x260:
                    EM_MOTION_PAIR(self, motA, motB, 0x3040, 0x3044);
                    break;
                case 0x264:
                    EM_MOTION_PAIR(self, motA, motB, 0x3274, 0x3278);
                    break;
                case 0x265: {
                    EM_MOTION_PAIR(self, motA, motB, 0x3734, 0x3738);
                    if (self->unk744 != 0)
                        ForwardAnimParamPairByIndex_27EA50(self->unk744, 4);
                    break;
                }
                case 0x26A:
                    EM_MOTION_PAIR(self, motA, motB, 0x3D34, 0x3D38);
                    break;
                case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270:
                case 0x271: case 0x272: case 0x273: case 0x274:
                    EM_MOTION_PAIR(self, motA, motB, 0xD20, 0xD24);
                    break;
                case 0x220: case 0x221: case 0x222:
                    EM_MOTION_PAIR(self, motA, motB, 0x1BC8, 0x1BCC);
                    break;
                case 0x223:
                    EM_MOTION_PAIR(self, motA, motB, 0x2D48, 0x2D4C);
                    break;
                case 0x275: case 0x276:
                    EM_MOTION_PAIR(self, motA, motB, 0x227C, 0x2280);
                    break;
                }
            }
        }
        if (self->unk6EC != 0)
            EM_MOTION_PAIR(self, motA, motB, 0x454, 0x458);
        func_002A8578(self, motA, motB, 10, 0.0f, sel, 0);
        self->step++;
    case 3:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * 0.09817477f);
        moveMotion(self);
        {
            /* As above, 2 words differ (of 1024) without it (0x212598). */
            cVec *from = self->pos;

            d = Turn_dest(&from->x, self->rot.y, &Getplayer()->pos->x, 3.1415927f);
        }
        ad = absf(d);
        if (ad < 0.08726646f)
            self->step = 0;
        break;
    }

    if (Getplayer()->hp <= 0)
        return;
    if (D_005864F0.unk5B5 != 0)
        return;
    if (cEmManage_CkPlCatched(&D_005864F0) != 0)
        return;
    if (func_00262AA8(self) != 0)
        return;
    switch (self->emNo) {
    case 0x220: case 0x221: case 0x222: case 0x264: case 0x265:
        break;
    default:
        if ((self->emFlags2 & CEM00_FLAG2_STORED_WAIT) && self->unk16D8 < 3
            && self->playerDist < 16.0f && self->unk768 >= 1.0471976f) {
            if (self->unk764 > 0.0f) {
                cEm00_setState(self, 0, 9, 1);
            } else {
                cEm00_setState(self, 0, 9, 0);
            }
            return;
        }
        break;
    }

    lim = 25.0f;
    switch (cCoreSave_getGameLevel(&D_00569B70)) {
    default:
    case 1:
        if (self->unk16D8 == 0)
            lim = 1.8f * 1.8f;
        break;
    case 2:
        if (self->unk16D8 < 2)
            lim = 1.8f * 1.8f;
        break;
    case 3:
        if (self->unk16D8 < 3)
            lim = 1.8f * 1.8f;
        break;
    case 4:
        if (self->unk16D8 < 3)
            lim = 1.8f * 1.8f;
        break;
    case 5:
        if (self->unk16D8 < 3)
            lim = 1.8f * 1.8f;
        break;
    }
    if (self->unk16D8 >= 3)
        lim = 64.0f;
    if (self->unk16D8 >= 6)
        lim = 144.0f;
    if (self->unk16D8 < 3) {
        self->timerB = 0;
        if (self->unk768 >= 1.0471976f)
            lim = 0.0f;
    }
    switch (self->emNo) {
    case 0x264:
        lim = 4.0f;
        if (self->unk75C < 0.34906584f)
            lim = 16.0f;
        break;
    case 0x265:
        lim = 4.0f;
        break;
    }
    if (lim < self->playerDist) {
        if (self->timerB != 0) {
            self->timerB--;
        } else {
            switch (self->emNo) {
            case 0x211:
                break;
            default:
                /* Two copies of the result (0x2128B0, 0x2128C8). With ad = absf(d) after
                 * d = the call, 225 words differ (of 1024). */
                ad = d = Turn_dest(&self->pos->x, self->rot.y, &self->unk16A0.x, 3.1415927f);
                ad = absf(ad);
                if (ad > 1.5707964f) {
                    self->emFlags2 |= 1;
                    cEm00_setState(self, 0, 8, 0);
                } else if (self->playerDist > 36.0f || (irand() & 1) || self->unk16EC > 0) {
                    if ((self->emNo == 0x250 || self->emNo == 0x251) && self->playerDist > 64.0f) {
                        cEm00_setState(self, 0, 0xB, 0);
                    } else {
                        cEm00_setState(self, 0, 6, 0);
                    }
                } else if (self->emFlags2 & 0x4000000) {
                    cEm00_setState(self, 0, 6, 0);
                } else {
                    cEm00_setState(self, 0, 5, 0);
                }
                return;
            /* After default, so that retail's branch goes straight to the shared stores
             * (0x21288C). */
            case 0x220: case 0x221: case 0x222:
                cEm00_setState(self, 0, 0x12, 0);
                return;
            }
        }
    } else {
        self->timerB = irand() % 10 * 20 + 60;
    }

    lim = 9.0f;
    switch (cCoreSave_getGameLevel(&D_00569B70)) {
    default:
    case 1:
        if (self->unk16D8 == 0)
            lim = 0.0f;
        break;
    case 2:
        if (self->unk16D8 < 2)
            lim = 0.0f;
        break;
    case 3:
        if (self->unk16D8 < 3)
            lim = 0.0f;
        break;
    case 4:
        if (self->unk16D8 < 3)
            lim = 0.0f;
        break;
    case 5:
        if (self->unk16D8 < 100)
            lim = 0.0f;
        break;
    }
    if (self->playerDist < lim) {
        switch (self->emNo) {
        default:
            cEm00_setState(self, 0, 7, 0);
            break;
        case 0x220: case 0x221: case 0x222:
            cEm00_setState(self, 0, 0x12, 1);
            break;
        }
        return;
    }
    switch (self->emNo) {
    case 0x220: case 0x221: case 0x222:
        break;
    default:
        if (!(self->emFlags2 & CEM00_FLAG2_STORED_WAIT) || (D_007476B0 & 7) != (self->unk17D0 & 7))
            break;
        CVEC_ZERO(dir);
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.1f;
        cVec_applyMatrix(&dir, self->mtx);
        cVec_copy4(&at, &dir);
        near = func_00291010(&D_005864F0, &at, self->rot.y, 1.5f, 1.0471976f, 0, 0, 0);
        if (near != 0) {
            /* As above, 70 words differ (of 1024) without it (0x212B40). */
            cVec *from = self->pos;

            if (Turn_dest(&from->x, self->rot.y,
                          &cGameObj_vGetPos(near)->x, 3.1415927f) < 0.0f) {
                cEm00_setState(self, 0, 9, 1);
            } else {
                cEm00_setState(self, 0, 9, 0);
            }
            return;
        }
        break;
    }
    if (self->emNo == 0x211 && func_0026E7D8(self) != 0)
        return;
    if (func_0024BB68(self) == 0)
        func_0024BDA0(self);
}
