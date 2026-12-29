#include "godhand/cEm00.h"
#include "godhand/motion.h"
#include "godhand/cObjBaseFn.h"

/* func_0027E438 — +0x2F6 phase machine (record fields 0x190/0x194, mode 0): phase
 * 0 fires func_002A8578 and advances; both phases step moveMotion then add a unit
 * (1.0f) scaled vector into the +0x100 and +0xF0 fields.  sn-2.95.3-136. */
extern int moveMotion(void *a0);
/* Phase machine on the step byte, 2 case labels. Calls func_002A8578, moveMotion,
 * cObjBase_addNullSpeed_Rotation, cObjBase_addNullSpeed. */
__attribute__((section(".text.func_0027E438"))) void func_0027E438(cEm00 *self)
{
    int res;
    switch (self->step) {
        case 0:
            res = EM_RES(self);
            func_002A8578(self, EM_RES_REC(res, 0x190), EM_RES_REC(res, 0x194), 0, 0.0f, 0, 0);
            self->step = self->step + 1;
        case 1:
            moveMotion(self);
            cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
            cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
            break;
    }
}
