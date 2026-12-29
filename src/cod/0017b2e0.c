/* sn-2.95.3-136: func_0017B2E0, double swing gimmick step (variant of 0017b0d8.c with start/stop SE calls). */
#include "godhand/cOmSubGimmick.h"
#include "godhand/cSnd.h"


__attribute__((section(".text.func_0017B2E0")))
void func_0017B2E0(cOmDoubleSwing *self)
{
    cVec ang;
    float z;
    int r;
    int r2;

    switch (self->base.phase) {
    case 0:
        if (self->swung == 0) {
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
            break;
        }
        ang.x = 1.3962634f;
        ang.y = 0.0f;
        ang.z = 0.0f;
        ang.w = 1.0f;
        z = ang.y;
        /* cast, here and below: cOmBase starts with cObj's fields */
        cOmSub_initMove1_ang(&self->moveA, (struct cObj *)self, 0, 0x5A, &ang, 0.2f, z, 0);
        cOmSub_setVibration(&self->moveA, 5, 5, 2.0f, 0.5f, 2.0f);
        cOmSub_initMove1_ang(&self->moveB, (struct cObj *)self, 2, 0x5A, &ang, 0.2f, z, 0);
        cOmSub_setVibration(&self->moveB, 5, 5, 2.0f, 0.5f, 2.0f);
        self->base.phase = 1;
        self->timer = 7;
        self->base.step = 0;
        self->base.stepArg = 0;
        /* fallthrough */
    case 1:
        if (self->timer < 0) {
            self->base.step = 0;
            self->base.phase = 2;
            self->base.stepArg = 0;
            cSnd_SeCall_2CB8A0(&D_005FEE00, 2, 0x1F, -1, -1, 0, 0);
        }
        self->timer -= 1;
        break;
    case 2:
        r = cOmSub_move(&self->moveA);
        r2 = cOmSub_move(&self->moveB);
        if (r == 0 && r2 == 0) {
            cSnd_SeCall_2CB8A0(&D_005FEE00, 2, 0x20, -1, -1, 0, 0);
            self->timer = 15;
            self->base.phase = 3;
            self->swung = 0;
            self->triggered = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 3:
        if (self->timer < 0) {
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        self->timer -= 1;
        break;
    }
}
