#include "godhand/motion.h"
/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/mtx.h"

__attribute__((section(".text.CopyVec3ToField30_147C40")))
void CopyVec3ToField30_147C40(float *mtx, const cVec *pos) {
    mtx[12] = pos->x;
    mtx[13] = pos->y;
    mtx[14] = pos->z;
}

__attribute__((section(".text.SetMotionStep")))
void SetMotionStep(void *obj, float step) {
    if (*(unsigned short*)((char*)obj + 0x434) & 0x4) {
        step = -step;
    }
    *(float*)((char*)obj + 0x444) = step;
}
