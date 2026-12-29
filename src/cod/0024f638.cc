/* sn-2.95.3-136 matched TU. */
/* SN C++: as plain C (z declared with the other locals), 1193 for 1192 instructions. */
/* 0x0024F638, 4768 bytes, enemy (cEm00): a hit reaction, phase 3 of D_003BF738 (0x3BF754). Step 0
 * sets the push in home and, with a take and stepArg 0 or 2, turns to the attacker if there is
 * one, starts the big-hit effect (cEmManage_setBigHitEff, func_002717D0) and plays the hit
 * sounds; then it starts a motion picked by enemy number (often at random).
 * Step 1 runs it: except on enemies 0x264 and 0x265 it eases home into nullSpeed, and those two
 * leave early unless CEM00_SEQ_FALL_FRAME is set. When the motion ends, 0x260, 0x264 and 0x265
 * test hp (none left: mode 2; otherwise func_002705D8), and the others go to step 2, or to mode 1,
 * phase 4, step 4 if cEm00_startHitUnitAim succeeds. Step 2 starts a second motion; step 3 damps
 * the push while it runs, and when it ends picks the next state. Steps 4-5 start no motion: they
 * keep it running with the push; with stepArg 0 they call cEm00_armAttackGive, and they always
 * call func_00271EB0. Once the timer passes 60 (it stands still while that returns 1 or 2), they
 * go to mode 2, phase 2.
 * Except on enemy 0x223, emFlags bit 0x4000000 first moves the enemy between steps 2 and 4+.
 * As retail: several of the random picks have identical arms (0x223, 0x264, 0x265), some enemy
 * groups repeat another group's table offsets. Of step 3's two death chains, the motion-end one
 * has no DEATH_EFFECT test and sends 0x220..0x223 to phase 2; the FALL_FRAME one differs from
 * Em_endFlinchDown in its order alone. */
extern "C" {

#include "godhand/angle.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/cEmManage.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/motion.h"
#include "godhand/rand.h"
#include "godhand/vu0.h"

/* The motion pair at table offsets a and b of the resource blob. */
#define EM_PAIR(a, b)                          \
    {                                          \
        motA = EM_RES_REC(EM_RES(self), a);    \
        motB = EM_RES_REC(EM_RES(self), b);    \
    }

/* One of two or three pairs at random. EM_PICK2 as an if/else is 1177 for 1192 instructions. */
#define EM_PICK2(a0, b0, a1, b1)               \
    switch (irand() & 1) {                     \
    default:                                   \
    case 0:                                    \
        EM_PAIR(a0, b0)                        \
        break;                                 \
    case 1:                                    \
        EM_PAIR(a1, b1)                        \
        break;                                 \
    }

#define EM_PICK3(a0, b0, a1, b1, a2, b2)       \
    switch (irand() % 3) {                     \
    default:                                   \
    case 0:                                    \
        EM_PAIR(a0, b0)                        \
        break;                                 \
    case 1:                                    \
        EM_PAIR(a1, b1)                        \
        break;                                 \
    case 2:                                    \
        EM_PAIR(a2, b2)                        \
        break;                                 \
    }

/* home * speedRate into nullSpeed, as cEm00_stepKnockBack eases. ret and tmp are two cVecs, so
 * they reuse the hit vector's slot; one struct of both is 1193 for 1192 instructions. Without t,
 * 20 words of 1192 differ; without s, 11; with CVEC_INIT_MUL_S into ret, 20. */
#define EM_EASE_HOME(self)                                  \
    {                                                       \
        cVec ret;                                           \
        cVec tmp;                                           \
        float s = (self)->speedRate;                        \
        cVec *t = &tmp;                                     \
                                                            \
        VU0_LQC2(4, &(self)->home, 0);                      \
        VU0_SQC2_MEM(4, &tmp, 0);                           \
        VU0_VSCALE_XYZ_MEM(&tmp, 0, s);                     \
        VU0_LQC2(4, t, 0);                                  \
        VU0_SQC2_MEM(4, &ret, 0);                           \
        cVec_copy3(&(self)->nullSpeed, &ret);               \
    }

/* Retail builds the flag (xori, then branch), as an inline test does: written as
 * self->emNo != 0x223 at the one use, 18 words of 1192 differ. */
static __inline__ int Em_isNo(cEm00 *self, int no)
{
    return self->emNo == no;
}

__attribute__((section(".text.func_0024F638")))
void func_0024F638(cEm00 *self)
{
    unsigned short sel;
    unsigned int hit;
    int motA, motB;
    float rotY;

    self->emFlags |= EMFLAG_ARMOR;
    rotY = self->rot.y;
    if (!Em_isNo(self, 0x223)) {
        if (self->step == 2 && !(self->emFlags & 0x4000000))
            self->step = 4;
        if (self->step >= 4 && (self->emFlags & 0x4000000))
            self->step = 2;
    }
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
        self->unk1710 = 0.0f;
        /* x, y and w stored in both arms: set once after the switch, 1193 for 1192 instructions;
         * cVec_set4 in both arms, 6 words of 1192 differ. */
        switch (self->stepArg) {
        default:
            self->home.x = 0.0f;
            self->home.y = 0.0f;
            self->home.z = -0.5f;
            self->home.w = 1.0f;
            break;
        case 1:
        case 2:
            self->home.x = 0.0f;
            self->home.y = 0.0f;
            self->home.z = -0.15f;
            self->home.w = 1.0f;
            break;
        }
        if (self->take != 0) {
            if (self->stepArg == 0 || self->stepArg == 2) {
                if (self->take->attacker != 0) {
                    cVec v;
                    float ang;

                    VU0_LQC2_SQC2_MEM(4, &v, &self->take->hitVec);
                    ang = capVu0Atan2(v.x, v.z);
                    self->rot.y = ang + 3.14159274f;
                    self->rot.y = Adjust_theta(self->rot.y);
                }
                cEmManage_setBigHitEff(&D_005864F0);
                func_002717D0(self);
                switch (self->emNo) {
                default:
                    /* (cObj *), here and below: the sound takes a cObj, whose fields cEm00 starts
                     * with. */
                    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x2B, (cObj *)self, 0, 0, 0, 0);
                    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x2E, (cObj *)self, 0, 0, 0, 0);
                    break;
                case 0x20F: case 0x210: case 0x211: case 0x226:
                case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                    self->unk1710 = self->unk170C * 10.0f;
                    cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x1E, (cObj *)self, 0, 0, 0, 0);
                    break;
                }
            }
        }
        if (func_002740D8((char *)self) != 0) { /* (char *): its definition takes a byte pointer */
            /* as unk17C3 = irand() & 1: 1188 for 1192 instructions */
            if (irand() & 1)
                self->unk17C3 = 1;
            else
                self->unk17C3 = 0;
        }
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            EM_PICK3(0x548, 0x54C, 0x550, 0x554, 0x558, 0x55C)
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            EM_PICK3(0xE3C, 0xE40, 0xE44, 0xE48, 0xE4C, 0xE50)
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
        case 0x245: case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            EM_PICK3(0x9F8, 0x9FC, 0xA00, 0xA04, 0xA08, 0xA0C)
            break;
        case 0x250: case 0x251:
            EM_PICK3(0x9F8, 0x9FC, 0xA00, 0xA04, 0xA08, 0xA0C)
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0x23, (cObj *)self,
                               0, 0, 0, 0);
            break;
        case 0x260:
            if (self->hp <= 0) {
                EM_PAIR(0x315C, 0x3160)
            } else {
                EM_PAIR(0x3154, 0x3158)
            }
            break;
        case 0x264:
            EM_PAIR(0x3328, 0x332C)
            if (self->subA != 0)
                func_0027DB20((cGameObj *)self->subA, 0);   /* an int field; it takes cGameObj * */
            if (self->take != 0 && self->stepArg == 0) {
                cVec v;
                float ang;
                float turn;

                VU0_LQC2_SQC2_MEM(4, &v, &self->take->hitVec);
                /* z through a local, as in cEm00_stepKnockBack: retail loads z before x.
                 * Passing v.z at the three sites, 6 words of 1192 differ. */
                float z = v.z;
                ang = capVu0Atan2(v.x, z);
                turn = Turn_dest_dir(rotY, ang, 3.14159274f);
                /* absf on its own line at the three sites: in the call, 1189 for 1192 */
                turn = absf(turn);
                if (turn < 1.57079637f) {
                    self->rot.y = self->rot.y + 3.14159274f;
                    self->rot.y = Adjust_theta(self->rot.y);
                    EM_PAIR(0x3330, 0x3334)
                    if (self->subA != 0)
                        func_0027DB20((cGameObj *)self->subA, 1);   /* an int field */
                }
            }
            break;
        case 0x265:
            if (self->emFlags2 & 0x20000000) {
                EM_PAIR(0x3968, 0x396C)
                if (self->take != 0 && self->stepArg == 0) {
                    cVec v;
                    float ang;
                    float turn;

                    VU0_LQC2_SQC2_MEM(4, &v, &self->take->hitVec);
                    float z = v.z;
                    ang = capVu0Atan2(v.x, z);
                    turn = Turn_dest_dir(rotY, ang, 3.14159274f);
                    turn = absf(turn);
                    if (turn < 1.57079637f) {
                        self->rot.y = self->rot.y + 3.14159274f;
                        self->rot.y = Adjust_theta(self->rot.y);
                        EM_PAIR(0x3970, 0x3974)
                    }
                }
            } else {
                EM_PAIR(0x3840, 0x3844)
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x28);
                if (self->take != 0 && self->stepArg == 0) {
                    cVec v;
                    float ang;
                    float turn;

                    VU0_LQC2_SQC2_MEM(4, &v, &self->take->hitVec);
                    float z = v.z;
                    ang = capVu0Atan2(v.x, z);
                    turn = Turn_dest_dir(rotY, ang, 3.14159274f);
                    turn = absf(turn);
                    if (turn < 1.57079637f) {
                        self->rot.y = self->rot.y + 3.14159274f;
                        self->rot.y = Adjust_theta(self->rot.y);
                        EM_PAIR(0x3848, 0x384C)
                        if (self->unk744 != 0)
                            ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x29);
                    }
                }
            }
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
            EM_PICK2(0x16B0, 0x16B4, 0x16B8, 0x16BC)
            break;
        /* a second copy of the arm above, here and in step 2: shared label lists are
         * 1164 for 1192 instructions */
        case 0x209: case 0x21F:
            EM_PICK2(0x16B0, 0x16B4, 0x16B8, 0x16BC)
            break;
        /* the default arm again, here and in step 2: without both copies, 1144 for 1192 */
        case 0x220: case 0x221: case 0x222:
            EM_PICK3(0x548, 0x54C, 0x550, 0x554, 0x558, 0x55C)
            break;
        case 0x223:
            EM_PICK3(0x2E84, 0x2E88, 0x2E84, 0x2E88, 0x2E84, 0x2E88)
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
        case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
        case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
            EM_PICK3(0x1270, 0x1274, 0x1278, 0x127C, 0x1280, 0x1284)
            break;
        }
        func_002A8578(self, motA, motB, 2, 0.0f, sel, 0);
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xC, (cObj *)self, 0, 0, 0, 0);
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        InitRenderStruct_2A8608((cGameObj *)self, 0x58, 4, 0, 2, 0);
        InitRenderStruct_2A8608((cGameObj *)self, 0x58, 8, 0, 2, 0);
        self->step++;
        /* fall through */
    case 1:
        self->motionFlags |= 8;
        if (moveMotion(self) != 0) {
            switch (self->emNo) {
            default:
                self->step = 2;
                if (cEm00_startHitUnitAim(self) != 0) {
                    /* with cEm00_setState and step = 4: 1193 for 1192 instructions */
                    self->mode = 1;
                    self->phase = 4;
                    self->step = 4;
                    self->stepArg = 1;
                    return;
                }
                break;
            case 0x260:
                if (self->hp <= 0) {
                    cEm00_setState(self, 2, 2, 0);
                    return;
                }
                func_002705D8(self);
                break;
            case 0x264: case 0x265:
                if (self->hp <= 0) {
                    cEm00_setState(self, 2, 0, 0);
                    return;
                }
                func_002705D8(self);
                break;
            }
        }
        switch (self->emNo) {
        default:
            EM_EASE_HOME(self)
            /* (cObjBase *): the enemy starts with cObjBase's fields. */
            cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
            cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
            break;
        case 0x264: case 0x265:
            /* (cObjBase *): the enemy starts with cObjBase's fields. */
            cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
            cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
            if (!(self->seqFlags & CEM00_SEQ_FALL_FRAME))
                return;
            break;
        }
        if (self->stepArg == 0) {
            self->hitFlash = 3.0f;
            cEm00_armAttackGive(self, 0);
        }
        func_00271EB0(self);
        break;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            EM_PICK3(0x560, 0x564, 0x560, 0x564, 0x568, 0x56C)
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            EM_PICK2(0xE54, 0xE58, 0xE5C, 0xE60)
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
        case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
        case 0x278: case 0x279:
            EM_PICK3(0xA10, 0xA14, 0xA18, 0xA1C, 0xA20, 0xA24)
            break;
        case 0x260:
            EM_PICK3(0xA10, 0xA14, 0xA18, 0xA1C, 0xA20, 0xA24)
            break;
        case 0x264:
            EM_PICK3(0x326C, 0x3270, 0x326C, 0x3270, 0x326C, 0x3270)
            break;
        case 0x265:
            EM_PICK3(0x3818, 0x381C, 0x3818, 0x381C, 0x3818, 0x381C)
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
            EM_PICK2(0x16C0, 0x16C4, 0x16C8, 0x16CC)
            break;
        case 0x209: case 0x21F:
            EM_PICK2(0x16C0, 0x16C4, 0x16C8, 0x16CC)
            break;
        case 0x220: case 0x221: case 0x222:
            EM_PICK3(0x560, 0x564, 0x560, 0x564, 0x568, 0x56C)
            break;
        case 0x223:
            EM_PICK3(0x2E9C, 0x2EA0, 0x2E9C, 0x2EA0, 0x2E9C, 0x2EA0)
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
        case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
        case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
            EM_PICK3(0x1288, 0x128C, 0x1290, 0x1294, 0x1288, 0x128C)
            break;
        }
        func_002A8578(self, motA, motB, 5, 0.0f, sel, 0);
        self->step++;
        /* fall through */
    case 3:
        if (moveMotion(self) != 0) {
            if (self->hp <= 0) {
                switch (self->emNo) {
                case 0x220: case 0x221: case 0x222: case 0x223:
                    cEm00_setState(self, 2, 2, 0);
                    break;
                default:
                    if (self->flags1644 & CEM00_FLAG1644_STAY_DOWN) {
                        cEm00_setState(self, 2, 3, 0);
                    } else if (func_0025FE30(self, 0x1000000, 0) != 0) {
                        cEm00_setState(self, 2, 2, 0);
                    } else {
                        cEm00_setState(self, 2, 1, 0);
                    }
                    break;
                }
            } else {
                if (cEm00_startHitUnitAim(self) == 0)
                    func_00274FE8(self);
            }
        } else {
            self->home.z *= 0.92f;
            cVec_copy3(&self->nullSpeed, &self->home);
            /* (cObjBase *): the enemy starts with cObjBase's fields. */
            cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
            cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
            if ((self->seqFlags & CEM00_SEQ_FALL_FRAME) && self->hp <= 0) {
                if (self->flags1644 & CEM00_FLAG1644_STAY_DOWN) {
                    cEm00_setState(self, 2, 3, 0);
                } else if (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) {
                    cEm00_setState(self, 2, 2, 0);
                } else if (func_0025FE30(self, 0x1000000, 0) != 0) {
                    cEm00_setState(self, 2, 2, 0);
                } else {
                    cEm00_setState(self, 2, 1, 0);
                }
            }
        }
        break;
    case 4:
        self->timer = 0.0f;
        self->step++;
        /* fall through */
    case 5:
        self->motionFlags |= 8;
        moveMotion(self);
        EM_EASE_HOME(self)
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->stepArg == 0) {
            self->hitFlash = 3.0f;
            cEm00_armAttackGive(self, 0);
        }
        hit = func_00271EB0(self);
        /* Nested, as in cEm00_stepKnockBack: as one condition, 3 words of 1192 differ. */
        if (hit != 0) {
            if (hit < 3)
                break;
        }
        self->timer += self->speedRate;
        if (self->timer > 60.0f) {
            cEm00_setState(self, 2, 2, 1);
        }
        break;
    }
}
}
