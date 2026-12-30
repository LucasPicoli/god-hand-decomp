/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/CustomIDWork.h"
#include "godhand/cMessCommon.h"
#include "godhand/globals.h"
#include "godhand/drawQueue.h"
#include "godhand/texBank.h"

extern int D_00568288;
extern void cActionButton_set(int *a0, int a1, int a2, int a3, int t0, int t1, int t2);
extern int cModel_getMeshPtr(int a0, int a1);

__attribute__((section(".text.cSnd_GetBgmData")))
int cSnd_GetBgmData(int a0, int a1) {
    int v0 = *(int*)((char*)a0 + 0x40);
    int t = a1 * 0x44;
    return v0 + t;
}

/* Size in 16-bit codes of the code at the stream head: 1 for a printable
 * code, the low nibble for a control code. */
__attribute__((section(".text.cMessCommon_getCodeSize")))
int cMessCommon_getCodeSize(unsigned int code) {
    code = code & 0xFFFF;
    if (code >> 15) {
        return code & 0xF;
    }
    return 1;
}

__attribute__((section(".text.func_002FBE28")))
void func_002FBE28(int a0) {
    *(int **)((char*)a0 + 0xF0) = &D_0044FAD0;
    func_002FBDD8(a0);
}

__attribute__((section(".text.func_00151368")))
long func_00151368(char *a0, int a1) {
    int v0 = D_007476B0 & 0x1;
    a0 = a0 + 0x3DC88;
    a0 = a0 + ((v0 << 3) + (a1 << 4));
    /* cast: a0 is now the address of a 64-bit TEX0 value */
    return *(long*)a0;
}

__attribute__((section(".text.func_002DB7A8")))
void func_002DB7A8(void) {
    cActionButton_set(&D_00568288, 0xB, 0x14, 0x11, 0, 0, 0);
}

/* Blends the colour back and forth between `from` and `to` over `frames` frames (0 counts
 * as 1); nothing when no object is attached. */
__attribute__((section(".text.CustomIDWork_SetColorAnimSin")))
void CustomIDWork_SetColorAnimSin(CustomIDWork *self, COL from, COL to, unsigned short frames) {
    if (self->obj != 0) {
        self->colorFrom = from;
        self->colorFlags = CIDW_ANIM_ON | CIDW_ANIM_SINE;
        self->colorTo = to;
        self->colorTotal = frames;
        if (frames == 0) {
            self->colorTotal = 1;
        }
        self->colorCount = 0;
    }
}

__attribute__((section(".text.func_001E8E48")))
int func_001E8E48(int a0, int a1) {
    int p = *(int*)a0;
    if (p != 0) {
        return 0;
    }
    a0 = *(int*)((char*)p + 0xF0);
    if (a1 != a0) {
        *(float*)((char*)a1 + 0x0) = *(float*)((char*)a0 + 0x0);
        *(float*)((char*)a1 + 0x4) = *(float*)((char*)a0 + 0x4);
        *(float*)((char*)a1 + 0x8) = *(float*)((char*)a0 + 0x8);
    }
    return 1;
}

__attribute__((section(".text.func_001BFB28")))
int func_001BFB28(int a0){
    int *v0;
    int *v1;
    v0 = (int *)cModel_getMeshPtr(a0, 0);
    *(int *)((char *)v0 + 0x380) = *(int *)((char *)v0 + 0x380) & 0xFFFFFFFE;
    v1 = *(int **)((char *)a0 + 0x600);
    if (v1 != 0) {
        *v1 = *v1 | 1;
    }
    return 1;
}

__attribute__((section(".text.cCollisionSolidManage_ReleaseUnit")))
void cCollisionSolidManage_ReleaseUnit(cCollisionSolidManage *self, struct cGameObj *owner){
    cCollisionSolidManageUnit *node;
    cCollisionSolidManageUnit *prev;
    cCollisionSolidManageUnit *head;
    cCollisionSolidManageUnit *next;

    prev = 0;
    if (owner == 0) {
        return;
    }
    head = self->first;
    node = head;
    while (node != 0) {
        if (node->owner == owner) {
            break;
        }
        prev = node;
        node = node->next;
    }
    if (node == 0) {
        return;
    }
    next = node->next;
    if (node != head) {
        prev->next = next;
    } else {
        self->first = next;
    }
    cCollisionSolidManageUnit_clear(node);
    if (node != 0) {
        cCollisionSolidManageUnit__dtor(node, 3);
    }
    self->unitNum = self->unitNum - 1;
}
