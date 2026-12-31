/* SN ProDG ee-gcc 2.95.3 matched TU. */

#include "godhand/motion.h"
#include "godhand/pl00.h"
#include "godhand/pl00Fn.h"
#include "godhand/cModelFn.h"
extern void func_001CF3A8(void *a0);

__attribute__((section(".text.pl00_SubscreenMode")))
void pl00_SubscreenMode(pl00 *self, int mode) {
    int v0;
    if (mode != 0) {
        self->base.mode = 5;
        *(unsigned char *)((char *)self + 0x420) = *(unsigned char *)((char *)self + 0x420) | 1;
        self->base.hitFlash = 5.0f;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
    } else {
        *(unsigned char *)((char *)self + 0x420) = *(unsigned char *)((char *)self + 0x420) & 0xFE;
        pl00_clearMotionCam(self, 0, 0);
        func_00126770(self);
        v0 = *(int *)((char *)self + 0x304);
        self->base.mode = 0;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        func_002A8578(self, *(int *)(v0 + 0x28) + v0, *(int *)(v0 + 0x2C) + v0, 0, 0.0f, 0, 0);
        moveMotion(self);
        cModel_calcParts((cModel *)self); /* (cModel *): pl00 starts with cModel's fields */
        IK_InverseKinematics((char *)self + 0x448, self);
        cModel_calcWorldParts((cModel *)self); /* (cModel *): pl00 starts with cModel's fields */
        if (*(int *)((char *)self + 0x6A8) != 0) {
            func_001CF3A8(*(void **)((char *)self + 0x6A8));
            cModel_calcParts(*(void **)((char *)self + 0x6A8));
        }
    }
}

__attribute__((section(".text.pl00_SubscreenMotSet")))
void pl00_SubscreenMotSet(pl00 *self, int motion) {
    func_001269E0(self, motion, 1);
    self->base.mode = 5;
    self->base.step = 2;
    self->base.phase = 0;
    self->base.stepArg = 0;
}
