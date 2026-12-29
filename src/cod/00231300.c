/* sn-2.95.3-136 matched TU. */

#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cGameObj.h"
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/cDamageGive.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/rand.h"

/* The enemy numbers that use the second set of motion records. */
#define EM_CASE_ALT_MOTIONS \
    case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225: \
    case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: \
    case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A

#define EMFLAG_APPROACH     0x40400
#define PI_F                3.1415927f
#define TURN_FAST           0.19634955f /* pi / 16 per frame */
#define TURN_SLOW           0.049087387f /* pi / 64 per frame */
#define FACING_MAX          0.5235988f  /* 30 degrees */
#define STEP_GIVE_UP        10

/* The approach-and-strike steps (step at 0x2F6); steps 1 and 3 set EMFLAG_APPROACH.
 * - 0, 1: start the walk motions, turn toward the player at pi/16 a frame until the motion
 *   ends (0x231348..0x231428).
 * - 2, 3: start the stalk motions with a 300-frame timer (0x2314AC). The EM_CASE_ALT_MOTIONS
 *   enemies go to step 4 when playerDist is under 2.25 (0x2315D4); the others turn toward the
 *   player at pi/64 and go when it is under 1.44 and the player is within 30 degrees
 *   (0x231554, 0x2315B8). Step 10 when playerDist is over 225 (0x2315FC), the timer runs out
 *   or unk16EC is positive (0x231644).
 * - 4, 5: the strike; unk5F8 is rolled from stepArg (irand() % 10, 0x2317A0). A hit on
 *   give[0] sets timerB (0x2317D4), which the EM_CASE_ALT_MOTIONS enemies start at 1. At the
 *   motion's end the others go to step 8 if timerB is set, else call func_002705D8; the alt
 *   enemies always call it. On seqFlags 0x10 with timerB 0 and unk5F8 set, step 6.
 * - 6, 7: the follow-up strike, then back to step 2.
 * - 8, 9: one of two motions by irand() & 1 (0x231934), then func_002705D8.
 * - 10, 11: the give-up motions, then func_002705D8.
 * Every call ends in func_00260B30 (0x231A98). The (cGameObj *) and (cObjBase *) casts on
 * self are upcasts: cEm00 starts with their fields. */
__attribute__((section(".text.func_00231300")))
void func_00231300(cEm00 *self)
{
    unsigned short sel;
    int motA;
    int motB;
    float start;
    float turn;
    cVec *pos;
    unsigned int chance;

    switch (self->step) {
    case 0:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            motA = EM_RES_REC(EM_RES(self), 0x73C);
            motB = EM_RES_REC(EM_RES(self), 0x740);
            break;
        EM_CASE_ALT_MOTIONS:
            motA = EM_RES_REC(EM_RES(self), 0x1218);
            motB = EM_RES_REC(EM_RES(self), 0x121C);
            break;
        }
        func_002A8578(self, motA, motB, 10, 0.0f, sel, 0);
        self->stepArg = 0;
        self->step++;
        /* fallthrough */
    case 1:
        self->emFlags |= EMFLAG_APPROACH;
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * TURN_FAST);
        if (moveMotion(self) != 0) {
            self->step++;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            motA = EM_RES_REC(EM_RES(self), 0x744);
            motB = EM_RES_REC(EM_RES(self), 0x748);
            break;
        EM_CASE_ALT_MOTIONS:
            motA = EM_RES_REC(EM_RES(self), 0x1220);
            motB = EM_RES_REC(EM_RES(self), 0x1224);
            break;
        }
        func_002A8578(self, motA, motB, 10, 0.0f, sel, 0);
        self->timer = 300.0f;
        self->step++;
        /* fallthrough */
    case 3:
        self->emFlags |= EMFLAG_APPROACH;
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        switch (self->emNo) {
        default:
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * TURN_SLOW);
            if (self->playerDist < 1.44f) {
                /* With &self->pos->x in the call, 130 words differ (of 496); with the call
                 * inside absf and no turn local, 331. */
                pos = self->pos;
                turn = Turn_dest(&pos->x, self->rot.y, &Getplayer()->pos->x, PI_F);
                turn = absf(turn);
                if (turn < FACING_MAX) {
                    self->step = 4;
                }
            }
            break;
        EM_CASE_ALT_MOTIONS:
            if (self->playerDist < 2.25f) {
                self->step = 4;
            }
            break;
        }
        if (self->playerDist > 225.0f) {
            self->step = STEP_GIVE_UP;
        }
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            self->step = STEP_GIVE_UP;
        }
        if (self->unk16EC > 0) {
            self->step = STEP_GIVE_UP;
        }
        break;
    case 4:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            motA = EM_RES_REC(EM_RES(self), 0x74C);
            motB = EM_RES_REC(EM_RES(self), 0x750);
            self->timerA = 7;
            self->timerB = 0;
            StoreMotionParamsBoth_2609A8(self, 0x3E7, 0x11, 0x4E, -1, 0);
            start = 0.0f;
            break;
        EM_CASE_ALT_MOTIONS:
            StoreMotionParamsBoth_2609A8(self, 0x1E, 0x1C, 0x3E, -1, 0);
            motA = EM_RES_REC(EM_RES(self), 0x1230);
            motB = EM_RES_REC(EM_RES(self), 0x1234);
            start = 5.0f;
            self->timerB = 1;
            self->timerA = 0;
            break;
        }
        func_002A8578(self, motA, motB, 3, start, sel, 0);
        switch (self->stepArg) {
        case 0:
            chance = 7;
            break;
        case 1:
            chance = 5;
            break;
        case 2:
            chance = 3;
            break;
        case 3:
            chance = 1;
            break;
        default:
            chance = 0;
            break;
        }
        if (irand() % 10 < chance) {
            self->unk5F8 = 1;
        } else {
            self->unk5F8 = 0;
        }
        self->step++;
        /* fallthrough */
    case 5:
        if (self->give[0].give->attacker != 0) {
            self->timerB = 1;
        }
        if (self->timerA != 0) {
            self->timerA--;
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * TURN_FAST);
        }
        if (moveMotion(self) != 0) {
            switch (self->emNo) {
            default:
                if (self->timerB != 0) {
                    self->step = 8;
                } else {
                    func_002705D8(self);
                }
                break;
            EM_CASE_ALT_MOTIONS:
                func_002705D8(self);
                break;
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if ((self->seqFlags & 0x10) && self->timerB == 0 && self->unk5F8 != 0) {
            self->step = 6;
        }
        break;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x754),
                      EM_RES_REC(EM_RES(self), 0x758), 3, 0.0f, sel, 0);
        self->step++;
        /* fallthrough */
    case 7:
        if (moveMotion(self) != 0) {
            self->step = 2;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 8:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        if (irand() & 1) {
            motA = EM_RES_REC(EM_RES(self), 0x75C);
            motB = EM_RES_REC(EM_RES(self), 0x760);
        } else {
            motA = EM_RES_REC(EM_RES(self), 0x764);
            motB = EM_RES_REC(EM_RES(self), 0x768);
        }
        func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
        self->timerA = 7;
        self->step++;
        /* fallthrough */
    case 9:
        if (moveMotion(self) != 0) {
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case STEP_GIVE_UP:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            motA = EM_RES_REC(EM_RES(self), 0x76C);
            motB = EM_RES_REC(EM_RES(self), 0x770);
            break;
        EM_CASE_ALT_MOTIONS:
            motA = EM_RES_REC(EM_RES(self), 0x1228);
            motB = EM_RES_REC(EM_RES(self), 0x122C);
            break;
        }
        func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
        self->step++;
        /* fallthrough */
    case 11:
        if (moveMotion(self) != 0) {
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    func_00260B30(self);
}
