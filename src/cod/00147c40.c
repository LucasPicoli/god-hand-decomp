/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/mtx.h"

__attribute__((section(".text.CopyVec3ToField30_147C40")))
void CopyVec3ToField30_147C40(float *mtx, const cVec *pos) {
    mtx[12] = pos->x;
    mtx[13] = pos->y;
    mtx[14] = pos->z;
}

__attribute__((section(".text.SetMotionStep")))
void SetMotionStep(void *a0, float f12) {
    if (*(unsigned short*)((char*)a0 + 0x434) & 0x4) {
        f12 = -f12;
    }
    *(float*)((char*)a0 + 0x444) = f12;
}
