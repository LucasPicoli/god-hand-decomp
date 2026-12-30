/* sn-2.95.3-136 matched TU. */
#include "godhand/sceVu0.h"

extern void func_0030A650(void *dst, void *src, float a);

__attribute__((section(".text.sceVu0RotMatrix")))
void sceVu0RotMatrix(void *dst, void *src, const float *ang) {
    func_0030A650(dst, src, ang[2]);
    sceVu0RotMatrixY(dst, dst, ang[1]);
    func_0030A700(dst, dst, ang[0]);
}
