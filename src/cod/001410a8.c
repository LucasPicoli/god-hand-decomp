/* sn-2.95.3-136 matched TU. */
/* func_001410A8, 0x1410A8: the cockpit's (DispMgr) draw, called from Trans; it does nothing while
 * GameWork.unk58C has bit 31 set. While GameWork.flags bit 3 is set and debugFlags bit 0x800 is
 * clear it runs the sequence its state byte steps through: the game-over panel, or the end of the
 * extra game or the Kurohuku battle. Otherwise it draws the displays and calls vtable entry 5 of
 * every registered object whose byte 0x78 is 0; while bit 25 of D_00747A80 is set it draws only
 * the record at 0x1520. */
#include "godhand/bitWord.h"
#include "godhand/gameWork.h"
#include "godhand/cGame.h"
#include "godhand/cScenario.h"
#include "godhand/cSnd.h"
#include "godhand/classFADE.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDoor.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/padWork.h"
#include "godhand/DispMgr.h"
#include "godhand/roomStart.h"

extern unsigned int D_00747A80;

/* The game-over panel has played all its steps. Retail sets 0 or 1 by a branch and keeps the low
 * byte (0x141280 to 0x14128C), as a function returning a byte does. */
static __inline__ unsigned char cCockGameOver_isDone(const cCockGameOver *self)
{
    if (self->step == 3) {
        return 1;
    }
    return 0;
}

/* Draw the message display if `on` is set. Retail tests the flag again here (0x1415A8), after the
 * test that leads to it, as in func_00140E58; the helper is our guess. */
static __inline__ void DispMgr_transMess(DispMgr *self, unsigned char on)
{
    if (on) {
        ForwardIdBaseTransIfValid_13F208(&self->mess);
    }
}

/* Draw the cockpit, or run its game-over sequence (see the file comment). */
__attribute__((section(".text.func_001410A8")))
void func_001410A8(DispMgr *self)
{
    cVec pos;
    cRoomJump jump;
    float angle;
    short key;
    int i;
    unsigned long stop;     /* flags5E0 bit 25; the 64-bit type is our guess */

    if (GAMEWORK_AT(unk58C) < 0) {
        return;
    }
    {
        if (TestBitOf(GAMEWORK_AT(flags), GAMEWORK_HIDE_UI_BIT)
            && (GAMEWORK_AT(debugFlags) & 0x800) == 0) {
            switch (self->overState) {
            case 0:
                func_0013D400(&self->gameOver);
                self->overWait = 150;
                self->overState++;
                if (D_003C2F84->extraGame != 0) {
                    classFADE_start(&D_00747470, 0, 10, 0, 0, 0xFF000000, 30);
                    self->overWait = 30;
                    self->overState = 10;
                } else {
                    /* (const int *): TestBit takes the word as an int; bit 3 is set while the
                     * Kurohuku battle is running */
                    if (TestBit((const int *)&D_00568240.flags, 3)) {
                        classFADE_start(&D_00747470, 0, 10, 0, 0, 0xFF000000, 30);
                        self->overWait = 30;
                        self->overState = 20;
                    }
                }
                break;
            case 1:
                if (self->overWait > 0) {
                    self->overWait--;
                } else {
                    /* One mask a statement: retail ors them in one at a time (0x141208 to
                     * 0x141230). */
                    D_00747A78 |= 0x80000000;
                    D_00747A78 |= GAMEFLAG_FREEZE;
                    D_00747A78 |= 0x20000000;
                    D_00747A78 |= GAMEFLAG_EFFECT_OFF;
                    D_00747A78 |= 0x20000;
                    D_00747A78 |= 0x4000000;
                    classPAD_WORK_Pad_act_all_stop(D_005E8140);
                    for (key = 0; key < 0x34; key++) { /* 0x34: every sound key */
                        cSnd_SeFadeVoicesByKey(&D_005FEE00, key, 10);
                    }
                }
                func_0013D540(&self->gameOver);
                func_0013DAE0(&self->gameOver);
                if (cCockGameOver_isDone(&self->gameOver)) {
                    self->overState++;
                    classFADE_start(&D_00747470, 0, 10, 0, 0xFF000000, 0xFF000000, 1);
                }
                break;
            case 2:
                D_005CAC90.state = 5;
                D_005CAC90.unk001[0] = 0;
                D_005CAC90.unk001[1] = 0;
                D_005CAC90.unk001[2] = 0;
                func_002BE980(&jump, D_007474A0.jumpTbl);
                if (self->gameOver.on != 0) {
                    D_007474A0.flags |= 0x4000000;
                } else if ((D_00569B70.data->flags & 0x4000000) != 0) {
                    /* casts: startPos and the w after it are copied as one cVec */
                    CVEC_COPY(pos, (cVec *)D_007474A0.startPos);
                    angle = D_007474A0.startAngle;
                    cRoomJump_setNextPos(&jump, 0, 0, 0);
                    cVec_copy3((cVec *)D_007474A0.startPos, &pos);
                    D_007474A0.startAngle = angle;
                } else {
                    cRoomJump_setNextPos(&jump, 0x20, 0, 0);
                }
                /* cast: the block from unk58C on is a GameSys. Retail forms its address and
                 * reads flags598 at +0xC from it (0x141390, 0x141398). */
                ((GameSys *)&GAMEWORK_AT(unk58C))->flags598 |= 0x40;
                GAMEWORK_AT(flags) &= ~(1 << GAMEWORK_HIDE_UI_BIT);
                self->overState = 0;
                break;
            case 10:
                if (self->overWait > 0) {
                    self->overWait--;
                    break;
                }
                D_00747A78 |= 0x80000000;
                D_00747A78 |= GAMEFLAG_FREEZE;
                D_00747A78 |= 0x20000000;
                D_00747A78 |= GAMEFLAG_EFFECT_OFF;
                D_00747A78 |= 0x20000;
                D_00747A78 |= 0x4000000;
                classPAD_WORK_Pad_act_all_stop(D_005E8140);
                for (key = 0; key < 0x34; key++) { /* 0x34: every sound key */
                    cSnd_SeFadeVoicesByKey(&D_005FEE00, key, 10);
                }
                D_00747A24 &= ~(1 << GAMEWORK_HIDE_UI_BIT);
                /* cast: the definition's view of cScenario */
                cScenario_endExtraGame((struct RoomJumpTarget *)D_003C2F84);
                self->overState++;
                break;
            case 20:
                if (self->overWait > 0) {
                    self->overWait--;
                    break;
                }
                D_00747A78 |= 0x80000000;
                D_00747A78 |= GAMEFLAG_FREEZE;
                D_00747A78 |= 0x20000000;
                D_00747A78 |= GAMEFLAG_EFFECT_OFF;
                D_00747A78 |= 0x20000;
                D_00747A78 |= 0x4000000;
                classPAD_WORK_Pad_act_all_stop(D_005E8140);
                for (key = 0; key < 0x34; key++) { /* 0x34: every sound key */
                    cSnd_SeFadeVoicesByKey(&D_005FEE00, key, 10);
                }
                D_00747A24 &= ~(1 << GAMEWORK_HIDE_UI_BIT);
                /* cast: as above */
                cScenario_endKurohukuBattle((struct RoomJumpTarget *)D_003C2F84);
                self->overState++;
                break;
            }
            return;
        }
    }
    stop = GameFlag_test(D_00747A80, 0x2000000);
    if (!stop) {
        IdDrawObj_transIfShown(&self->bossBar);
        func_00140638(&self->track);
        func_0013EBA0(&self->lastBossBar);
        ForwardIfStateActive_147460((char *)&self->tutorial); /* cast: it takes char * */
        for (i = 0; i < DISPMGR_SLOT_NUM; i++) {
            /* cast: every registered object starts with DispMgrSub's head */
            DispMgrSub *o = (DispMgrSub *)self->slot[i].obj;

            if (o != 0 && o->noTrans == 0) {
                /* cast: the vtable delta is in bytes */
                o->vt[DISPMGR_SUB_TRANS].pfn((char *)o + o->vt[DISPMGR_SUB_TRANS].delta);
            }
        }
    } else {
        DispMgr_transMess(self, stop);
    }
}
