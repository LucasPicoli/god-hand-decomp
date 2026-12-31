/* sn-2.95.3-136 matched TU. */
/* func_00218C48: an enemy's knock-back slide (phase 0x13). fp_hazard_rules "fdiv": retail has two
 * nops before the square root (0x2196BC) and before the divide (0x219730); without it, 1391 for
 * 1395 instructions. */

#include "godhand/angle.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cCamera.h"
#include "godhand/rand.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cOmbb.h"
#include "godhand/capVu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/libm.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"


#define SLIDE_TURN      0.3926991f      /* pi/8 per frame at speed rate 1 */
#define SLIDE_FADE      0.2f            /* tint.w per frame while fading back in */
#define SLIDE_TORCH     0x3B7           /* actorId of the held torch */

/* Whether the enemy keeps its motion side through the recovery: enemy 0x221 does, the others
 * flip a coin for it. A helper is our guess: retail makes the test a value (xori, 0x219894). */
static __inline__ int Em_keepsSide(cEm00 *self)
{
    return self->emNo == 0x221;
}

/* Step 0 starts the slide motion picked by hitKind (1, 3 and 5; 7; the rest) and the enemy
 * number, or the held weapon's (the torch has its own), and the turn time; enemies 0x220 to 0x222
 * start at step 2 instead. Step 1 turns toward the slide target (unk16B0 for hitKind 12, unk16A0
 * otherwise) and gives up (phase 8) when it is more than a quarter turn away. Steps 2-3 aim at
 * unk16A0 and play a motion while turning to the player; steps 4-5 slide toward posB, up to 10
 * units over three frames, faded out; steps 6-7 and 8-9 fade back in while turning to the player
 * (step 9 counts unk568 down and goes back to step 2). Steps 10-11 play the recovery motion: for
 * 150 frames, slideTime left starts the slide again, and after them the reaction ends. Every other
 * step then tests the slide's end: at unk16B0 or out of slideTime, hitKind picks what follows;
 * otherwise hitKinds 2 and 3 end it when the player is close and in sight. */
__attribute__((section(".text.func_00218C48")))
void func_00218C48(cEm00 *self)
{
    cVec ret_;
    cVec tmp_;
    unsigned short sel;
    int motA, motB;
    int end;

    self->emFlags = (self->emFlags | 0x400) & ~0x8000;
    if (self->step == 0) {
        switch (self->emNo) {
        case 0x220: case 0x221: case 0x222:
            self->step = 2;
            break;
        }
    }
    switch (self->step) {
    case 0:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->hitKind) {
        default:
        case 0:
        case 2:
        case 4:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            switch (self->emNo) {
            default:
                EM_MOTION_PAIR(self, motA, motB, 0xC0, 0xC4);
                if (self->hitKind == 0xE)
                    motB = EM_RES_REC(EM_RES(self), 0xC8);
                break;
            case 0x227: case 0x228: case 0x22B: case 0x23A: case 0x24A:
                EM_MOTION_PAIR(self, motA, motB, 0xC0, 0xC8);
                break;
            case 0x213: case 0x217: case 0x229: case 0x22A: case 0x24B:
                EM_MOTION_PAIR(self, motA, motB, 0x660, 0x664);
                if (self->hitKind == 0xE)
                    motB = EM_RES_REC(EM_RES(self), 0x668);
                break;
            case 0x256: case 0x27E:
                EM_MOTION_PAIR(self, motA, motB, 0x25EC, 0x25F0);
                break;
            case 0x202: case 0x203: case 0x216:
                if (self->stepArg != 0) {
                    EM_MOTION_PAIR(self, motA, motB, 0x114, 0x118);
                } else {
                    EM_MOTION_PAIR(self, motA, motB, 0x660, 0x664);
                }
                if (self->hitKind == 0xE)
                    motB = EM_RES_REC(EM_RES(self), 0x668);
                break;
            case 0x242: case 0x243: case 0x244:
                EM_MOTION_PAIR(self, motA, motB, 0x35E4, 0x35E8);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x22C:
            case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C:
            case 0x24E: case 0x252: case 0x25A:
                EM_MOTION_PAIR(self, motA, motB, 0x10C0, 0x10C4);
                if (self->hitKind == 0xE)
                    motB = EM_RES_REC(EM_RES(self), 0x10C8);
                break;
            case 0x225: case 0x24D:
                EM_MOTION_PAIR(self, motA, motB, 0x3CA0, 0x3CA4);
                break;
            case 0x278: case 0x279:
                EM_MOTION_PAIR(self, motA, motB, 0x1FC8, 0x1FCC);
                if (self->hitKind == 0xE)
                    motB = EM_RES_REC(EM_RES(self), 0x1FD0);
                break;
            case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218: case 0x245:
            case 0x246: case 0x247:
                EM_MOTION_PAIR(self, motA, motB, 0x840, 0x844);
                if (self->hitKind == 0xE)
                    motB = EM_RES_REC(EM_RES(self), 0x848);
                break;
            case 0x20C: case 0x24F:
                EM_MOTION_PAIR(self, motA, motB, 0x1EC4, 0x1EC8);
                if (self->hitKind == 0xE)
                    motB = EM_RES_REC(EM_RES(self), 0x1ECC);
                break;
            case 0x250: case 0x251:
                EM_MOTION_PAIR(self, motA, motB, 0x1908, 0x190C);
                if (self->hitKind == 0xE)
                    motB = EM_RES_REC(EM_RES(self), 0x1910);
                break;
            case 0x260:
                EM_MOTION_PAIR(self, motA, motB, 0x3050, 0x3054);
                break;
            case 0x264:
                EM_MOTION_PAIR(self, motA, motB, 0x3274, 0x3278);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
                EM_MOTION_PAIR(self, motA, motB, 0x1578, 0x157C);
                if (self->hitKind == 0xE)
                    motB = EM_RES_REC(EM_RES(self), 0x1580);
                break;
            case 0x241:
                EM_MOTION_PAIR(self, motA, motB, 0x3A18, 0x3A1C);
                break;
            case 0x209: case 0x21F:
                EM_MOTION_PAIR(self, motA, motB, 0x3430, 0x3434);
                if (self->hitKind == 0xE)
                    motB = EM_RES_REC(EM_RES(self), 0x3438);
                break;
            case 0x20F:
                EM_MOTION_PAIR(self, motA, motB, 0xD10, 0xD14);
                break;
            case 0x210: case 0x226:
                EM_MOTION_PAIR(self, motA, motB, 0xD38, 0xD3C);
                break;
            case 0x211:
                EM_MOTION_PAIR(self, motA, motB, 0x2454, 0x2458);
                break;
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                EM_MOTION_PAIR(self, motA, motB, 0x2154, 0x2158);
                break;
            case 0x223:
                EM_MOTION_PAIR(self, motA, motB, 0x2D54, 0x2D58);
                break;
            case 0x265:
                EM_MOTION_PAIR(self, motA, motB, 0x3734, 0x3738);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 4);
                break;
            case 0x220: case 0x221: case 0x222:
                /* (cObj *): the enemy is the sound's object; it starts with cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xA, (cObj *)self,
                                   0, 0, 0, 0);
                EM_MOTION_PAIR(self, motA, motB, 0x1BD0, 0x1BD4);
                break;
            case 0x275: case 0x276:
                EM_MOTION_PAIR(self, motA, motB, 0x228C, 0x2290);
                break;
            }
            break;
        case 1: case 3: case 5:
            switch (self->emNo) {
            default:
                EM_MOTION_PAIR(self, motA, motB, 0xB0, 0xB4);
                break;
            case 0x202: case 0x203: case 0x213: case 0x216: case 0x217: case 0x229:
            case 0x22A: case 0x24B:
                EM_MOTION_PAIR(self, motA, motB, 0x650, 0x654);
                break;
            case 0x242: case 0x243: case 0x244:
                EM_MOTION_PAIR(self, motA, motB, 0x35D4, 0x35D8);
                break;
            case 0x256: case 0x27E:
                EM_MOTION_PAIR(self, motA, motB, 0x25DC, 0x25E0);
                break;
            case 0x214: case 0x215: case 0x21A: case 0x21B: case 0x21C: case 0x21D:
            case 0x21E: case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248:
            case 0x249: case 0x24C: case 0x24E: case 0x252: case 0x25A:
                EM_MOTION_PAIR(self, motA, motB, 0x10B0, 0x10B4);
                break;
            case 0x225: case 0x24D:
                EM_MOTION_PAIR(self, motA, motB, 0x3C90, 0x3C94);
                break;
            case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218: case 0x245:
            case 0x246: case 0x247:
                EM_MOTION_PAIR(self, motA, motB, 0x830, 0x834);
                break;
            case 0x278: case 0x279:
                EM_MOTION_PAIR(self, motA, motB, 0x1FB8, 0x1FBC);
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
            case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271:
            case 0x272: case 0x273: case 0x274:
                EM_MOTION_PAIR(self, motA, motB, 0xD00, 0xD04);
                break;
            case 0x220: case 0x221: case 0x222:
                /* (cObj *): the enemy is the sound's object; it starts with cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xA, (cObj *)self,
                                   0, 0, 0, 0);
                EM_MOTION_PAIR(self, motA, motB, 0x1BC8, 0x1BCC);
                break;
            case 0x223:
                EM_MOTION_PAIR(self, motA, motB, 0x2D48, 0x2D4C);
                break;
            case 0x275: case 0x276:
                EM_MOTION_PAIR(self, motA, motB, 0x227C, 0x2280);
                break;
            case 0x265:
                EM_MOTION_PAIR(self, motA, motB, 0x3734, 0x3738);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 4);
                break;
            }
            break;
        case 7:
            switch (self->emNo) {
            default:
                EM_MOTION_PAIR(self, motA, motB, 0x114, 0x118);
                break;
            case 0x202: case 0x203: case 0x213: case 0x216: case 0x217: case 0x229:
            case 0x22A: case 0x24B:
                /* the default's pair: retail has both copies (0x219188, 0x219198) */
                EM_MOTION_PAIR(self, motA, motB, 0x114, 0x118);
                break;
            case 0x256: case 0x27E:
                EM_MOTION_PAIR(self, motA, motB, 0xC0, 0xC4);
                break;
            case 0x242: case 0x243: case 0x244:
                EM_MOTION_PAIR(self, motA, motB, 0x35E4, 0x35E8);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x22C:
            case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C:
            case 0x24E: case 0x252: case 0x25A:
                EM_MOTION_PAIR(self, motA, motB, 0x10C0, 0x10C4);
                break;
            case 0x225: case 0x24D:
                EM_MOTION_PAIR(self, motA, motB, 0x3CA0, 0x3CA4);
                break;
            case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218: case 0x245:
            case 0x246: case 0x247:
                EM_MOTION_PAIR(self, motA, motB, 0x840, 0x844);
                break;
            case 0x278: case 0x279:
                EM_MOTION_PAIR(self, motA, motB, 0x1FC8, 0x1FCC);
                break;
            case 0x20C: case 0x24F:
                EM_MOTION_PAIR(self, motA, motB, 0x1EC4, 0x1EC8);
                break;
            case 0x250: case 0x251:
                EM_MOTION_PAIR(self, motA, motB, 0x1908, 0x190C);
                break;
            case 0x260:
                EM_MOTION_PAIR(self, motA, motB, 0x3050, 0x3054);
                break;
            case 0x264:
                EM_MOTION_PAIR(self, motA, motB, 0x3274, 0x3278);
                break;
            case 0x265:
                EM_MOTION_PAIR(self, motA, motB, 0x3734, 0x3738);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 4);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
                EM_MOTION_PAIR(self, motA, motB, 0x1578, 0x157C);
                break;
            case 0x241:
                EM_MOTION_PAIR(self, motA, motB, 0x3A18, 0x3A1C);
                break;
            case 0x209: case 0x21F:
                EM_MOTION_PAIR(self, motA, motB, 0x3430, 0x3434);
                break;
            case 0x20F:
                EM_MOTION_PAIR(self, motA, motB, 0xD10, 0xD14);
                break;
            case 0x210: case 0x226:
                EM_MOTION_PAIR(self, motA, motB, 0xD38, 0xD3C);
                break;
            case 0x211:
                EM_MOTION_PAIR(self, motA, motB, 0x2454, 0x2458);
                break;
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                EM_MOTION_PAIR(self, motA, motB, 0x2154, 0x2158);
                break;
            case 0x220: case 0x221: case 0x222:
                /* (cObj *): the enemy is the sound's object; it starts with cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xA, (cObj *)self,
                                   0, 0, 0, 0);
                EM_MOTION_PAIR(self, motA, motB, 0x1BD0, 0x1BD4);
                break;
            case 0x223:
                EM_MOTION_PAIR(self, motA, motB, 0x2D54, 0x2D58);
                break;
            case 0x275: case 0x276:
                EM_MOTION_PAIR(self, motA, motB, 0x228C, 0x2290);
                break;
            }
            break;
        }
        if (self->unk6EC != 0) {
            EM_MOTION_PAIR(self, motA, motB, 0x4B8, 0x4BC);
            if (self->unk6EC->base.actorId == SLIDE_TORCH) {
                EM_MOTION_PAIR(self, motA, motB, 0x4F4, 0x4F8);
            }
        }
        func_002A8578(self, motA, motB, 0xA, 0.0f, sel, 0);
        self->timerA = 90;
        self->step++;
        /* fall through */
    case 1:
        {
            float d;

            if (self->hitKind == 0xC)
                d = Turn_dest(&self->pos->x, self->rot.y, &self->unk16B0.x, 3.14159274f);
            else
                d = Turn_dest(&self->pos->x, self->rot.y, &self->unk16A0.x, 3.14159274f);
            if (d < 0.0f)
                d = -d;
            if (d > 1.57079637f) {
                self->emFlags2 |= 1;
                cEm00_setState(self, 0, 8, 1);
            } else if (self->hitKind == 0xC) {
                /* (cGameObj *): the enemy starts with cGameObj's fields. */
                cGameObj_SetTgtTurn((cGameObj *)self, &self->unk16B0,
                                    self->speedRate * SLIDE_TURN);
            } else {
                /* (cGameObj *): the enemy starts with cGameObj's fields. */
                cGameObj_SetTgtTurn((cGameObj *)self, &self->unk16A0,
                                    self->speedRate * SLIDE_TURN);
            }
        }
        moveMotion(self);
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 2:
        cVec_copy3(&self->posB, &self->unk16A0);
        cVec_copy3(&self->unk5E0, &self->unk16A0);
        CVEC_SUB_SPLIT(&self->posB, self->pos);
        cVec_copy3(&self->home, &ret_);
        self->tint.w = 1.0f;
        self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1BE8), EM_RES_REC(EM_RES(self), 0x1BEC),
                      2, 0.0f, sel, 0);
        self->step++;
        /* fall through */
    case 3:
        self->emFlags |= 0x8000000;
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * SLIDE_TURN);
        if (moveMotion(self) != 0)
            self->step++;
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 4:
        {
            float len;

            self->tint.w = 0.0f;
            self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
            /* (cObj *): the enemy is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0x21, (cObj *)self,
                               0, 0, 0, 0);
            CVEC_SUB_BOUND(&self->posB, self->pos);
            cVec_copy3(&self->home, &ret_);
            self->home.y = 0.0f;
            len = sqrtf(capVu0LengthSq(&self->home));
            if (10.0f < len)
                len = 10.0f;
            /* scale home to length 1, through the return slot */
            cVec_unitOf(&tmp_, &self->home);
            CVEC_COPY(ret_, &tmp_);
            cVec_copy3(&self->home, &ret_);
            CVEC_MUL_SCALAR(self->home, len);
            self->timer = 3.0f;
            CVEC_MUL_SCALAR(self->home, 1.0f / 3.0f);
            self->step++;
        }
        /* fall through */
    case 5:
        self->emFlags |= 0x8000000;
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * SLIDE_TURN);
        moveMotion(self);
        CVEC_INIT_MUL_S_COPY(ret_, tmp_, &self->home, self->speedRate);
        CVEC_ADD_TO(*self->pos, &ret_);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f)
            self->step++;
        break;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        if (!Em_keepsSide(self)) {
            if (irand() & 1)
                self->unk17C3 = 1;
            else
                self->unk17C3 = 0;
            sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        }
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1BF0), EM_RES_REC(EM_RES(self), 0x1BF4),
                      2, 0.0f, sel, 0);
        self->step++;
        /* fall through */
    case 7:
        self->emFlags |= 0x8000000;
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * SLIDE_TURN);
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        self->tint.w += self->speedRate * SLIDE_FADE;
        if (self->tint.w > 1.0f) {
            self->tint.w = 1.0f;
            self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
        if (moveMotion(self) != 0) {
            if (func_00262AA8(self) != 0)
                break;
            self->step++;
        }
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 8:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1BC0), EM_RES_REC(EM_RES(self), 0x1BC4),
                      0xA, 0.0f, sel, 0);
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        default:
        case 1:
            self->unk568 = 30;
            break;
        case 2:
            self->unk568 = 20;
            break;
        case 3:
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
        if (self->playerDist < 4.0f)
            self->unk568 = 15;
        self->step++;
        /* fall through */
    case 9:
        self->emFlags |= 0x8000000;
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos,
                            self->speedRate * 0.19634955f);
        moveMotion(self);
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        self->tint.w += self->speedRate * SLIDE_FADE;
        if (self->tint.w > 1.0f) {
            self->tint.w = 1.0f;
            self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
        if (--self->unk568 <= 0)
            self->step = 2;
        break;
    case 10:
        self->emFlags = (self->emFlags | 2) & ~0x8000;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            EM_MOTION_PAIR(self, motA, motB, 0x98, 0x9C);
            break;
        case 0x202: case 0x203: case 0x213: case 0x216: case 0x217: case 0x229:
        case 0x22A: case 0x24B:
            EM_MOTION_PAIR(self, motA, motB, 0x648, 0x64C);
            break;
        case 0x242: case 0x243: case 0x244:
            EM_MOTION_PAIR(self, motA, motB, 0x35CC, 0x35D0);
            break;
        case 0x256: case 0x27E:
            EM_MOTION_PAIR(self, motA, motB, 0x25AC, 0x25B0);
            break;
        case 0x214: case 0x215: case 0x21A: case 0x21B: case 0x21C: case 0x21D:
        case 0x21E: case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248:
        case 0x249: case 0x24C: case 0x24E: case 0x25A:
            EM_MOTION_PAIR(self, motA, motB, 0x10A8, 0x10AC);
            break;
        case 0x225: case 0x24D:
            EM_MOTION_PAIR(self, motA, motB, 0x3C88, 0x3C8C);
            break;
        case 0x252:
            EM_MOTION_PAIR(self, motA, motB, 0x24EC, 0x24F0);
            break;
        case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218: case 0x245:
        case 0x246: case 0x247:
            EM_MOTION_PAIR(self, motA, motB, 0x828, 0x82C);
            break;
        case 0x278: case 0x279:
            EM_MOTION_PAIR(self, motA, motB, 0x1FB0, 0x1FB4);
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
        case 0x209: case 0x21F:
            EM_MOTION_PAIR(self, motA, motB, 0x3418, 0x341C);
            break;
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
            EM_MOTION_PAIR(self, motA, motB, 0x3724, 0x3728);
            if (self->unk744 != 0)
                ForwardAnimParamPairByIndex_27EA50(self->unk744, 0);
            break;
        case 0x20F: case 0x210: case 0x226: case 0x270: case 0x271: case 0x272:
        case 0x273: case 0x274:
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
        if (self->unk6EC != 0) {
            EM_MOTION_PAIR(self, motA, motB, 0x44C, 0x450);
        }
        func_002A8578(self, motA, motB, 0xA, 0.0f, sel, 0);
        self->unk568 = 150;
        self->step++;
        /* fall through */
    case 11:
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * EM_TURN_RATE);
        self->emFlags |= 0x400;
        moveMotion(self);
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (--self->unk568 >= 0) {
            if (self->slideTime > 0.0f)
                self->step = 0;
        } else {
            self->emFlags2 |= 1;
            func_002705D8(self);
        }
        return;
    }
    end = 0;
    if (capVu0MagnitudeSqXZ(&self->unk16B0.x, &self->pos->x) < 1.0f) {
        float dy = self->unk16B0.y - self->pos->y;

        dy = absf(dy);
        if (dy < 1.0f)
            end = 1;
    }
    if (self->slideTime <= 0.0f)
        end = 2;
    if (end != 0) {
        self->slideTime = 0.0f;
        switch (self->hitKind) {
        case 4: case 5: case 12:
            cEm00_setAction(self, 0, 0x13, 10, self->stepArg);
            return;
        case 6:
            self->emFlags &= ~2u;
            cEm00_setState(self, 0, 3, 0);
            break;
        case 8:
            if (end == 1) {
                cEm00_setState(self, 0, 0x73, 0);
                break;
            }
            self->emFlags2 |= 1;
            func_002705D8(self);
            return;
        default:
        case 0:
        case 1:
        case 2:
        case 3:
        case 7:
        case 14:
            self->emFlags2 |= 1;
            func_002705D8(self);
            return;
        case 9:
            if (self->emNo == 0x20A || self->emNo == 0x245) {
                cEm00_setState(self, 0, 0x66, 2);
                break;
            }
            cEm00_setAction(self, 0, 0x13, 10, self->stepArg);
            return;
        case 10:
            switch (self->emNo) {
            default:
                cEm00_setAction(self, 0, 0x13, 10, self->stepArg);
                return;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                self->emFlags &= ~0x20000000;
                self->setData.appPattern = 4;
                cEm00_setState(self, 0, 1, 0);
                break;
            }
            break;
        case 11:
            self->emFlags &= ~0x20000000;
            cEm00_setState(self, 0, 0x14, 0);
            break;
        case 13:
            if (end == 1) {
                cOmbb *bb = func_002948C8(&D_005864F0, self->unk17B1);

                if (bb != 0 && self->unk6EC != 0 && cOmbb_ckFire(bb) == 0
                    && self->unk6EC->base.actorId == SLIDE_TORCH) {
                    cEm00_setState(self, 0, 0x85, 0);
                    break;
                }
            }
            func_002705D8(self);
            return;
        case 15: case 16:
            self->emFlags &= ~0x20000000;
            if (cEmManage_findEma2Near(&D_005864F0, self->pos, 3.0f) == 0) {
                func_002705D8(self);
                return;
            }
            cEm00_setState(self, 0, 0x71, 1);
            break;
        }
        return;
    }
    if (self->hitKind < 4) {
        if (self->hitKind >= 2 && self->playerDist < 25.0f) {
            /* The line test's points are the shared vector temporaries. from is our guess: retail
             * holds ret_'s address in $s0 from 0x21A0FC to the call. */
            cVec *from = &ret_;

            CVEC_ZERO(ret_);
            CVEC_ZERO(tmp_);
            cVec_copy3(from, self->pos);
            CVEC_ASSIGN(tmp_, Getplayer()->pos);
            ret_.y += 0.5f;
            tmp_.y += 0.5f;
            if (ChkLine(from, &tmp_, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 0) {
                self->slideTime = 0.0f;
                self->emFlags |= 2;
                self->emFlags2 |= 1;
                func_002705D8(self);
            }
        }
    }
    if (func_0024BB68(self) == 0)
        func_0024BDA0(self);
}
