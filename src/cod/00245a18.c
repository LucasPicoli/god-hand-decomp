/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cGameObj.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cCamera.h"
#include "godhand/cCoreSave.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/angle.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/rand.h"

#define TURN_FAST               0.19634955f /* pi / 16 per frame */
#define TURN_SLOW               0.049087387f /* pi / 64 per frame */
#define EM_NEAR                 16.0f

/* Spinning attack. It winds up turning to the player, then either lunges (half the time, when
 * near) or spins at one of 2, 3 or 5 picks by game level, drifting at a speed set by the pick
 * (0x245CC4..0x245D10). The lunge turns toward the player for a time shorter below level 5.
 * The jump tables (0x245BC4, 0x245C54) mean the original listed the levels as separate cases.
 * The lunge effect is started by the same call in both arms of the level 5 test (0x245E8C,
 * 0x245EA4, 0x245EC4). */
__attribute__((section(".text.func_00245A18")))
void func_00245A18(cEm00 *self)
{
    unsigned int n;
    unsigned int i;
    int motA;
    int motB;
    float turn;
    cVec *from;

    /* (cGameObj *): cEm00 begins with cGameObj's fields */
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x3538),
                      EM_RES_REC(EM_RES(self), 0x353C), 3, 0.0f, 0, 0);
        InitRenderStruct_2A8608((cGameObj *)self, 0x77, 8, 0, 2, self->weapon375);
        self->timer = 15.0f;
        self->step++;
        /* fallthrough */
    case 1:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * TURN_FAST);
        self->hitFlash = 3.0f;
        if (moveMotion(self) != 0) {
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->seqFlags & 1) {
            if (self->playerDist < EM_NEAR && (irand() & 1)) {
                self->step = 4;
                break;
            }
            switch (cCoreSave_getGameLevel(&D_00569B70)) {
            default:
            case 1:
                n = 2;
                break;
            case 2:
                n = 3;
                break;
            case 3:
                n = 5;
                break;
            case 4:
                n = 5;
                break;
            case 5:
                n = 5;
                break;
            }
            self->stepArg = irand() % n;
            for (i = 0; i < n; i++) {
                if (self->stepArg != i) {
                    /* (unsigned char *): func_00260890 takes the enemy as bytes */
                    func_00260890((unsigned char *)self, i);
                }
            }
            self->step = 2;
            switch (cCoreSave_getGameLevel(&D_00569B70)) {
            default:
            case 1:
                self->idleTimer = 1800.0f;
                break;
            case 2:
                self->idleTimer = 1350.0f;
                break;
            case 3:
                self->idleTimer = 1350.0f;
                break;
            case 4:
                self->idleTimer = 1350.0f;
                break;
            case 5:
                self->idleTimer = 900.0f;
                break;
            }
        }
        break;
    case 2:
        switch (self->stepArg) {
        default:
        case 0:
            self->timer = 0.0f;
            break;
        case 1:
            self->timer = 0.2f;
            break;
        case 2:
            self->timer = -0.2f;
            break;
        case 3:
            self->timer = 0.4f;
            break;
        case 4:
            self->timer = -0.4f;
            break;
        }
        if (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) {
            InitRenderStruct_2A8608((cGameObj *)self, 0x77, 9, 0, 2, self->weapon375);
        }
        self->timer2 = 30.0f;
        self->step++;
        /* fallthrough */
    case 3:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * TURN_SLOW);
        self->hitFlash = 3.0f;
        if (moveMotion(self) != 0) {
            func_002A8578(self, EM_RES_REC(EM_RES(self), 0x3418),
                          EM_RES_REC(EM_RES(self), 0x341C), 3, 0.0f, 0, 0);
        }
        self->nullSpeed.x = self->timer * self->speedRate;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->timer2 -= self->speedRate;
        if (self->timer2 <= 0.0f) {
            func_002705D8(self);
        }
        break;
    case 4:
        motA = EM_RES_REC(EM_RES(self), 0x3544);
        motB = EM_RES_REC(EM_RES(self), 0x3548);
        if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
            motB = EM_RES_REC(EM_RES(self), 0x354C);
        }
        func_002A8578(self, motA, motB, 3, 0.0f, 0, 0);
        if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
            InitRenderStruct_2A8608((cGameObj *)self, 0x77, 0xA, 0, 2, self->weapon375);
        } else {
            InitRenderStruct_2A8608((cGameObj *)self, 0x77, 0xA, 0, 2, self->weapon375);
        }
        self->timerA = 15;
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        case 5:
            break;
        default:
        case 1:
            self->timerA = (int)(self->timerA * 0.75f);
            break;
        case 2:
            self->timerA = (int)(self->timerA * 0.8f);
            break;
        case 3:
        case 4:
            self->timerA = (int)(self->timerA * 0.9f);
            break;
        }
        self->timer = self->rot.y;
        self->step++;
        /* fallthrough */
    case 5:
        if (self->timerA != 0) {
            self->timerA--;
            from = self->pos;   /* retail loads pos before Getplayer() (0x245F7C) */
            turn = Turn_dest(&from->x, self->timer, &Getplayer()->pos->x,
                             self->speedRate * TURN_FAST);
            self->timer += turn;
            self->timer = Adjust_theta(self->timer);
            self->rot.y += turn;
            self->rot.y = Adjust_theta(self->rot.y);
        }
        if (moveMotion(self) != 0) {
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->unk1864 == 0) {
            func_00260B30(self);
        }
        break;
    }
    if (self->seqFlags & 3) {
        self->timerC = 1;
    }
    if (self->timerC != 0) {
        self->emFlags2 &= ~CEM00_FLAG2_ATTACKING;
    }
}
