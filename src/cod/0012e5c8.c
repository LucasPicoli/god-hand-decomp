#include "godhand/cCollisionScroll.h"
#include "godhand/vu0.h"

/* func_0012E5C8 — object constructor: set the vtable pointer at 0x198, zero a
 * block of quadwords (0x30..0x160) and several head words, return the object.
 * sn-2.95.3-136 (return-value move scheduled to match; cygnus swaps it). */

extern int D_0041D540;

__attribute__((section(".text.func_0012E5C8")))
cCollisionScroll *func_0012E5C8(cCollisionScroll *self) {
    self->vt = &D_0041D540;
    VU0_SQC2_VF0_MEM(&self->min, 0);
    VU0_SQC2_VF0_MEM(&self->max, 0);
    VU0_SQC2_VF0_MEM(&self->cell, 0);
    VU0_SQC2_VF0_MEM(&self->boxMin, 0);
    VU0_SQC2_VF0_MEM(&self->boxMax, 0);
    VU0_SQC2_VF0_MEM(&self->segFrom, 0);
    VU0_SQC2_VF0_MEM(&self->segTo, 0);
    VU0_SQC2_VF0_MEM(&self->dir, 0);
    VU0_SQC2_VF0_MEM(&self->from, 0);
    VU0_SQC2_VF0_MEM(&self->to, 0);
    VU0_SQC2_VF0_MEM(&self->center, 0);
    VU0_SQC2_VF0_MEM(&self->hitPos, 0);
    VU0_SQC2_VF0_MEM(&self->hitNormal, 0);
    VU0_SQC2_VF0_MEM(&self->unk150, 0);
    VU0_SQC2_VF0_MEM(&self->unk160, 0);
    self->data = 0;
    self->layers = 0;
    self->groups = 0;
    self->entries = 0;
    self->unk0C = 0;
    self->cells = 0;
    self->index = 0;
    self->firstBody = 0;
    self->bodyNum = 0;
    return self;
}
