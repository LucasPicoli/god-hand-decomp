/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBaseFn.h"

extern void cEmManage_SetPlCatched(void *a0);
extern void cEmManage_SetSlotWait(void *a0, int a1);
extern void CallWithAndClearField698_12AC28(void *a0);
extern void func_0012B928(void *a0);
extern void cEm00_GetPlMotion(void *a0, int a1, float f12, float f13);
extern void func_00124EC0(void *a0);
extern int moveMotion(void *a0);
extern void pl00_clearMotionCam(void *a0, int a1, int a2);
extern char D_005864F0[];

/* sn-2.95.3-136 matched TU. */















__attribute__((section(".text.func_00122A50")))
void func_00122A50(void *a0) {
    cGameObj *s1 = a0;
    char *o;
    float *d;
    float *s;
    float one;

    s1->hitFlash = 5.0f;
    o = *(char **)((char *)s1 + 0x694);
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s1, 0);
    cEmManage_SetPlCatched(D_005864F0);
    cEmManage_SetSlotWait(D_005864F0, 2);
    *(int *)((char *)s1 + 0x15F4) = *(int *)((char *)s1 + 0x15F4) | 0x80000;
    switch (s1->step) {
    case 0:
        CallWithAndClearField698_12AC28(s1);
        func_0012B928(s1);
        if (o != 0) {
            d = *(float **)(o + 0xF0);
            s = *(float **)((char *)s1 + 0xF0);
            if (d != s) {
                d[0] = s[0];
                d[1] = s[1];
                d[2] = s[2];
            }
            *(float *)(o + 0x104) = s1->rot.y;
        }
        cEm00_GetPlMotion(o, 0x54, 0.0f, 0.0f);
        s1->step = s1->step + 1;
        /* fallthrough */
    case 1:
        func_00124EC0(s1);
        if (moveMotion(s1) != 0) {
            s1->step = s1->step + 1;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, one);
        cObjBase_addNullSpeed((cObjBase *)s1, one);
        break;
    case 2:
        cEm00_GetPlMotion(o, 0x55, 0.0f, 0.0f);
        s1->step = s1->step + 1;
        /* fallthrough */
    case 3:
        func_00124EC0(s1);
        if (moveMotion(s1) != 0) {
            s1->step = s1->step + 1;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, one);
        cObjBase_addNullSpeed((cObjBase *)s1, one);
        break;
    case 4:
        cEm00_GetPlMotion(o, 0x56, 0.0f, 0.0f);
        s1->step = s1->step + 1;
        /* fallthrough */
    case 5:
        func_00124EC0(s1);
        if (moveMotion(s1) != 0) {
            s1->step = s1->step + 1;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, one);
        cObjBase_addNullSpeed((cObjBase *)s1, one);
        break;
    case 6:
        cEm00_GetPlMotion(o, 0x57, 0.0f, 0.0f);
        s1->step = s1->step + 1;
        /* fallthrough */
    case 7:
        func_00124EC0(s1);
        if (moveMotion(s1) != 0) {
            pl00_clearMotionCam(s1, 0, 0);
            s1->mode = 0;
            s1->phase = 0;
            s1->step = 0;
            s1->stepArg = 0;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, one);
        cObjBase_addNullSpeed((cObjBase *)s1, one);
        break;
    }
}
