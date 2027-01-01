/* sn-2.95.3-136 matched TU. */
/* C++: as plain C, 871 instructions for 872. */
extern "C" {

#include "godhand/ColiseumBattle.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/cGameObj.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* How far in front of the player the enemy is held, by enemy number. The helper is our guess; with
 * the switch storing v.z in each arm, 2 words differ (of 872). */
static __inline__ float frontDist(int emNo)
{
    switch (emNo) {
    default:
        return 1.0f;
    case 0x260:
        return 1.5f;
    case 0x264:
        return 4.0f;
    case 0x265:
        return 3.0f;
    }
}

/* Phase 6 of the enemy phase table D_003BF738. Step 0 faces the enemy to its attacker, or away
 * from it when the attacker was behind it, starts a motion picked at random for the enemy number,
 * plays its sounds, and starts the death when no hit points are left. Step 1 turns it toward the
 * player and moves it a fifth of the way to a point in front of the player each frame, keeps it
 * above the floor, and ends the phase when the timer runs out. */
__attribute__((section(".text.func_00253048")))
void func_00253048(cEm00 *self)
{
    cGameObj *player = Getplayer();
    cVec v;
    int recA, recB;
    int nb;

    CVEC_ZERO(v);
    self->emFlags |= EMFLAG_ARMOR | 0x20;
    switch (self->step) {
    case 0:
        ReleaseField6ECByTag564_26B1E8(self);
        self->splashed = 0;
        self->unk1710 = 0;
        if (self->take != 0) {
            cGameObj *tgt = self->take->attacker;

            self->stepArg = 0;
            if (tgt != 0) {
                float d = Turn_dest(&self->pos->x, self->rot.y, &tgt->pos->x, 3.14159274f);

                if (d < 0.0f) {
                    d = -d;
                }
                if (tgt == Getplayer()) {
                    self->rot.y = Adjust_theta(Getplayer()->rot.y + 3.14159274f);
                } else {
                    /* (cGameObj *): the enemy starts with cGameObj's fields. */
                    cGameObj_SetTgtTurn((cGameObj *)self, tgt->pos, 3.14159274f);
                }
                if (d > 1.57079637f) {
                    self->stepArg = 1;
                    self->rot.y = Adjust_theta(self->rot.y + 3.14159274f);
                }
            }
        }
        /* Retail keeps the low half (0x253180). */
        nb = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        switch (self->emNo) {
        /* Named as well: it sets the jump table's size (0x25318C). */
        case 0x27E:
        default:
            switch (irand() % 5) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x310, 0x314);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x318, 0x31C);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0x320, 0x324);
                break;
            case 3:
                EM_MOTION_PAIR(self, recA, recB, 0x328, 0x32C);
                break;
            case 4:
                EM_MOTION_PAIR(self, recA, recB, 0x330, 0x334);
                break;
            }
            break;
        case 0x214:
        case 0x215:
            switch (irand() % 3) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x1B68, 0x1B6C);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x1B70, 0x1B74);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0x1B78, 0x1B7C);
                break;
            }
            break;
        case 0x256:
            switch (irand() % 3) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x2C04, 0x2C08);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x2C0C, 0x2C10);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0x2C14, 0x2C18);
                break;
            }
            break;
        case 0x20F:
        case 0x210:
        case 0x211:
        case 0x226:
        case 0x270:
        case 0x271:
        case 0x272:
        case 0x273:
        case 0x274:
            switch (irand() % 5) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0xED4, 0xED8);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0xEDC, 0xEE0);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0xEE4, 0xEE8);
                break;
            case 3:
                EM_MOTION_PAIR(self, recA, recB, 0xEEC, 0xEF0);
                break;
            case 4:
                EM_MOTION_PAIR(self, recA, recB, 0xEF4, 0xEF8);
                break;
            }
            break;
        case 0x20A:
        case 0x20B:
        case 0x20C:
        case 0x20D:
        case 0x20E:
        case 0x218:
        case 0x245:
        case 0x246:
        case 0x247:
        case 0x24F:
        case 0x250:
        case 0x251:
        case 0x278:
        case 0x279:
            switch (irand() % 5) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0xA94, 0xA98);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0xA9C, 0xAA0);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0xAA4, 0xAA8);
                break;
            case 3:
                EM_MOTION_PAIR(self, recA, recB, 0xAAC, 0xAB0);
                break;
            case 4:
                EM_MOTION_PAIR(self, recA, recB, 0xAB4, 0xAB8);
                break;
            }
            break;
        case 0x260:
            switch (irand() % 3) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x318C, 0x3190);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x3194, 0x3198);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0x3194, 0x31A0);
                break;
            }
            break;
        case 0x264:
            switch (irand() & 1) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x3368, 0x336C);
                if (self->subA != 0) {
                    /* (void *): subA holds the child object's address as an int. */
                    Obj0000_Set_Bytes_2F4_2F7_2F5_2F6_27DCB8((void *)self->subA, 0);
                }
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x3378, 0x337C);
                if (self->subA != 0) {
                    /* (void *): subA holds the child object's address as an int. */
                    Obj0000_Set_Bytes_2F4_2F7_2F5_2F6_27DCB8((void *)self->subA, 2);
                }
                break;
            }
            break;
        case 0x265:
            if (self->emFlags2 & 0x20000000) {
                switch (irand() & 1) {
                case 0:
                default:
                    EM_MOTION_PAIR(self, recA, recB, 0x3790, 0x3794);
                    break;
                case 1:
                    EM_MOTION_PAIR(self, recA, recB, 0x3798, 0x379C);
                    break;
                }
            } else if (irand() & 1) {
                EM_MOTION_PAIR(self, recA, recB, 0x3780, 0x3784);
                if (self->unk744 != 0) {
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x30);
                }
            } else {
                EM_MOTION_PAIR(self, recA, recB, 0x3788, 0x378C);
                if (self->unk744 != 0) {
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x31);
                }
            }
            break;
        case 0x205:
        case 0x206:
        case 0x207:
        case 0x208:
        case 0x224:
        case 0x241:
            switch (irand() % 3) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x1738, 0x173C);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x1740, 0x1744);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0x1748, 0x174C);
                break;
            }
            break;
        /* The same records as 0x205, in code of their own (0x25364C). */
        case 0x209:
        case 0x21F:
            switch (irand() % 3) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x1738, 0x173C);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x1740, 0x1744);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0x1748, 0x174C);
                break;
            }
            break;
        case 0x220:
        case 0x221:
        case 0x222:
            switch (irand() % 5) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x1D18, 0x1D1C);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x1D20, 0x1D24);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0x1D28, 0x1D2C);
                break;
            case 3:
                EM_MOTION_PAIR(self, recA, recB, 0x1D30, 0x1D34);
                break;
            case 4:
                EM_MOTION_PAIR(self, recA, recB, 0x1D38, 0x1D3C);
                break;
            }
            break;
        /* Five arms with the same records in retail (0x253744 to 0x253784). */
        case 0x223:
            switch (irand() % 5) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x2EBC, 0x2EC0);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x2EBC, 0x2EC0);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0x2EBC, 0x2EC0);
                break;
            case 3:
                EM_MOTION_PAIR(self, recA, recB, 0x2EBC, 0x2EC0);
                break;
            case 4:
                EM_MOTION_PAIR(self, recA, recB, 0x2EBC, 0x2EC0);
                break;
            }
            break;
        case 0x21A:
        case 0x21B:
        case 0x21C:
        case 0x21D:
        case 0x21E:
        case 0x225:
        case 0x22C:
        case 0x22D:
        case 0x22E:
        case 0x22F:
        case 0x248:
        case 0x249:
        case 0x24C:
        case 0x24D:
        case 0x24E:
        case 0x252:
        case 0x25A:
            switch (irand() % 5) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x1300, 0x1304);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x1308, 0x130C);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0x1310, 0x1314);
                break;
            case 3:
                EM_MOTION_PAIR(self, recA, recB, 0x1318, 0x131C);
                break;
            case 4:
                EM_MOTION_PAIR(self, recA, recB, 0x1320, 0x1324);
                break;
            }
            break;
        case 0x275:
        case 0x276:
            switch (irand() % 3) {
            case 0:
            default:
                EM_MOTION_PAIR(self, recA, recB, 0x23C0, 0x23C4);
                break;
            case 1:
                EM_MOTION_PAIR(self, recA, recB, 0x23C8, 0x23CC);
                break;
            case 2:
                EM_MOTION_PAIR(self, recA, recB, 0x23D0, 0x23D4);
                break;
            }
            break;
        }
        func_002A8578(self, recA, recB, 0, 0.0f, nb, 0);
        if (self->stepArg == 0) {
            self->home.x = 0.0f;
            self->home.y = 0.0f;
            self->home.z = -1.5f;
            self->home.w = 1.0f;
        } else {
            self->home.x = 0.0f;
            self->home.y = 0.0f;
            self->home.z = 1.5f;
            self->home.w = 1.0f;
        }
        self->timerB = 0;
        self->home.y = 0.75f;
        self->timerA = 0x28;
        /* (cObj *): the enemy is the sound's object; it starts with cObj. */
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xC, (cObj *)self, 0, 0, 0, 0);
        switch (self->emNo) {
        default:
            /* (cObj *): the enemy is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x2B, (cObj *)self, 0, 0, 0, 0);
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x2E, (cObj *)self, 0, 0, 0, 0);
            break;
        case 0x20F:
        case 0x210:
        case 0x211:
        case 0x226:
        case 0x270:
        case 0x271:
        case 0x272:
        case 0x273:
        case 0x274:
            /* (cObj *): the enemy is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x1E, (cObj *)self, 0, 0, 0, 0);
            break;
        }
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        InitRenderStruct_2A8608((cGameObj *)self, 0x58, 8, 0, 2, 0);
        cVec_copy3(&self->posB, self->pos);
        if (self->hp <= 0) {
            func_00273D30(self);
            if (self->emNo != 0x21F || !(self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT)) {
                func_00273630(self);
                if (cEmBase_checkDeadFlag(self) == 0 && self->entryNo != 0xFF) {
                    cCoreSave_addKillEmNum(&D_00569B70);
                    func_0028FB08(self);
                }
            }
        }
        self->hitFlash = 0;
        self->timer = 30.0f;
        self->step++;
        /* fall through */
    case 1:
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, 0.19634955f);
        self->emFlags |= EMFLAG_NO_SOLID;
        /* z first: retail stores it ahead of x (0x253B58, 0x253B60). */
        v.z = frontDist(self->emNo);
        v.x = 0.0f;
        v.y = 0.0f;
        cVec_applyMatrix(&v, player->mtx);
        {
            CVEC_TEMPS;
            float sq;
            float len;

            CVEC_SET_SUB_SPLIT_B(v, &v, self->pos);
            sq = v.x * v.x + v.y * v.y + v.z * v.z;
            FPU_SQRT_S(len, sq);
            if (len > 0.0f) {
                CVEC_SET_UNIT(v, &v);
                CVEC_MUL_SCALAR(v, len * 0.2f);
                CVEC_ADD_TO(*self->pos, &v);
            }
        }
        {
            cVec hit;
            struct AK_HIT_INFO *info;
            float y;

            CVEC_ZERO(hit);
            self->groundKind = 0;
            self->unk480.x = 0.0f;
            self->unk480.y = 1.0f;
            self->unk480.z = 0.0f;
            /* (cGameObj *): the enemy starts with cGameObj's fields. */
            if (func_001329C0((cGameObj *)self, 10.0f, &hit, &self->unk480, &info) != 0) {
                y = hit.y;
                self->groundKind = info->kind;
            } else {
                y = self->pos->y - 10.0f;
                self->unk480.x = 0.0f;
                self->unk480.y = 1.0f;
                self->unk480.z = 0.0f;
            }
            if (self->pos->y < y) {
                self->pos->y = y;
                self->unk1710 = 0;
                self->emFlags |= 0x4000000;
            }
        }
        moveMotion(self);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            self->unk5B4 = 99999;
            func_0026F120(self);
            if (func_0026F1D8(self) != 0) {
                func_00270C78(self);
            } else {
                func_002705D8(self);
            }
        }
        break;
    }
    self->seqFlags |= 4;
}

}
