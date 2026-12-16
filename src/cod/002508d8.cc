/* sn-2.95.3-136 matched TU. */
/* C++ for the frame: step 0's hit vector, step 1's child count (the dead
 * store of cGameObj_childAt) and the step frames share retail's slots at 0x0
 * and 0x10. */
extern "C" {

#include "godhand/angle.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/vu0.h"

/* No header declares these yet; the definitions' types (main's other units
 * declare them locally too). */
extern void InitRenderStruct_2A8608(cGameObj *a0, int a1, int a2, int a3, int t0, void *t1);
extern int cEm00_startHitUnitAim(cEm00 *self);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern void cOmWeapon_setFall(cOmWeapon *self);
extern void KillEffect(int a0, int a1, int a2);
extern void func_002717D0(void *a0);
extern unsigned int func_00271EB0(cEm00 *self);
extern int func_002740D8(char *a0);
extern void func_00274FE8(void *a0);
extern void func_0027DB50(char *obj, unsigned int mode);
extern int func_0026F1D8(void *a0);
extern int irand(void);

/* The frame: home * speedRate is built in tmp and returned in ret, as the
 * C++ operator* returns it, then assigned to nullSpeed (0025d0b8.c's form). */
typedef struct StepFrame {
    cVec ret;
    cVec tmp;
} StepFrame;

/* Rooms 0x801 and 0x806, where some enemies use another second motion record. An inline
 * function returning the test makes cc1 build the flag and branch on it (1528 for 1510
 * instructions). */
#define EM_IN_ROOM_801_806 (GAMEWORK_AT(room) == 0x801 || GAMEWORK_AT(room) == 0x806)

/* Phase 4 of the enemy phase table D_003BF738 (its pointer at 0x3BF75C): the
 * knock-back hit reaction. The timers count speedRate a frame.
 * Step 0 starts the hit. Most enemies drop the held weapon one time in four
 * (enemy 0x279 breaks it).
 * With a take and stepArg 0, the enemy turns to face the attacker, against
 * the push (the push angle + pi); when it already faces within 90 degrees of
 * the push (hit from behind), it faces along the push and stepArg becomes 1.
 * stepArg 2 doesn't turn. With a take the knock-back lasts 30 at speed 1.5;
 * without one, or with stepArg 1, it lasts 5 at speed 0.3 and stepArg
 * becomes 1. With stepArg 0 or 2 the speed is negated. When
 * func_002740D8 returns nonzero, unk17C3 is set to 0 or 1 at random, and the
 * motion calls take it as 0 or 2. Then the motion for the enemy number and
 * stepArg (stepArg 2 keeps the motion it has), and the hit sounds and effects.
 * Step 1 runs the knock-back (with stepArg 2 it turns toward the player and
 * spins child part 0). A frame where func_00271EB0 returns 1 or 2 ends there.
 * It goes to step 2 once the enemy moved less than speedRate from posA on six
 * frames (timerB), to step 6 once the knock-back time is up with emFlags bit
 * 0x4000000 set, and dies (cEm00_setState(2, 2, 1): func_0025F1F0 clears hp,
 * fades the body out and releases the enemy) after 90.
 * Steps 2-3 play the stop motion; at half hp or less step 2 drops weapon36D
 * one time in two. Step 3 goes to step 4 once the motion ends or sequence
 * flag 0x10 is set, with emFlags bit 0x4000000 set, and dies the same way
 * after 60.
 * Steps 4-5 play the recovery motion. When it ends, an enemy with no hp falls
 * (cEm00_setState(2, 0, 0) for enemies 0x264 and 0x265, Em_endFlinchDown for
 * the others); otherwise it picks the next action by enemy number
 * (func_002705D8, func_00274FE8 or cEm00_startHitUnitAim). Before that, on a
 * frame with sequence flag 0x10 set, any enemy with no hp falls
 * (Em_endFlinchDown), and all but eleven enemy numbers may counter attack
 * (phase 0x14): when slowFlinch and unk56E are set, func_0026F1D8 returns 0,
 * the player is closer than 2 (playerDist is squared), and either irand() & 3
 * is nonzero or the game level is 3 or more. The try
 * clears unk56E.
 * Steps 6-7 play the slide-out motion (step 7 slows it by 0.95 a frame); when it
 * ends, an enemy with no hp falls (Em_endFlinchDown, already at sequence
 * flag 0x10), and the others aim a hit unit (cEm00_startHitUnitAim) or go on
 * with func_00274FE8. */
__attribute__((section(".text.cEm00_stepKnockBack")))
void cEm00_stepKnockBack(cEm00 *self)
{
    unsigned short sel;
    unsigned int hit;
    int motA, motB;

    self->emFlags |= EMFLAG_ARMOR;
    switch (self->step) {
    case 0:
        if (self->unk6EC != 0) {
            switch (self->emNo) {
            default:
                if (!(irand() & 3))
                    ReleaseField6ECByTag564_26B1E8(self);
                break;
            case 0x227: case 0x228: case 0x229: case 0x22A: case 0x22B: case 0x22C:
            case 0x22D: case 0x22E: case 0x22F: case 0x23A: case 0x24A: case 0x24B:
            case 0x25A:
                break;
            }
        }
        self->unk1710 = 0;
        if (self->take != 0 && self->stepArg != 1) {
            if (self->stepArg == 0) {
                StepFrame f;    /* retail's slot at 0; a cVec of its own: 1511 for 1510 */
                float ang;
                float turn;

                VU0_LQC2_SQC2_MEM(4, &f.ret, &self->take->hitVec);
                /* z through a local: retail loads z (lwc1 $f13) before x for
                 * capVu0Atan2, as in 0025b6e8.c; f.ret.z passed directly: 2 words. */
                float z = f.ret.z;
                ang = capVu0Atan2(f.ret.x, z);
                turn = Turn_dest_dir(self->rot.y, ang, 3.14159274f);
                turn = absf(turn);
                if (turn < 1.57079637f) {
                    self->stepArg = 1;
                    self->rot.y = ang;
                } else {
                    self->rot.y = ang + 3.14159274f;
                    self->rot.y = Adjust_theta(self->rot.y);
                }
            }
            self->timer2 = 30.0f;
            self->home.z = 1.5f;
            self->home.w = 1.0f;
            self->home.x = 0.0f;    /* in both arms, the arms' common tail; once after: 2 words */
            self->home.y = 0.0f;
        } else {
            self->timer2 = 5.0f;
            self->home.z = 0.3f;
            self->stepArg = 1;
            self->home.x = 0.0f;
            self->home.y = 0.0f;
        }
        if (func_002740D8((char *)self) != 0) { /* (char *): its definition takes a byte pointer */
            if (irand() & 1)
                self->unk17C3 = 1;
            else
                self->unk17C3 = 0;
        }
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->stepArg) {
        default:
        case 0:
            switch (self->emNo) {
            default:
            case 0x27E:
                motA = EM_RES_REC(EM_RES(self), 0x570);
                motB = EM_RES_REC(EM_RES(self), 0x574);
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x570);
                motB = EM_RES_REC(EM_RES(self), 0x574);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE6C);
                motB = EM_RES_REC(EM_RES(self), 0xE70);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA28);
                motB = EM_RES_REC(EM_RES(self), 0xA2C);
                break;
            case 0x250: case 0x251:
                motA = EM_RES_REC(EM_RES(self), 0xA28);
                motB = EM_RES_REC(EM_RES(self), 0xA2C);
                /* (cObj *): the enemy is the sound's object; it starts with cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0x23, (cObj *)self,
                                   0, 0, 0, 0);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0x3164);
                motB = EM_RES_REC(EM_RES(self), 0x3168);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3338);
                motB = EM_RES_REC(EM_RES(self), 0x333C);
                if (self->subA != 0)
                    func_0027DB50((char *)self->subA, 0);    /* an int field; it takes char * */
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3850);
                motB = EM_RES_REC(EM_RES(self), 0x3854);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2A);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16D0);
                motB = EM_RES_REC(EM_RES(self), 0x16D4);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16D0);
                motB = EM_RES_REC(EM_RES(self), 0x16D4);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x570);
                motB = EM_RES_REC(EM_RES(self), 0x574);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E84);
                motB = EM_RES_REC(EM_RES(self), 0x2E88);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x1298);
                motB = EM_RES_REC(EM_RES(self), 0x129C);
                break;
            }
            func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
            self->home.z = -self->home.z;
            break;
        case 1:
            switch (self->emNo) {
            default:
            case 0x27E:
                motA = EM_RES_REC(EM_RES(self), 0x594);
                motB = EM_RES_REC(EM_RES(self), 0x598);
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x594);
                motB = EM_RES_REC(EM_RES(self), 0x598);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE8C);
                motB = EM_RES_REC(EM_RES(self), 0xE90);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA48);
                motB = EM_RES_REC(EM_RES(self), 0xA4C);
                break;
            case 0x250: case 0x251:
                motA = EM_RES_REC(EM_RES(self), 0xA48);
                motB = EM_RES_REC(EM_RES(self), 0xA4C);
                /* (cObj *): the enemy is the sound's object; it starts with cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0x23, (cObj *)self,
                                   0, 0, 0, 0);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0x3164);
                motB = EM_RES_REC(EM_RES(self), 0x3168);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3350);
                motB = EM_RES_REC(EM_RES(self), 0x3354);
                if (self->subA != 0)
                    func_0027DB50((char *)self->subA, 3);    /* an int field; it takes char * */
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3868);
                motB = EM_RES_REC(EM_RES(self), 0x386C);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2D);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16F0);
                motB = EM_RES_REC(EM_RES(self), 0x16F4);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16F0);
                motB = EM_RES_REC(EM_RES(self), 0x16F4);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x594);
                motB = EM_RES_REC(EM_RES(self), 0x598);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E84);
                motB = EM_RES_REC(EM_RES(self), 0x2E88);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12B8);
                motB = EM_RES_REC(EM_RES(self), 0x12BC);
                break;
            }
            func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
            break;
        case 2:
            self->home.z = -self->home.z;
            moveMotion(self);
            break;
        }
        self->timer = 0.0f;
        self->timerB = 0;
        /* (cObj *): the enemy is the sound's object; it starts with cObj. */
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xC, (cObj *)self, 0, 0, 0, 0);
        cEmManage_setBigHitEff(&D_005864F0);
        func_002717D0(self);
        switch (self->emNo) {
        default:
            /* (cObj *): the enemy is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x2B, (cObj *)self, 0, 0, 0, 0);
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x2E, (cObj *)self, 0, 0, 0, 0);
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            /* (cObj *): the enemy is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x1E, (cObj *)self, 0, 0, 0, 0);
            break;
        }
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        InitRenderStruct_2A8608((cGameObj *)self, 0x58, 4, 0, 2, 0);
        InitRenderStruct_2A8608((cGameObj *)self, 0x58, 8, 0, 2, 0);
        self->step++;
        /* fall through */
    case 1:
        if (self->stepArg == 2) /* (cGameObj *): the enemy starts with cGameObj's fields. */
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, 0.39269909f);
        if (self->stepArg == 2) {
            /* cGameObj_childAt's count; retail stores it at sp+0, unread. frame[1]
             * is 1508 for 1510 instructions; 2, 3 and 4 match. */
            int frame[3];
            /* (cGameObj *): the enemy starts with cGameObj's fields. */
            struct cOmBase *part = cGameObj_childAt((cGameObj *)self, frame, 0);

            part->rot.z += self->speedRate * 0.52359879f;
            part->rot.z = Adjust_theta(part->rot.z);
        } else {
            moveMotion(self);
        }
        {
            StepFrame f;
            float s = self->speedRate;  /* into the macro directly: 12 words */
            cVec *t = &f.tmp;   /* through t, as 0025d0b8.c; at both sites, 23 words else */

            VU0_LQC2(4, &self->home, 0);
            VU0_SQC2_MEM(4, &f.tmp, 0);
            VU0_VSCALE_XYZ_MEM(&f.tmp, 0, s);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &f.ret, 0);
            cVec_copy3(&self->nullSpeed, &f.ret);
        }
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->hitFlash < 3.0f)
            self->hitFlash = 3.0f;
        cEm00_armAttackGive(self, 1);
        hit = func_00271EB0(self);
        /* Nested: `hit != 0 && hit < 3` folds into one range test (2 words). */
        if (hit != 0) {
            if (hit < 3)
                break;
        }
        if (capVu0MagnitudeSqXZ(&self->posA.x, &self->pos->x) < self->speedRate * self->speedRate
            && ++self->timerB >= 6) {
            self->step = 2;
            break;
        }
        self->timer += self->speedRate;
        if (self->timer2 <= self->timer && (self->emFlags & 0x4000000)) {
            self->step = 6;
            break;
        }
        if (self->timer > 90.0f) {
            cEm00_setState(self, 2, 2, 1);
        }
        break;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        if (self->stepArg == 0) {
            switch (self->emNo) {
            default:
                if (EM_IN_ROOM_801_806) {
                    motA = EM_RES_REC(EM_RES(self), 0x578);
                    motB = EM_RES_REC(EM_RES(self), 0x580);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x578);
                    motB = EM_RES_REC(EM_RES(self), 0x57C);
                }
                break;
            case 0x256: case 0x27E:
                if (self->hp <= 0) {
                    if (EM_IN_ROOM_801_806) {
                        motA = EM_RES_REC(EM_RES(self), 0x578);
                        motB = EM_RES_REC(EM_RES(self), 0x580);
                    } else {
                        motA = EM_RES_REC(EM_RES(self), 0x578);
                        motB = EM_RES_REC(EM_RES(self), 0x57C);
                    }
                } else if (EM_IN_ROOM_801_806) {
                    motA = EM_RES_REC(EM_RES(self), 0x2C1C);
                    motB = EM_RES_REC(EM_RES(self), 0x2C24);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x2C1C);
                    motB = EM_RES_REC(EM_RES(self), 0x2C20);
                }
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x578);
                motB = EM_RES_REC(EM_RES(self), 0x57C);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE74);
                motB = EM_RES_REC(EM_RES(self), 0xE78);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278:
                motA = EM_RES_REC(EM_RES(self), 0xA30);
                motB = EM_RES_REC(EM_RES(self), 0xA34);
                break;
            case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0x20AC);
                motB = EM_RES_REC(EM_RES(self), 0x20B0);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0x316C);
                motB = EM_RES_REC(EM_RES(self), 0x3170);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3340);
                motB = EM_RES_REC(EM_RES(self), 0x3344);
                if (self->subA != 0)
                    func_0027DB50((char *)self->subA, 1);    /* an int field; it takes char * */
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3858);
                motB = EM_RES_REC(EM_RES(self), 0x385C);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2B);
                KillEffect((int)self, 1, 2);    /* its definition takes an int */
                self->emFlags2 &= ~0x20000000;
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16D8);
                motB = EM_RES_REC(EM_RES(self), 0x16DC);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16D8);
                motB = EM_RES_REC(EM_RES(self), 0x16DC);
                break;
            case 0x220: case 0x221: case 0x222:
                if (EM_IN_ROOM_801_806) {
                    motA = EM_RES_REC(EM_RES(self), 0x578);
                    motB = EM_RES_REC(EM_RES(self), 0x580);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x578);
                    motB = EM_RES_REC(EM_RES(self), 0x57C);
                }
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E8C);
                motB = EM_RES_REC(EM_RES(self), 0x2E90);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12A0);
                motB = EM_RES_REC(EM_RES(self), 0x12A4);
                break;
            }
        } else {
            switch (self->emNo) {
            default:
            case 0x27E:
                if (EM_IN_ROOM_801_806) {
                    motA = EM_RES_REC(EM_RES(self), 0x59C);
                    motB = EM_RES_REC(EM_RES(self), 0x5A4);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x59C);
                    motB = EM_RES_REC(EM_RES(self), 0x5A0);
                }
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x59C);
                motB = EM_RES_REC(EM_RES(self), 0x5A0);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE94);
                motB = EM_RES_REC(EM_RES(self), 0xE98);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA50);
                motB = EM_RES_REC(EM_RES(self), 0xA54);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0x316C);
                motB = EM_RES_REC(EM_RES(self), 0x3170);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3358);
                motB = EM_RES_REC(EM_RES(self), 0x335C);
                if (self->subA != 0)
                    func_0027DB50((char *)self->subA, 4);    /* an int field; it takes char * */
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3870);
                motB = EM_RES_REC(EM_RES(self), 0x3874);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2E);
                KillEffect((int)self, 1, 2);    /* its definition takes an int */
                self->emFlags2 &= ~0x20000000;
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16F8);
                motB = EM_RES_REC(EM_RES(self), 0x16FC);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16F8);
                motB = EM_RES_REC(EM_RES(self), 0x16FC);
                break;
            case 0x220: case 0x221: case 0x222:
                if (EM_IN_ROOM_801_806) {
                    motA = EM_RES_REC(EM_RES(self), 0x59C);
                    motB = EM_RES_REC(EM_RES(self), 0x5A4);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x59C);
                    motB = EM_RES_REC(EM_RES(self), 0x5A0);
                }
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E8C);
                motB = EM_RES_REC(EM_RES(self), 0x2E90);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12C0);
                motB = EM_RES_REC(EM_RES(self), 0x12C4);
                break;
            }
        }
        if (self->weapon36D != 0 && self->hpMax / 2 >= self->hp && (irand() & 1)) {
            cOmWeapon_setFall(self->weapon36D);
            self->weapon36D = 0;
        }
        func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
        if (self->hitFlash < 8.0f)
            self->hitFlash = 8.0f;
        self->timer = 0.0f;
        self->timerC = 0;
        self->step++;
        /* fall through */
    case 3:
        self->motionFlags |= 8;
        if (moveMotion(self) != 0)
            self->timerC = 1;
        if (self->seqFlags & 0x10)
            self->timerC = 1;
        if (self->timerC != 0 && (self->emFlags & 0x4000000))
            self->step = 4;
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->timer += self->speedRate;
        if (self->timer > 60.0f) {
            cEm00_setState(self, 2, 2, 1);
        }
        cEm00_armAttackGive(self, 4);
        break;
    case 4:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        if (self->stepArg == 0) {
            switch (self->emNo) {
            default:
                motA = EM_RES_REC(EM_RES(self), 0x584);
                motB = EM_RES_REC(EM_RES(self), 0x588);
                break;
            case 0x256: case 0x27E:
                if (self->hp <= 0) {
                    motA = EM_RES_REC(EM_RES(self), 0x584);
                    motB = EM_RES_REC(EM_RES(self), 0x588);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x2C28);
                    motB = EM_RES_REC(EM_RES(self), 0x2C2C);
                }
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x584);
                motB = EM_RES_REC(EM_RES(self), 0x588);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE7C);
                motB = EM_RES_REC(EM_RES(self), 0xE80);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278:
                motA = EM_RES_REC(EM_RES(self), 0xA38);
                motB = EM_RES_REC(EM_RES(self), 0xA3C);
                break;
            case 0x279:
                if (self->hp <= 0) {
                    motA = EM_RES_REC(EM_RES(self), 0x20BC);
                    motB = EM_RES_REC(EM_RES(self), 0x20C0);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x20B4);
                    motB = EM_RES_REC(EM_RES(self), 0x20B8);
                }
                break;
            case 0x260:
                if (self->hp <= 0) {
                    motA = EM_RES_REC(EM_RES(self), 0x317C);
                    motB = EM_RES_REC(EM_RES(self), 0x3180);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x3174);
                    motB = EM_RES_REC(EM_RES(self), 0x3178);
                }
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3348);
                motB = EM_RES_REC(EM_RES(self), 0x334C);
                if (self->subA != 0)
                    func_0027DB50((char *)self->subA, 2);    /* an int field; it takes char * */
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3860);
                motB = EM_RES_REC(EM_RES(self), 0x3864);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2C);
                KillEffect((int)self, 1, 2);    /* its definition takes an int */
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16E0);
                motB = EM_RES_REC(EM_RES(self), 0x16E4);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16E0);
                motB = EM_RES_REC(EM_RES(self), 0x16E4);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x584);
                motB = EM_RES_REC(EM_RES(self), 0x588);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E94);
                motB = EM_RES_REC(EM_RES(self), 0x2E98);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12A8);
                motB = EM_RES_REC(EM_RES(self), 0x12AC);
                break;
            }
        } else {
            switch (self->emNo) {
            default:
            case 0x27E:
                motA = EM_RES_REC(EM_RES(self), 0x5A8);
                motB = EM_RES_REC(EM_RES(self), 0x5AC);
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x5A8);
                motB = EM_RES_REC(EM_RES(self), 0x5AC);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE9C);
                motB = EM_RES_REC(EM_RES(self), 0xEA0);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA58);
                motB = EM_RES_REC(EM_RES(self), 0xA5C);
                break;
            case 0x260:
                if (self->hp <= 0) {
                    motA = EM_RES_REC(EM_RES(self), 0x317C);
                    motB = EM_RES_REC(EM_RES(self), 0x3180);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x3174);
                    motB = EM_RES_REC(EM_RES(self), 0x3178);
                }
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3360);
                motB = EM_RES_REC(EM_RES(self), 0x3364);
                if (self->subA != 0)
                    func_0027DB50((char *)self->subA, 5);    /* an int field; it takes char * */
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3878);
                motB = EM_RES_REC(EM_RES(self), 0x387C);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2F);
                KillEffect((int)self, 1, 2);    /* its definition takes an int */
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x1700);
                motB = EM_RES_REC(EM_RES(self), 0x1704);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x1700);
                motB = EM_RES_REC(EM_RES(self), 0x1704);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x5A8);
                motB = EM_RES_REC(EM_RES(self), 0x5AC);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E94);
                motB = EM_RES_REC(EM_RES(self), 0x2E98);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12C8);
                motB = EM_RES_REC(EM_RES(self), 0x12CC);
                break;
            }
        }
        func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
        self->unk56E = 1;
        self->step++;
        /* fall through */
    case 5:
        if (moveMotion(self) != 0) {
            switch (self->emNo) {
            case 0x264: case 0x265:
                if (self->hp <= 0) {
                    cEm00_setState(self, 2, 0, 0);
                } else {
                    func_002705D8(self);
                }
                break;
            default:
                if (self->hp <= 0) {
                    Em_endFlinchDown(self);
                    break;
                }
                switch (self->emNo) {
                default:
                    if (cEm00_startHitUnitAim(self) == 0)
                        func_00274FE8(self);
                    break;
                case 0x260:
                    func_002705D8(self);
                    break;
                case 0x256: case 0x279: case 0x27E:
                    if (self->stepArg == 0)
                        func_002705D8(self);
                    else
                        func_00274FE8(self);
                    break;
                }
                break;
            }
            break;
        }
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (!(self->seqFlags & CEM00_SEQ_FALL_FRAME))
            break;
        if (self->hp <= 0) {
            Em_endFlinchDown(self);
            break;
        }
        switch (self->emNo) {
        default:
            if (self->slowFlinch != 0 && self->unk56E != 0 && func_0026F1D8(self) == 0) {
                self->unk56E = 0;
                if (self->playerDist < 4.0f
                    && ((irand() & 3) || cCoreSave_getGameLevel(&D_00569B70) >= 3)) {
                    self->mode = 1;
                    self->hitFlash = 5.0f;
                    self->phase = CEM00_PHASE_COUNTER;
                    /* stepArg before step, though retail stores step first
                     * (0x251C80, 0x251C88): written that way, cc1 cross-jumps
                     * the stores into the end tail (1507 for 1510). */
                    self->stepArg = 0;
                    self->step = 0;
                }
            }
            break;
        case 0x220: case 0x221: case 0x222: case 0x223: case 0x256: case 0x260:
        case 0x264: case 0x265: case 0x26A: case 0x279: case 0x27E:
            break;
        }
        break;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        if (self->stepArg == 0) {
            switch (self->emNo) {
            default:
                motA = EM_RES_REC(EM_RES(self), 0x58C);
                motB = EM_RES_REC(EM_RES(self), 0x590);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA40);
                motB = EM_RES_REC(EM_RES(self), 0xA44);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0xA40);
                motB = EM_RES_REC(EM_RES(self), 0xA44);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3348);
                motB = EM_RES_REC(EM_RES(self), 0x334C);
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3860);
                motB = EM_RES_REC(EM_RES(self), 0x3864);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE84);
                motB = EM_RES_REC(EM_RES(self), 0xE88);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16E8);
                motB = EM_RES_REC(EM_RES(self), 0x16EC);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16E8);
                motB = EM_RES_REC(EM_RES(self), 0x16EC);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x58C);
                motB = EM_RES_REC(EM_RES(self), 0x590);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E9C);
                motB = EM_RES_REC(EM_RES(self), 0x2EA0);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12B0);
                motB = EM_RES_REC(EM_RES(self), 0x12B4);
                break;
            }
        } else {
            switch (self->emNo) {
            default:
                motA = EM_RES_REC(EM_RES(self), 0x5B0);
                motB = EM_RES_REC(EM_RES(self), 0x5B4);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA60);
                motB = EM_RES_REC(EM_RES(self), 0xA64);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0xA40);
                motB = EM_RES_REC(EM_RES(self), 0xA44);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3360);
                motB = EM_RES_REC(EM_RES(self), 0x3364);
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3878);
                motB = EM_RES_REC(EM_RES(self), 0x387C);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xEA4);
                motB = EM_RES_REC(EM_RES(self), 0xEA8);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x1708);
                motB = EM_RES_REC(EM_RES(self), 0x170C);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x1708);
                motB = EM_RES_REC(EM_RES(self), 0x170C);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x5B0);
                motB = EM_RES_REC(EM_RES(self), 0x5B4);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E9C);
                motB = EM_RES_REC(EM_RES(self), 0x2EA0);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12D0);
                motB = EM_RES_REC(EM_RES(self), 0x12D4);
                break;
            }
        }
        func_002A8578(self, motA, motB, 5, 0.0f, sel, 0);
        self->step++;
        /* fall through */
    case 7:
        if (moveMotion(self) != 0) {
            if (self->hp <= 0)
                Em_endFlinchDown(self);
            else if (cEm00_startHitUnitAim(self) == 0)
                func_00274FE8(self);
            break;
        }
        self->home.z *= 0.95f;
        {
            StepFrame f;
            float s = self->speedRate;  /* into the macro directly: 12 words */
            cVec *t = &f.tmp;   /* through t, as 0025d0b8.c; at both sites, 23 words else */

            VU0_LQC2(4, &self->home, 0);
            VU0_SQC2_MEM(4, &f.tmp, 0);
            VU0_VSCALE_XYZ_MEM(&f.tmp, 0, s);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &f.ret, 0);
            cVec_copy3(&self->nullSpeed, &f.ret);
        }
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if ((self->seqFlags & CEM00_SEQ_FALL_FRAME) && self->hp <= 0)
            Em_endFlinchDown(self);
        break;
    }
}

}
