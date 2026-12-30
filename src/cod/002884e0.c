#include "godhand/cEm00.h"
#include "godhand/cEma2.h"
#include "godhand/motion.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cModelFn.h"

/* func_002884E0 — +0x2F6 phase machine: phase 0 fires func_002A8578 (record
 * fields 0xD8/0xDC, mode 0xA) and advances; both phases step moveMotion then
 * refresh the vec3 copy and forward the 0x30A2B0 handler.  sn-2.95.3-136. */
/* Phase machine on the step byte, 2 case labels. Calls func_002A8578, moveMotion,
 * cModel_calcNullPart, Add_nullspeed. */
__attribute__((section(".text.func_002884E0"))) void func_002884E0(cEma2 *self)
{
    int res;
    switch (self->base.step) {
        case 0:
            res = EM_RES(&self->base);
            func_002A8578(self, EM_RES_REC(res, 0xD8), EM_RES_REC(res, 0xDC), 0xA, 0.0f, 0, 0);
            self->base.step = self->base.step + 1;
        case 1:
            moveMotion(self);
            cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
            Add_nullspeed((cObjBase *)self);
            break;
    }
}
