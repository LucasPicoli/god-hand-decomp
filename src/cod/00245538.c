/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cObjBase.h"
#include "godhand/cGameObj.h"
#include "godhand/motion.h"
#include "godhand/capVu0.h"

extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);

extern cSceAtManager D_005FEA60;
extern int FindNodeByHit_2C2490(cSceAtManager *self, void *shape, float *out);

/* Walk to the goal point that FindNodeByHit_2C2490 gives. In step 0, when it
 * returns 1 the walk takes steps 2-3 instead. Steps 0-1 play the first motion;
 * when it ends, unk1734 is cleared and func_002705D8 picks the next action.
 * Steps 2-3 play the turn-and-walk motion and turn toward the goal until it is
 * within 0.5 (after that the turn stays off); when the motion ends the walk
 * goes back to step 0. */
__attribute__((section(".text.func_00245538")))
void func_00245538(cEm00 *self)
{
    unsigned short nb;
    int mot;
    int sub;

    if (self->step == 0 && FindNodeByHit_2C2490(&D_005FEA60, self->pos, &self->walkGoal.x) == 1) {
        self->step = 2;
    }
    switch (self->step) {
    case 0:
        nb = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            mot = EM_RES_REC(EM_RES(self), 0x348);
            sub = EM_RES_REC(EM_RES(self), 0x34C);
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
        case 0x245: case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            mot = EM_RES_REC(EM_RES(self), 0xAE4);
            sub = EM_RES_REC(EM_RES(self), 0xAE8);
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
        case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
        case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
            mot = EM_RES_REC(EM_RES(self), 0x13D8);
            sub = EM_RES_REC(EM_RES(self), 0x13DC);
            break;
        }
        func_002A8578(self, mot, sub, 3, 0.0f, nb, 0);
        self->step++;
        /* fallthrough */
    case 1:
        if (moveMotion(self) != 0) {
            self->unk1734 = 0.0f;
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 2:
        nb = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            mot = EM_RES_REC(EM_RES(self), 0x350);
            sub = EM_RES_REC(EM_RES(self), 0x354);
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
        case 0x245: case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            mot = EM_RES_REC(EM_RES(self), 0xAEC);
            sub = EM_RES_REC(EM_RES(self), 0xAF0);
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
        case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
        case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
            mot = EM_RES_REC(EM_RES(self), 0x13E0);
            sub = EM_RES_REC(EM_RES(self), 0x13E4);
            break;
        }
        func_002A8578(self, mot, sub, 3, 0.0f, nb, 0);
        self->timerA = 1;
        self->step++;
        /* fallthrough */
    case 3:
        if (capVu0MagnitudeSqXZ(&self->walkGoal.x, &self->pos->x) > 0.25f && self->timerA != 0) {
            cGameObj_SetTgtTurn((cGameObj *)self, &self->walkGoal, self->speedRate * 0.3926991f);
        } else {
            self->timerA = 0;
        }
        if (moveMotion(self) != 0) {
            self->step = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
}
