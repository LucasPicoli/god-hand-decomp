/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cObj.h"
#include "godhand/cOl30.h"
#include "godhand/cOl1c.h"
#include "godhand/cOm57.h"
#include "godhand/cCamManager.h"
#include "godhand/gameWork.h"

extern int D_003C2F84;
extern void cCamManager_setPlCamera(void *a0, int a1);
extern void cScenario__endSoftEvent(int a0);
extern void func_003201F0();
extern void func_0031F4A0();

__attribute__((section(".text.func_00171A70")))
int func_00171A70(char *a0, char *a1)
{
    char *a2 = a0 + 0x100;
    if (a2 != a1) {
        *(float *)(a0 + 0x100) = *(float *)(a1 + 0);
        *(float *)(a2 + 4) = *(float *)(a1 + 4);
        *(float *)(a2 + 8) = *(float *)(a1 + 8);
    }
    return func_001717C0(a0, *(int *)(a0 + 0xF0), a2);
}

__attribute__((section(".text.func_0017C408")))
void func_0017C408(char *a0, char *a1)
{
    char *a2 = a0 + 0x100;
    if (a2 != a1) {
        *(float *)(a0 + 0x100) = *(float *)(a1 + 0);
        *(float *)(a2 + 4) = *(float *)(a1 + 4);
        *(float *)(a2 + 8) = *(float *)(a1 + 8);
    }
    /* the casts: a0 is the object as bytes, 0xF0 holds its position pointer, a2 is a vector */
    func_0017C028((cOl1c *)a0, *(cVec **)(a0 + 0xF0), (cVec *)a2);
}

__attribute__((section(".text.func_001832A8")))
void func_001832A8(char *a0, char *a1)
{
    char *a2 = a0 + 0x100;
    if (a2 != a1) {
        *(float *)(a0 + 0x100) = *(float *)(a1 + 0);
        *(float *)(a2 + 4) = *(float *)(a1 + 4);
        *(float *)(a2 + 8) = *(float *)(a1 + 8);
    }
    /* (const cVec *): 0xF0 holds the object's position pointer and 0x100 is a vector. */
    cOl30_SetInitialPosition(a0, *(const cVec **)(a0 + 0xF0), (const cVec *)a2);
}

__attribute__((section(".text.func_001A4CF8")))
void func_001A4CF8(char *a0) {
    if (*(unsigned char *)(a0 + 0x763)) {
        cCamManager_setPlCamera(&D_00463050, 0);
        cScenario__endSoftEvent(D_003C2F84);
        D_00747A78 &= 0xFFFEFFFF;
    }
}

__attribute__((section(".text.func_001A95F0")))
void func_001A95F0(char *a0, char *a1)
{
    char *a2 = a0 + 0x100;
    if (a2 != a1) {
        *(float *)(a0 + 0x100) = *(float *)(a1 + 0);
        *(float *)(a2 + 4) = *(float *)(a1 + 4);
        *(float *)(a2 + 8) = *(float *)(a1 + 8);
    }
    /* the casts: a0 is the object as bytes, 0xF0 holds its position pointer, a2 is a vector */
    func_001A9210((cOm57 *)a0, *(cVec **)(a0 + 0xF0), (cVec *)a2);
}

/* Plays sound 0xA4 unless its 150-frame wait runs, then starts the wait. */
__attribute__((section(".text.func_00294A88")))
void func_00294A88(cEmManage *self) {
    if (self->unk542 != 0) return;
    self->unk542 = 0x96;
    cSnd_SeCall_2CB8A0(&D_005FEE00, 2, 0xA4, -1, -1, 0, 0);
}

/* Store the offset (x, y, z) and update the shape. */
__attribute__((section(".text.cCollisionShape_setOffsetPos")))
void cCollisionShape_setOffsetPos(cCollisionShape *self, const cVec *ofs)
{
    cVec_copy3(&self->ofs, ofs);
    func_002BB2D8(self);
}

/* Store the rotation (x, y, z) and update the shape. */
__attribute__((section(".text.func_002BB298")))
void func_002BB298(cCollisionShape *self, const cVec *rot)
{
    cVec_copy3(&self->rot, rot);
    func_002BB2D8(self);
}

__attribute__((section(".text.func_00304BF8")))
int func_00304BF8(char *a0) {
    cObj *a1 = *(char **)(a0 + 0x108);
    if (a1 != 0) {
        *(int *)(a0 + 0x240) = a1->mode;
        *(int *)(a0 + 0x244) = a1->phase;
        *(int *)(a0 + 0x248) = a1->step;
        *(int *)(a0 + 0x24C) = a1->stepArg;
        return func_00303A20(a0);
    }
    return 0;
}

__attribute__((section(".text.__is_pointer__FPv")))
int __is_pointer__FPv(char *a0) {
    int v0 = 0;
    if (a0 != 0) {
        char *p = *(char **)(a0 + 4);
        v0 = __dynamic_cast(*(int *)(p + 4), func_003201F0, 1,
                           a0 + *(short *)p, func_0031F4A0, a0);
    }
    return v0 != 0;
}
