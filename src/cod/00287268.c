/* sn-2.95.3-136 matched TU. */

/* cEma2_stepGrowlWhileActive: an enemy that holds one pose and growls at random intervals
 * while any actor is active. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cEm00.h"
#include "godhand/cEma2.h"
#include "godhand/cSnd.h"
#include "godhand/motion.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cModelFn.h"
#include "godhand/rand.h"

extern int IsAnyActorActive_289418(void *a0);

__attribute__((section(".text.cEma2_stepGrowlWhileActive")))
void cEma2_stepGrowlWhileActive(cEma2 *self)
{
    int res;
    float t;

    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    switch (self->base.step) {
    case 0:
        self->flags = self->flags | 0x10;
        res = EM_RES(&self->base);
        func_002A8578(self, EM_RES_REC(res, 0x120), EM_RES_REC(res, 0x124), 0xA, 0.0f, 0, 0);
        self->timer = 10.0f;
        self->base.step = self->base.step + 1;
    case 1:
        self->base.hitFlash = 3.0f;
        moveMotion(self);
        cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
        Add_nullspeed((cObjBase *)self);
        break;
    }
    if (IsAnyActorActive_289418(self) != 0) {
        t = self->timer - self->base.speedRate;
        self->timer = t;
        if (t <= 0.0f) {
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x60, (cObj *)self, 0, 0, 0, 0);
            self->timer = fRand0_1() * 30.0f + 60.0f;
        }
    } else {
        self->timer = 10.0f;
    }
}
