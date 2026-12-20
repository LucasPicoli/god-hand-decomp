/* sn-2.95.3-136 matched TU. */

extern void func_0030A650(void *, void *, float);
extern void sceVu0RotMatrix(void *, void *, const void *);

#include "godhand/mtx.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"

__attribute__((section(".text.MtxInitRotVec")))
void MtxInitRotVec(float *mtx, const cVec *rot, unsigned char order) {
    VU0_VMOVE_XYZW(4, 0);
    VU0_VMR32_XYZW(5, 4);
    VU0_VMR32_XYZW(6, 5);
    VU0_VMR32_XYZW(7, 6);
    VU0_SQC2(4, mtx, 0x30);
    VU0_SQC2(5, mtx, 0x20);
    VU0_SQC2(6, mtx, 0x10);
    VU0_SQC2(7, mtx, 0x0);
    switch (order) {
    case 0:
        func_0030A700(mtx, mtx, rot->x);
        sceVu0RotMatrixY(mtx, mtx, rot->y);
        func_0030A650(mtx, mtx, rot->z);
        break;
    case 1:
        func_0030A700(mtx, mtx, rot->x);
        func_0030A650(mtx, mtx, rot->z);
        sceVu0RotMatrixY(mtx, mtx, rot->y);
        break;
    case 2:
        sceVu0RotMatrixY(mtx, mtx, rot->y);
        func_0030A700(mtx, mtx, rot->x);
        func_0030A650(mtx, mtx, rot->z);
        break;
    case 3:
        sceVu0RotMatrixY(mtx, mtx, rot->y);
        func_0030A650(mtx, mtx, rot->z);
        func_0030A700(mtx, mtx, rot->x);
        break;
    case 4:
        func_0030A650(mtx, mtx, rot->z);
        func_0030A700(mtx, mtx, rot->x);
        sceVu0RotMatrixY(mtx, mtx, rot->y);
        break;
    case 5:
        sceVu0RotMatrix(mtx, mtx, rot);
        break;
    }
}
