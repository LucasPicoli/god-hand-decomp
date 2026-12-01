/* sn-2.95.3-136: func_001AB730, gimmick open/close step: play the open motion with the solid
 * collision off, flash its damage collision when the motion ends, then close it again. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cOmBase.h"
#include "godhand/cDamageGive.h"
#include "godhand/cCoreSave.h"
#include "godhand/motion.h"
#include "godhand/cOmOpenClose.h"
extern int moveMotion(void *a0);
extern void cObjBase_addNullSpeed_Rotation(void *a0, float f);
extern void cObjBase_addNullSpeed(void *a0, float f);
extern void cDamageUnit_SetDamageCollFlashActiveById(char *unit, int id, int on, short time);

__attribute__((section(".text.func_001AB730")))
void func_001AB730(cOmOpenClose *self)
{
    cDamageGive *give;
    int mot;

    cCoreSave_getGameLevel(&D_00569B70);
    switch (self->base.step) {
    case 0:
        self->flags |= OPENCLOSE_OPENING;
        cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
        {
            int v0 = (int)self->base.pack;

            func_002A8578(self, *(int *)(v0 + 0x34) + v0, 0, 0xA, 0.0f, 0, 0);
        }
        self->base.step = self->base.step + 1;
    case 1:
        if (moveMotion(self) != 0) {
            self->flags &= ~OPENCLOSE_OPENING;
            {
                int v0 = (int)self->base.pack;

                mot = *(int *)(v0 + 0x38) + v0;
            }
            give = self->give;
            if (give != 0) {
                give->power = 0x3C;
                cDamageUnit_SetDamageCollFlashActiveById((char *)self->give, self->giveId, 1, 0x3C);
            }
            func_002A8578(self, mot, 0, 0xA, 0.0f, 0, 0);
            self->base.step = self->base.step + 1;
        }
        cObjBase_addNullSpeed_Rotation(self, 1.0f);
        cObjBase_addNullSpeed(self, 1.0f);
        break;
    case 2:
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation(self, 1.0f);
        cObjBase_addNullSpeed(self, 1.0f);
        break;
    case 3:
        if (moveMotion(self) != 0) {
            self->timer = 0x1E;
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 1);
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    }
}
