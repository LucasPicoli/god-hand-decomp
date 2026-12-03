/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cObjBase.h"
#include "godhand/cGameObj.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/motion.h"

struct EmWeaponHolder;
extern void EmWeaponHolder_dropWeapons(struct EmWeaponHolder *self, unsigned int count, int arg);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);

#define EM_BOB_STEP             0.17453292f /* 10 degrees per frame */
#define EM_BOB_HEIGHT           0.02f

/* Enemy 0x211's weapon throws. It turns its solid collision off and turns to
 * the player every frame. Steps 0-1: a motion that calls func_0026B600 once,
 * on the first frame with seqFlags bit 1. Steps 2-3: a 90-frame wait, which
 * sets unk568 to 2. Steps 4-5: a throw motion that drops one weapon at the
 * start of each run of seqFlags bit 1 or 2; when it ends, step 4 starts it
 * again until unk568 counts down to 0. Steps 6-7: a 45-frame wait. Steps 8-9:
 * a double throw, one weapon for bit 1 and one for bit 2 on the same frame.
 * Steps 10-11: a 45-frame wait, then phase 0x7F. The body bobs up and down
 * every frame. */
__attribute__((section(".text.func_00243408")))
void func_00243408(cEm00 *self)
{
    unsigned short sel;
    float bob;

    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
    self->emFlags |= EMFLAG_NO_SOLID;
    switch (self->step) {
    case 0:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x2474), EM_RES_REC(EM_RES(self), 0x2478), 3, 0.0f, sel, 0);
        self->timerA = 1;
        self->unk60C = 0.0f;
        self->step++;
        /* fallthrough */
    case 1:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * EM_TURN_RATE);
        if (moveMotion(self) != 0) {
            self->step++;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if ((self->seqFlags & GAMEOBJ_MOTION_END) && self->timerA != 0) {
            self->timerA = 0;
            func_0026B600(self);
        }
        break;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x247C), EM_RES_REC(EM_RES(self), 0x2480), 3, 0.0f, sel, 0);
        self->unk568 = 2;
        self->timer = 90.0f;
        self->step++;
        /* fallthrough */
    case 3:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * EM_TURN_RATE);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            self->step++;
        }
        break;
    case 4:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x2484), EM_RES_REC(EM_RES(self), 0x2488), 3, 0.0f, sel, 0);
        self->timerA = 1;
        self->step++;
        /* fallthrough */
    case 5:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * EM_TURN_RATE);
        if (moveMotion(self) != 0) {
            if (--self->unk568 <= 0) {
                self->step = 6;
            } else {
                self->step = 4;
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->seqFlags & (GAMEOBJ_MOTION_END | GAMEOBJ_MOTION_LOOP)) {
            if (self->timerA != 0) {
                self->timerA = 0;
                EmWeaponHolder_dropWeapons((struct EmWeaponHolder *)self, 1, 0);
            }
        } else {
            self->timerA = 1;
        }
        break;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x247C), EM_RES_REC(EM_RES(self), 0x2480), 3, 0.0f, sel, 0);
        self->timer = 45.0f;
        self->step++;
        /* fallthrough */
    case 7:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * EM_TURN_RATE);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            self->step++;
        }
        break;
    case 8:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x248C), EM_RES_REC(EM_RES(self), 0x2490), 3, 0.0f, sel, 0);
        self->timerA = 1;
        self->step++;
        /* fallthrough */
    case 9:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * EM_TURN_RATE);
        if (moveMotion(self) != 0) {
            self->step++;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->seqFlags & (GAMEOBJ_MOTION_END | GAMEOBJ_MOTION_LOOP)) {
            if (self->timerA != 0) {
                self->timerA = 0;
                if (self->seqFlags & GAMEOBJ_MOTION_END) {
                    EmWeaponHolder_dropWeapons((struct EmWeaponHolder *)self, 1, 0);
                }
                if (self->seqFlags & GAMEOBJ_MOTION_LOOP) {
                    EmWeaponHolder_dropWeapons((struct EmWeaponHolder *)self, 1, 0);
                }
            }
        } else {
            self->timerA = 1;
        }
        break;
    case 10:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x2464), EM_RES_REC(EM_RES(self), 0x2468), 3, 0.0f, sel, 0);
        self->timer = 45.0f;
        self->step++;
        /* fallthrough */
    case 11:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * EM_TURN_RATE);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            cEm00_setState(self, 0, 0x7F, 0);
        }
        break;
    }
    bob = capVu0Sin(self->unk60C) * EM_BOB_HEIGHT;
    self->unk60C += self->speedRate * EM_BOB_STEP;
    self->unk60C = Adjust_theta(self->unk60C);
    self->pos->y += bob * self->speedRate;
}
