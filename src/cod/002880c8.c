#include "godhand/cCollisionSolid.h"
#include "godhand/cEm00.h"
#include "godhand/cEma2.h"
#include "godhand/motion.h"

/* func_002880C8 — ORs 0x10020 into the +0x15B0 flags, sets +0x54C=3.0f and runs
 * the 0x1346C8/0x134608 handler, then a +0x2F6 phase machine (record fields
 * 0x168/0x16C, mode 3) stepping moveMotion.  sn-2.95.3-136. */

extern int moveMotion(void *a0);

/* Phase machine on the step byte, 2 case labels. Calls cCollisionSolidManage_SetActive,
 * func_002A8578, moveMotion. */
__attribute__((section(".text.func_002880C8"))) void func_002880C8(cEma2 *self)
{
    int res;
    self->flags = self->flags | 0x10020;
    self->base.hitFlash = 3.0f;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    switch (self->base.step) {
        case 0:
            res = EM_RES(&self->base);
            func_002A8578(self, EM_RES_REC(res, 0x168), EM_RES_REC(res, 0x16C), 3, 0.0f, 0, 0);
            self->base.step = self->base.step + 1;
        case 1:
            moveMotion(self);
            break;
    }
}
