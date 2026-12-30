/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/cEma2.h"
#include "godhand/cSnd.h"
#include "godhand/motion.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cModelFn.h"
#include "godhand/rand.h"

/* Phase machine on the step byte, 4 case labels. Calls cCollisionSolidManage_SetActive,
 * func_002A8578, moveMotion, cModel_calcNullPart, Add_nullspeed, cSnd_SeCall_2CBA48 and 3 more. */
__attribute__((section(".text.func_00287090"))) void func_00287090(cEma2 *self)
{
    int res;
    float f;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    switch (self->base.step) {
        case 0:
            self->flags = self->flags | 1;
            res = EM_RES(&self->base);
            func_002A8578(self, EM_RES_REC(res, 0x110), EM_RES_REC(res, 0x114), 0, 0.0f, 0, 0);
            self->timer = 10.0f;
            self->base.step = self->base.step + 1;
        case 1:
            moveMotion(self);
            cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
            Add_nullspeed((cObjBase *)self);
            f = self->timer - self->base.speedRate;
            self->timer = f;
            if (f <= 0.0f) {
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x60, (cObj *)self, 0, 0, 0, 0);
                self->timer = fRand0_1() * 60.0f + 90.0f;
            }
            break;
        case 2: {
            int b = EM_RES(&self->base);
            self->base.hp = 0;
            func_002A8578(self, EM_RES_REC(b, 0x118), EM_RES_REC(b, 0x11C), 0, 0.0f, 0, 0);
        }
            func_0028FB08((cEm00 *)self);
            cCoreSave_addKillNpcNum(&D_00569B70);
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x5F, (cObj *)self, 0, 0, 0, 0);
            self->base.step = self->base.step + 1;
        case 3:
            moveMotion(self);
            cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
            Add_nullspeed((cObjBase *)self);
            break;
    }
}
