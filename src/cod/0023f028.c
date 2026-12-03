/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cGameObj.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"
#include "godhand/motion.h"

extern int cEmManage_ckEmNear(cEmManage *self, cVec *pos, cEmActor *skip, float radius);
extern int cEmManage_ckEnemyActiveNear(cEmManage *self, cVec *pos, float radius);
extern void cEmManage_damageEma2Near(cEmManage *self, cVec *pos);
extern struct cEma2 *cEmManage_findEma2Near(cEmManage *self, cVec *pos, float radius);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern void func_002A74E0(void *a0, void *a1, int a2);
extern unsigned char func_002A7CA0(cGameObj *self, cVec *out);
extern int irand(void);

/* Ends the guard: half the time phase 0x6B, else func_002705D8 picks the next action. */
static inline void Em_leaveGuard(cEm00 *self)
{
    if (irand() & 1) {
        cEm00_setState(self, 0, 0x6B, 0);
    } else {
        func_002705D8(self);
    }
}

/* The guard. Step 0 starts the raise motion; the listed enemies take another
 * motion pair and set unk568, which sends a dropped guard to step 2. Step 1:
 * when the raise motion ends with no cEma2 within 4, the enemy goes to phase 3
 * and the function returns. While stepArg is 0 the
 * guard drops when, on the enemy's frame of 8, the player is closer than 8
 * (playerDist under 64) and unk510 is under 8 (on that frame with playerDist
 * under 64 it also clears CEM00_FLAG2_STORED_WAIT, turns toward the player with
 * func_002A74E0 and sets the bit again when func_002A7CA0 returns nonzero); when the player is closer than 3
 * (playerDist under 9); or, on that frame, when an active enemy is within 4 or
 * another enemy within 3. It also drops while the enemy slides (slideTime above
 * 0) or unk16EC is positive. A dropped guard goes to step 2 (the lowering
 * motion) for enemies with unk568, and otherwise ends: phase 0x6B half the time
 * or func_002705D8's next action (the slide and unk16EC drops always take
 * func_002705D8). Step 3 waits for the lowering motion, then takes
 * func_002705D8's action when unk16EC is positive or half the time, else phase
 * 0x6B. On the first frame of each run of seqFlags bit 1 it damages the cEma2
 * standing close. */
__attribute__((section(".text.func_0023F028")))
void func_0023F028(cEm00 *self)
{
    int motA;
    int motB;
    unsigned short sel;
    float start;

    D_005864F0.unk540 = 0xA;
    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        switch (self->emNo) {
        default:
            motA = EM_RES_REC(EM_RES(self), 0x41C);
            motB = EM_RES_REC(EM_RES(self), 0x420);
            self->unk568 = 0;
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
            motA = EM_RES_REC(EM_RES(self), 0x1428);
            motB = EM_RES_REC(EM_RES(self), 0x142C);
            self->unk568 = 1;
            break;
        }
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        /* unsigned: retail divides with divu */
        switch ((unsigned int)self->unk17D0 % 3) {
        case 0:
        default: /* unreachable; without it 15 words off */
            start = 0.0f;
            break;
        case 1:
            start = 20.0f;
            break;
        case 2:
            start = 60.0f;
            break;
        }
        if (self->unk568 != 0) {
            start = 0.0f;
        }
        func_002A8578(self, motA, motB, 0xA, start, sel, 0);
        self->timerA = 1;
        /* emFlags 0x8000: func_0023AAD0 and three other states set it, and this state clears it here and
         * where the guard drops; its readers (func_00208BE0 at 0x209A60, func_0020F3C0 at 0x20F550) don't
         * show what it means, so it stays a number */
        self->emFlags &= ~0x8000;
        self->step++;
        /* fallthrough */
    case 1:
        if (moveMotion(self) != 0) {
            self->timerA = 1;
            if (cEmManage_findEma2Near(&D_005864F0, self->pos, 4.0f) == 0) {
                cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
                cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
                cEm00_setState(self, 0, 3, 0);
                return;
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->stepArg == 0) {
            if (self->playerDist < 64.0f && (D_007474A0.frame & 7) == (self->unk17D0 & 7)) {
                self->emFlags2 &= ~CEM00_FLAG2_STORED_WAIT;
                func_002A74E0(self, Getplayer()->pos, 1);
                if (func_002A7CA0((cGameObj *)self, &self->unk16A0) != 0) {
                    self->emFlags2 |= CEM00_FLAG2_STORED_WAIT;
                }
                if (self->unk510 < 8.0f) {
                    self->emFlags &= ~0x8000;
                    Em_leaveGuard(self);
                    break;
                }
            }
            if (self->playerDist < 9.0f) {
                self->emFlags &= ~0x8000;
                if (self->unk568 != 0) {
                    self->step = 2;
                } else {
                    Em_leaveGuard(self);
                    break;
                }
            }
            if ((D_007474A0.frame & 7) == (self->unk17D0 & 7)) {
                if (cEmManage_ckEnemyActiveNear(&D_005864F0, self->pos, 4.0f) != 0) {
                    self->emFlags &= ~0x8000;
                    if (self->unk568 != 0) {
                        self->step = 2;
                    } else {
                        Em_leaveGuard(self);
                        break;
                    }
                }
                if (cEmManage_ckEmNear(&D_005864F0, self->pos, (cEmActor *)self, 3.0f) != 0) {
                    self->emFlags &= ~0x8000;
                    if (self->unk568 != 0) {
                        self->step = 2;
                    } else {
                        Em_leaveGuard(self);
                        break;
                    }
                }
            }
        }
        if (self->slideTime > 0.0f) {
            self->emFlags &= ~0x8000;
            if (self->unk568 != 0) {
                self->step = 2;
            } else {
                func_002705D8(self);
                break;
            }
        }
        if (self->unk16EC > 0) {
            self->emFlags &= ~0x8000;
            if (self->unk568 != 0) {
                self->step = 2;
            } else {
                func_002705D8(self);
                break;
            }
        }
        break;
    case 2:
        self->unk1864 = 0;
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1430), EM_RES_REC(EM_RES(self), 0x1434), 0xA, 0.0f, 0, 0);
        self->timerA = 1;
        self->emFlags &= ~0x8000;
        self->step++;
        /* fallthrough */
    case 3:
        if (moveMotion(self) != 0) {
            self->emFlags &= ~0x8000;
            if (self->unk16EC > 0 || (irand() & 1)) {
                func_002705D8(self);
            } else {
                cEm00_setState(self, 0, 0x6B, 0);
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    if (self->seqFlags & GAMEOBJ_MOTION_END) {
        if (self->timerA != 0) {
            self->timerA = 0;
            cEmManage_damageEma2Near(&D_005864F0, self->pos);
        }
    } else {
        self->timerA = 1;
    }
}
