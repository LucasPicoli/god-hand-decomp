/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cCoreSave.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/motion.h"
#include "godhand/cCamera.h"

/* Wait facing forward: hold the waiting motion until either of the enemies in cEmManage's
 * unk560[2] and unk560[3] is missing or has no vital left, emFlags has 0x20000000, or the game
 * level's timer runs out (600 at level 2, 450 at 3 to 5, else 750). Then wait 60
 * more, give unk1748, unk6D0 and unk6E0 their values and go to mode 0, phase 0x75. Steps 0 and 2
 * fall into 1 and 3; while waiting, unk617 is set, hitFlash is held at 3 and emFlags gets
 * EMFLAG_NO_SOLID and 0x20000. */
__attribute__((section(".text.func_00241908")))
void func_00241908(cEm00 *self)
{
    unsigned short nb;
    int done;

    switch (self->step) {
    case 0:
        nb = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x10A8), EM_RES_REC(EM_RES(self), 0x10AC),
                      0xA, 0.0f, nb, 0);
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        case 1:
        default:
            self->timer = 750.0f;
            break;
        case 2:
            self->timer = 600.0f;
            break;
        /* retail's jump table: with 3, 4 and 5 in one arm, 194 for 196 instructions */
        case 3:
            self->timer = 450.0f;
            break;
        case 4:
        case 5:
            self->timer = 450.0f;
            break;
        }
        self->step++;
        /* fallthrough */
    case 1:
        self->unk617 = 1;
        self->rot.y += Turn_dest_dir(self->rot.y, 0.0f, self->speedRate * EM_TURN_RATE);
        self->rot.y = Adjust_theta(self->rot.y);
        self->hitFlash = 3.0f;
        self->emFlags |= EMFLAG_NO_SOLID;
        self->emFlags |= 0x20000;
        moveMotion(self);
        /* (cObjBase *), here and below: an enemy starts with cObjBase's fields */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        done = 0;
        if (self->emFlags & 0x20000000)
            done = 1;
        /* retail sets done in two places per slot; one || test each is 192 for 196 instructions */
        if (D_005864F0.unk560[3] != 0) {
            if (D_005864F0.unk560[3]->vital <= 0) {
                done = 1;
            }
        } else {
            done = 1;
        }
        if (D_005864F0.unk560[2] != 0) {
            if (D_005864F0.unk560[2]->vital <= 0) {
                done = 1;
            }
        } else {
            done = 1;
        }
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            done = 1;
        }
        if (done) {
            self->step = 2;
        }
        break;
    case 2:
        self->timer = 60.0f;
        self->step++;
        /* fallthrough */
    case 3:
        self->unk617 = 1;
        self->hitFlash = 3.0f;
        self->emFlags |= EMFLAG_NO_SOLID;
        self->emFlags |= 0x20000;
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            self->unk1748 = 300.0f;
            self->unk6D0.x = 1.954f;
            self->unk6D0.y = 4.0f;
            self->unk6D0.z = -14.872f;
            self->unk6E0 = 0.0f;
            cEm00_setState(self, 0, 0x75, 0);
        }
        break;
    }
}
