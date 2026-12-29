/* sn-2.95.3-136 matched TU. */
#include "godhand/cDamageManage.h"
#include "godhand/cGameObj.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/cCollisionScroll.h"

extern int ClearStateAndFlag_1C7E08();
extern char D_004238D8[];
extern char D_004239C8[];
extern char D_00423AB8[];

/* clone */


__attribute__((section(".text.func_0018B6A0")))
void func_0018B6A0(cGameObj *a0) {
    int v1;
    v1 = cOmBase_checkDamage((cOmBase *)a0, *(struct cDamageTake **)((char*)a0 + 0x650));
    if (v1 == 1) {
        if (a0->hp <= 0) {
            int v3 = *(int *)((char*)a0 + 0x5B0);
            *(char *)((char*)a0 + 0x2F4) = 2;
            *(char *)((char*)a0 + 0x2F5) = 0;
            *(char *)((char*)a0 + 0x2F6) = 0;
            *(char *)((char*)a0 + 0x2F7) = 0;
            *(int *)((char*)a0 + 0x5B0) = v3 | 1;
        } else {
            *(char *)((char*)a0 + 0x2F4) = (char)v1;
            *(char *)((char*)a0 + 0x2F5) = 0;
            *(char *)((char*)a0 + 0x2F6) = 0;
            *(char *)((char*)a0 + 0x2F7) = 0;
        }
    }
}

/* clone */





__attribute__((section(".text.func_0018BF40")))
void func_0018BF40(void *a0) {
    int v0;
    v0 = (*(int*)((char*)a0 + 0x5B0) & -9) | 4;
    *(int*)((char*)a0 + 0x5B0) = v0;
    if (*(int*)((char*)a0 + 0x650) != 0) {
        cDamageUnit_SetDamageCollActive(*(cDamageUnit **)((char*)a0 + 0x650), 0);
    }
    cCollisionScroll_SetCollEnableByName(&D_005CAE50, ((cOmBase *)a0)->modelHandle, 0);
    ClearStateAndFlag_1C7E08(a0);
}

/* clone */





__attribute__((section(".text.func_0018C120")))
void func_0018C120(void *a0, void *a1) {
    int v1;
    *(int **)((char *)a0 + 0x214) = &D_004238D8;
    v1 = *(int *)((char *)a0 + 0x650);
    if (v1 != 0) {
        ClearAndResetFields_1FE278(&D_00574380, (void *)v1);
        *(int *)((char *)a0 + 0x650) = 0;
    }
    func_001C7DE0(a0, a1);
}

/* clone */


__attribute__((section(".text.func_0018C4A8")))
void func_0018C4A8(cGameObj *a0) {
    int v1;
    v1 = cOmBase_checkDamage((cOmBase *)a0, *(struct cDamageTake **)((char*)a0 + 0x650));
    if (v1 == 1) {
        if (a0->hp <= 0) {
            int v3 = *(int *)((char*)a0 + 0x5B0);
            *(char *)((char*)a0 + 0x2F4) = 2;
            *(char *)((char*)a0 + 0x2F5) = 0;
            *(char *)((char*)a0 + 0x2F6) = 0;
            *(char *)((char*)a0 + 0x2F7) = 0;
            *(int *)((char*)a0 + 0x5B0) = v3 | 1;
        } else {
            *(char *)((char*)a0 + 0x2F4) = (char)v1;
            *(char *)((char*)a0 + 0x2F5) = 0;
            *(char *)((char*)a0 + 0x2F6) = 0;
            *(char *)((char*)a0 + 0x2F7) = 0;
        }
    }
}

/* clone */





__attribute__((section(".text.func_0018CD48")))
void func_0018CD48(void *a0) {
    int v0;
    v0 = (*(int*)((char*)a0 + 0x5B0) & -9) | 4;
    *(int*)((char*)a0 + 0x5B0) = v0;
    if (*(int*)((char*)a0 + 0x650) != 0) {
        cDamageUnit_SetDamageCollActive(*(cDamageUnit **)((char*)a0 + 0x650), 0);
    }
    cCollisionScroll_SetCollEnableByName(&D_005CAE50, ((cOmBase *)a0)->modelHandle, 0);
    ClearStateAndFlag_1C7E08(a0);
}

/* clone */





__attribute__((section(".text.func_0018CF28")))
void func_0018CF28(void *a0, void *a1) {
    int v1;
    *(int **)((char *)a0 + 0x214) = &D_004239C8;
    v1 = *(int *)((char *)a0 + 0x650);
    if (v1 != 0) {
        ClearAndResetFields_1FE278(&D_00574380, (void *)v1);
        *(int *)((char *)a0 + 0x650) = 0;
    }
    func_001C7DE0(a0, a1);
}

/* clone */


__attribute__((section(".text.func_0018D298")))
void func_0018D298(cGameObj *a0) {
    int v1;
    v1 = cOmBase_checkDamage((cOmBase *)a0, *(struct cDamageTake **)((char*)a0 + 0x650));
    if (v1 == 1) {
        if (a0->hp <= 0) {
            int v3 = *(int *)((char*)a0 + 0x5B0);
            *(char *)((char*)a0 + 0x2F4) = 2;
            *(char *)((char*)a0 + 0x2F5) = 0;
            *(char *)((char*)a0 + 0x2F6) = 0;
            *(char *)((char*)a0 + 0x2F7) = 0;
            *(int *)((char*)a0 + 0x5B0) = v3 | 1;
        } else {
            *(char *)((char*)a0 + 0x2F4) = (char)v1;
            *(char *)((char*)a0 + 0x2F5) = 0;
            *(char *)((char*)a0 + 0x2F6) = 0;
            *(char *)((char*)a0 + 0x2F7) = 0;
        }
    }
}

/* clone */





__attribute__((section(".text.func_0018DB00")))
void func_0018DB00(void *a0) {
    int v0;
    v0 = (*(int*)((char*)a0 + 0x5B0) & -9) | 4;
    *(int*)((char*)a0 + 0x5B0) = v0;
    if (*(int*)((char*)a0 + 0x650) != 0) {
        cDamageUnit_SetDamageCollActive(*(cDamageUnit **)((char*)a0 + 0x650), 0);
    }
    cCollisionScroll_SetCollEnableByName(&D_005CAE50, ((cOmBase *)a0)->modelHandle, 0);
    ClearStateAndFlag_1C7E08(a0);
}

/* clone */





__attribute__((section(".text.func_0018DCE0")))
void func_0018DCE0(void *a0, void *a1) {
    int v1;
    *(int **)((char *)a0 + 0x214) = &D_00423AB8;
    v1 = *(int *)((char *)a0 + 0x650);
    if (v1 != 0) {
        ClearAndResetFields_1FE278(&D_00574380, (void *)v1);
        *(int *)((char *)a0 + 0x650) = 0;
    }
    func_001C7DE0(a0, a1);
}

/* clone */


__attribute__((section(".text.func_0018E050")))
void func_0018E050(cGameObj *a0) {
    int v1;
    v1 = cOmBase_checkDamage((cOmBase *)a0, *(struct cDamageTake **)((char*)a0 + 0x650));
    if (v1 == 1) {
        if (a0->hp <= 0) {
            int v3 = *(int *)((char*)a0 + 0x5B0);
            *(char *)((char*)a0 + 0x2F4) = 2;
            *(char *)((char*)a0 + 0x2F5) = 0;
            *(char *)((char*)a0 + 0x2F6) = 0;
            *(char *)((char*)a0 + 0x2F7) = 0;
            *(int *)((char*)a0 + 0x5B0) = v3 | 1;
        } else {
            *(char *)((char*)a0 + 0x2F4) = (char)v1;
            *(char *)((char*)a0 + 0x2F5) = 0;
            *(char *)((char*)a0 + 0x2F6) = 0;
            *(char *)((char*)a0 + 0x2F7) = 0;
        }
    }
}
