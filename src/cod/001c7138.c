/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmSub.h"
#include "godhand/vu0.h"

/* *out = a + b in x, y and z, through a sum and a result temporary (sp+0x10 and sp+0 in
 * retail). s_ holds &sum for the copy out of it (retail keeps it in $a3, 0x1C714C and 0x1C727C,
 * and reads the sum through it at 0x1C7170, 0x1C71B8, 0x1C729C and 0x1C72E0); reading &sum by
 * name, 19 words differ (of 117). */
static __inline__ void cVec_sumOf(cVec *a, cVec *b, cVec *out)
{
    cVec ret;
    cVec sum;
    cVec *s_ = &sum;

    VU0_LQC2_SQC2_MEM(4, &sum, a);
    VU0_VADD_XYZ_IP(&sum, 0, b);
    VU0_LQC2_SQC2_MEM(4, &ret, s_);
    cVec_copy3(out, &ret);
}

/* Sets the walk's start and end from the base and the travel. When reverse is
 * COMSUB_REVERSED (0x1C7138..0x1C7140) the start is base plus travel (0x1C7184, 0x1C71CC)
 * and the end is the base (0x1C71EC, 0x1C7210); otherwise (0x1C7228) the start is the base
 * and the end is base plus travel. Position and rotation alike. */
__attribute__((section(".text.func_001C7138")))
void func_001C7138(cOmSub *self)
{
    if (self->reverse == COMSUB_REVERSED) {
        cVec_sumOf(&self->basePos, &self->movePos, &self->startPos);
        cVec_sumOf(&self->baseRot, &self->moveRot, &self->startRot);
        cVec_copy3(&self->endPos, &self->basePos);
        cVec_copy3(&self->endRot, &self->baseRot);
    } else {
        cVec_copy3(&self->startPos, &self->basePos);
        cVec_copy3(&self->startRot, &self->baseRot);
        cVec_sumOf(&self->basePos, &self->movePos, &self->endPos);
        cVec_sumOf(&self->baseRot, &self->moveRot, &self->endRot);
    }
}
