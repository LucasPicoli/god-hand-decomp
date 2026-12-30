/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/globals.h"
#include "godhand/stageSet.h"
#include "godhand/cIDBase.h"
#include "godhand/drawQueue.h"
#include "godhand/cObj21C0.h"

extern void func_00155AE8(int pkt, int id, int buf);
extern char D_0041DCC8[];
extern void __builtin_delete(void);

__attribute__((section(".text.ForwardIfStateActive_147460")))
void ForwardIfStateActive_147460(char *a0) {
    char v1;
    if (*(int *)(a0 + 0xB0) == 0) return;
    v1 = a0[0xB8];
    if (v1 >= 5) return;
    if (v1 <= 0) return;
    cIDBase_trans((cIDBaseObj *)a0);
}

__attribute__((section(".text.InitPtrField80AndForward_1474A0")))
void InitPtrField80AndForward_1474A0(void *a0, int a1) {
    *(char **)((char *)a0 + 0x80) = D_0041DCC8;
    if (a1 & 1) {
        __builtin_delete();
    }
}

__attribute__((section(".text.Forward155AE8_148F00")))
void Forward155AE8_148F00(int a0, int a1) {
    func_00155AE8(a0, a1, D_007476B0 & 1);
}

__attribute__((section(".text.Forward149378_1492C8")))
int Forward149378_1492C8(void) {
    return EntList_destroy(D_00466448);
}

__attribute__((section(".text.Forward149400_1492E8")))
int Forward149400_1492E8(int a0) {
    return func_00149400(D_00466448, a0);
}

__attribute__((section(".text.GetActiveState_149310")))
struct cModelNode *GetActiveState_149310(void) {
    if (D_00747A34 & 0x40000) {
        return 0;
    }
    /* the cast: globals.h declares the pool as char[] */
    return EntPool_allocClear((struct HeapList *)D_00466448);
}
