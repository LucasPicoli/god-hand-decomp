/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/cIDBaseScreen.h"
#include "godhand/cObjBase.h"
#include "godhand/globals.h"
#include "godhand/cCollisionScroll.h"

extern void cActionButtonUnit_setOk(int x);

__attribute__((section(".text.GetNextAnimIndex_1451E0")))
short GetNextAnimIndex_1451E0(cIDBaseScreen *self) {
    int idx;
    int bound;
    if (self->phase == 3 && self->step == 0) {
        idx = self->cur + 1;
        bound = self->listNum;
        if (idx >= bound) {
            return self->item[0];
        }
        return self->item[idx];
    }
    if (self->phase != 0) {
        return -1;
    }
    return -2;
}

__attribute__((section(".text.InitVtableAndForwardSetup_100508")))
void InitVtableAndForwardSetup_100508(void *a0, int flags) {
    *(char**)((char*)a0+0x214) = D_0041B6A0;
    cObjBase__dtor(a0, flags);
}

__attribute__((section(".text.Forward100FB8_101E98")))
int Forward100FB8_101E98(void) {
    return func_00100FB8(1, 0xFFFF);
}

__attribute__((section(".text.InitAltVtableAndSetup_102128")))
void InitAltVtableAndSetup_102128(void *a0, int flags) {
    *(char**)((char*)a0+0x214) = D_0041B730;
    cPlBase__dtor(a0, flags);
}

__attribute__((section(".text.FreeFieldObject_1267F8")))
void FreeFieldObject_1267F8(char *a0) {
    if (*(int*)(a0 + 0x165C)) {
        cActionButtonUnit_setOk(*(int*)(a0 + 0x165C));
    }
}

__attribute__((section(".text.InitZeroAndSetup_12E800")))
void InitZeroAndSetup_12E800(cCollisionScroll *self) {
    self->data = 0;
    self->layers = 0;
    self->groups = 0;
    self->verts = 0;
    self->normals = 0;
    self->entries = 0;
    self->cells = 0;
    self->index = 0;
    self->keys = 0;
    ClearLinkedNodeList_12ECF0(self);
}
