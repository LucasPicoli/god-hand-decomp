#include "godhand/motion.h"
/* SN ProDG ee-gcc 2.95.3 matched TU. */

__attribute__((section(".text.CopyVec3ToField30_147C40")))
void CopyVec3ToField30_147C40(float *a0, float *a1) {
    a0[12] = a1[0];
    a0[13] = a1[1];
    a0[14] = a1[2];
}

__attribute__((section(".text.SetMotionStep")))
void SetMotionStep(void *obj, float step) {
    if (*(unsigned short*)((char*)obj + 0x434) & 0x4) {
        step = -step;
    }
    *(float*)((char*)obj + 0x444) = step;
}
