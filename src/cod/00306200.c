/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/player.h"
#include "godhand/objFactory.h"
#include "godhand/heapArena.h"
#include "godhand/effectPos.h"

extern unsigned char D_003C3CFC;
extern void func_0030ECF8(int a0);
extern void Slots_runHandlerForAll(int a0, int a1);
extern void ForEachSlotRunHandler(int a0, int a1);

__attribute__((section(".text._MemoryAlloc")))
void *_MemoryAlloc(unsigned int size, unsigned int align, cHeap *heap) {
    if (D_003C3CFC == 0) {
        func_0030ECF8(0);
    }
    return cHeap_allocFirstFit(heap, size, align);
}

__attribute__((section(".text.KillEffect")))
void KillEffect(const void *owner, int a1, int a2) {
    int a0 = (int)owner;    /* the two handlers still take it as an int */

    if (a0 == 0 && a1 == -1) {
        return;
    }
    switch (a2) {
    case 0:
        Slots_runHandlerForAll(a0, a1);
        break;
    case 1:
        ForEachSlotRunHandler(a0, a1);
        break;
    case 2:
        ForEachSlotRunHandler(a0, a1);
        Slots_runHandlerForAll(a0, a1);
        break;
    }
}

__attribute__((section(".text.CreateObj")))
cGameObj *CreateObj(int kind, int dataId)
{
    return func_0030FB20(kind, func_0030FAC8(kind, dataId));
}
