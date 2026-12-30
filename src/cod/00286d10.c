#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/cEma2.h"
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"
#include "godhand/motion.h"
#include "godhand/capVu0.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/rand.h"
#include "godhand/cModelFn.h"

/* sn-2.95.3-136 matched TU. */

/* Phase machine on the step byte, 8 case labels. Calls capVu0MagnitudeSqXZ, func_002A74E0,
 * func_002A7CA0, func_002A8578, irand, cSnd_SeCall_2CBA48 and 4 more. */
__attribute__((section(".text.func_00286D10"))) void func_00286D10(cEma2 *self)
{
    cVec *s1 = &self->escPos;
    float f20;
    int v0;
    f20 = capVu0MagnitudeSqXZ(&s1->x, &self->base.pos->x);
    self->flags = self->flags & 0xFFFFFFFE;
    if ((D_007474A0.frame & 7) == (self->base.unk2FC & 7)) {
        func_002A74E0(&self->base, s1, 1);
        func_002A7CA0(&self->base, &self->unk1570);
    }
    switch (self->base.step) {
        case 0:
            if (self->base.hp < self->base.hpMax) {
                switch (self->base.emNo) {
                    default:
                        v0 = EM_RES(&self->base);
                        func_002A8578(self, EM_RES_REC(v0, 0xB8),
                                      EM_RES_REC(v0, 0xBC), 10, 0.0f, 0, 0);
                        break;

                    case 0x2A7:

                    case 0x2AB:
                        v0 = EM_RES(&self->base);
                        func_002A8578(self, EM_RES_REC(v0, 0x40),
                                      EM_RES_REC(v0, 0x44), 10, 0.0f, 0, 0);
                        break;
                }

            } else {
                switch (self->base.emNo) {
                    default:
                        if (irand() & 1) {
                            v0 = EM_RES(&self->base);
                            func_002A8578(self, EM_RES_REC(v0, 0x38),
                                          EM_RES_REC(v0, 0x3C), 10, 0.0f, 0, 0);
                        } else {
                            v0 = EM_RES(&self->base);
                            func_002A8578(self, EM_RES_REC(v0, 0x40),
                                          EM_RES_REC(v0, 0x44), 10, 0.0f, 0, 0);
                        }
                        break;

                    case 0x2A7:

                    case 0x2AB:
                        v0 = EM_RES(&self->base);
                        func_002A8578(self, EM_RES_REC(v0, 0x38),
                                      EM_RES_REC(v0, 0x3C), 10, 0.0f, 0, 0);
                        break;
                }
            }
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x5A, (cObj *)self, 0, 0, 0, 0);
            self->base.step = self->base.step + 1;

        case 1:
            cGameObj_SetTgtTurn(&self->base, &self->unk1570, 0.098174773f);
            if (moveMotion(self) != 0 && (self->flags & 0x200) == 0 && f20 > 100.0f &&
                self->base.emNo != 0x2A7 && self->base.emNo != 0x2AB && (irand() & 7) == 0) {
                self->base.step = 2;
                self->flags = self->flags | 0x200;
            }
            cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
            Add_nullspeed((cObjBase *)self);
            if (f20 < 1.0f) {
                float d;
                float ad;
                ad = (d = self->escPos.y - self->base.pos->y);
                if (d < 0.0f) {
                    ad = -d;
                }
                if (ad < 1.0f) {
                    self->base.mode = 0;
                    self->base.phase = 0;
                    self->base.step = (d = 0);
                    self->base.stepArg = 0;
                }
            }
            break;

        case 2:
            v0 = EM_RES(&self->base);
            func_002A8578(self, EM_RES_REC(v0, 0x178), EM_RES_REC(v0, 0x17C), 10, 0.0f, 0, 0);
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x5C, (cObj *)self, 0, 0, 0, 0);
            self->base.step = self->base.step + 1;

        case 3:
            cGameObj_SetTgtTurn(&self->base, &self->unk1570, 0.098174773f);
            if (moveMotion(self) != 0) {
                self->base.step = 0;
            }
            cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
            Add_nullspeed((cObjBase *)self);
            break;
    }
}
