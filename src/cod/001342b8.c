/* sn-2.95.3-136 matched TU. */
#include "godhand/cCockAlert.h"
#include "godhand/globals.h"
#include "godhand/cIDBase.h"
#include "godhand/cCockMess.h"
#include "godhand/cCockEmBar.h"
#include "godhand/cCockPrintData.h"

extern unsigned char D_0044BAB0[];
extern void __builtin_delete(void *a);
extern int D_00747A80;
extern int cGameObj_isClip();
extern void func_0031EEC8(void *a, void *b);
extern void SetField_0_4_8_31EEA8(void *a, void *b, void *c);

__attribute__((section(".text.func_002BAE68")))
void func_002BAE68(void *a0, int a1) {
    *(unsigned char **)((char *)a0 + 0x18) = D_0044BAB0;
    if (a1 & 1) {
        __builtin_delete(a0);
    }
}

__attribute__((section(".text.func_002D9F30")))
void func_002D9F30(void *a0, int a1) {
    *(unsigned char **)((char *)a0 + 0x0) = D_0044D3C0;
    if (a1 & 1) {
        __builtin_delete(a0);
    }
}

/* Load the display (id resource 1, item 0x11), then set messNo to COCKMESS_MESS_NONE. */
__attribute__((section(".text.func_0013F118")))
void func_0013F118(cCockMess *self) {
    cIDBase_initialize(&self->base, 1, 0x11);
    self->messNo = COCKMESS_MESS_NONE;
}

/* Load both displays from id resource 1: the main one (item 0x13) and base2 (0x18). */
__attribute__((section(".text.func_00143558")))
void func_00143558(cCockPrintData *self) {
    cIDBase_initialize(&self->base, 1, 0x13);
    cIDBase_initialize(&self->base2, 1, 0x18);
}

__attribute__((section(".text.func_001B80C0")))
int func_001B80C0(void *a0) {
    if (D_00747A80 & 0x20000000) {
        return 1;
    }
    return cGameObj_isClip(a0) != 0;
}

/* Load the five displays from id resource 1 (items 6, 7, 8, 0x1B, 0x1C). */
__attribute__((section(".text.func_0013D048")))
void func_0013D048(cCockEmBar *self) {
    cIDBase_initialize(&self->base, 1, 6);
    cIDBase_initialize(&self->part[2].base, 1, 7);
    cIDBase_initialize(&self->part[3].base, 1, 8);
    cIDBase_initialize(&self->part[0].base, 1, 0x1B);
    cIDBase_initialize(&self->part[1].base, 1, 0x1C);
}

__attribute__((section(".text.func_0013C220")))
void func_0013C220(cCockAlert *self) {
    unsigned short i;
    self->unk90 = 0;
    cIDBase_initialize(&self->base, 1, 0xA);
    i = 0;
    do {
        self->ent[i] = cIDBase_getIDWork(&self->base, i);
        i = i + 1;
    } while (i < COCKALERT_ENT_NUM);
}

__attribute__((section(".text.func_001342B8")))
int *func_001342B8(void) {
    if (D_00785548 == 0) {
        if (D_00460D10 == 0) {
            func_0031EEC8(&D_00460D10, &D_0041D830);
        }
        SetField_0_4_8_31EEA8(&D_00785548, &D_0041D848, &D_00460D10);
    }
    return &D_00785548;
}
