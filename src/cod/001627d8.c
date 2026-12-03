/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cIDManager.h"
#include "godhand/DispMgr.h"
#include "godhand/cIDObj.h"
#include "godhand/globals.h"

extern void cIDBase_initialize();
extern void cIDBase_restartAnim();
extern int cIDBase_setPackedMessData();
extern void func_00162B18();
extern void func_00162C98();
extern void func_001630E8();
extern int D_00747A24;

/* cSubScrMap, retail's name (its type-info function func_00164E88 registers
 * "10cSubScrMap"): a display (ID set 7) with its 0x1C entries cached at 0x80;
 * the fields past them are read at offsets. */
typedef struct cSubScrMap {
    cIDObj obj;
    char unk74[0x80 - sizeof(cIDObj)];
    cIDBaseEnt *ent[0x1C];
} cSubScrMap;

__attribute__((section(".text.func_001627D8")))
void func_001627D8(cSubScrMap *a0) {
    char *s1 = (char *)a0;
    cIDBaseEnt **p;
    int i;
    unsigned long t;

    Obj0000_Set_Fields_68_6C_From_D_007474A0_1615D0(&a0->obj);
    *(short *)(s1 + 0x134) = 0;
    *(short *)(s1 + 0x136) = 0;
    if (func_00161500(&a0->obj, D_0041F430) != 0) {
        cIDManager_setIDData(*D_003C2384, 7, a0->obj.resHandle);
        cIDBase_initialize(s1, 7, 0);
        cIDBase_restartAnim(s1);
        cIDBase_setPackedMessData(s1, 7, 1);
        a0->obj.result = 3;
    }
    p = a0->ent;
    for (i = 0; i < 0x1C; i++) {
        p[i] = cIDBase_getIDWork(&a0->obj.base, i);
    }
    for (i = 1; i < 9; i++) {
        int k = i + 8;
        int m = k * 4;
        int *r = (int *)((int)p + m);
        int q = *r;
        *(int *)(q + 0x2C) |= 0x8000000;
        if (cCoreSave_ckClearStage(&D_00569B70, (unsigned short)i) == 0) {
            continue;
        }
        switch (i) {
        case 1:
            *(int *)(*(int *)(s1 + 0x84) + 0x2C) &= 0xF7FFFFFF;
            *(int *)(*(int *)(s1 + 0xA4) + 0x2C) &= 0xF7FFFFFF;
            break;
        case 2:
            *(int *)(*(int *)(s1 + 0x88) + 0x2C) &= 0xF7FFFFFF;
            *(int *)(*(int *)(s1 + 0xA8) + 0x2C) &= 0xF7FFFFFF;
            break;
        case 3:
            *(int *)(*(int *)(s1 + 0x8C) + 0x2C) &= 0xF7FFFFFF;
            *(int *)(*(int *)(s1 + 0xAC) + 0x2C) &= 0xF7FFFFFF;
            break;
        case 4:
            *(int *)(*(int *)(s1 + 0x90) + 0x2C) &= 0xF7FFFFFF;
            *(int *)(*(int *)(s1 + 0xB0) + 0x2C) &= 0xF7FFFFFF;
            break;
        case 5:
            *(int *)(*(int *)(s1 + 0x94) + 0x2C) &= 0xF7FFFFFF;
            *(int *)(*(int *)(s1 + 0xB4) + 0x2C) &= 0xF7FFFFFF;
            *(int *)(*(int *)(s1 + 0x98) + 0x2C) &= 0xF7FFFFFF;
            break;
        case 6:
            *(int *)(*(int *)(s1 + 0x9C) + 0x2C) &= 0xF7FFFFFF;
            *(int *)(*(int *)(s1 + 0xB8) + 0x2C) &= 0xF7FFFFFF;
            break;
        case 7:
            *(int *)(*(int *)(s1 + 0xA0) + 0x2C) &= 0xF7FFFFFF;
            *(int *)(*(int *)(s1 + 0xBC) + 0x2C) &= 0xF7FFFFFF;
            break;
        case 8:
            *(int *)(*(int *)(s1 + 0xC0) + 0x2C) &= 0xF7FFFFFF;
            break;
        }
    }
    switch (a0->obj.sel) {
    case 0:
        *(short *)(s1 + 0x130) = 0;
        func_00162B18(s1);
        break;
    case 1:
        *(short *)(s1 + 0x130) = 0;
        func_00162C98(s1);
        break;
    case 2:
        t = D_00747A24;
        if (((t >> 6) & 1) == 1) {
            *(short *)(s1 + 0x130) = 1;
            cCockPlBar_initData(&Cockpit->plBar);
        } else {
            *(short *)(s1 + 0x130) = 0;
        }
        func_001630E8(s1);
        break;
    case 3:
        t = D_00747A24;
        if (((t >> 6) & 1) == 1) {
            *(short *)(s1 + 0x130) = 1;
            cCockPlBar_initData(&Cockpit->plBar);
        } else {
            *(short *)(s1 + 0x130) = 0;
        }
        func_001630E8(s1);
        break;
    }
}
