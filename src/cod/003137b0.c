#include "godhand/heapArena.h"
#include "godhand/criStm.h"
#include "godhand/objFactory.h"
#include "godhand/objCtor.h"
#include "godhand/cObj21C0.h"

__attribute__((section(".text.ForwardInitVtable214Buffer_3137B0")))
void *ForwardInitVtable214Buffer_3137B0(void)
{
    void *p;
    if (D_00747A34 & 0x100000)
        return 0;
    p = _MemoryAlloc(0x15B0, 0x10, &D_00754220);
    if (p == 0)
        return 0;
    func_003A52F0(p, 0, 0x15B0);
    return Init_Vtable214_TypeName4AC_279CE8(p);
}

__attribute__((section(".text.ForwardInitBuffer_313820")))
void *ForwardInitBuffer_313820(void)
{
    void *p;
    if (D_00747A34 & 0x100000)
        return 0;
    p = _MemoryAlloc(0x1610, 0x10, &D_00754220);
    if (p == 0)
        return 0;
    func_003A52F0(p, 0, 0x1610);
    return EnemyBase_constructAimQuad5(p);
}

__attribute__((section(".text.ForwardInitBuffer_313890")))
void *ForwardInitBuffer_313890(void)
{
    void *p;
    if (D_00747A34 & 0x100000)
        return 0;
    p = _MemoryAlloc(0x1600, 0x10, &D_00754220);
    if (p == 0)
        return 0;
    func_003A52F0(p, 0, 0x1600);
    return EnemyBase_constructAimQuad(p);
}

__attribute__((section(".text.ForwardInitObj28B0Buffer_313900")))
void *ForwardInitObj28B0Buffer_313900(void) {
    void *s0;
    if (!(D_00747A34 & 0x100000)) {
        s0 = _MemoryAlloc(0x1660, 0x10, &D_00754220);
        if (s0 != 0) {
            func_003A52F0(s0, 0, 0x1660);
            return cEma6_construct(s0);
        }
    }
    return 0;
}

__attribute__((section(".text.ForwardSetupBuffer_28E018_313970")))
void *ForwardSetupBuffer_28E018_313970(void) {
    void *s0;
    if (!(D_00747A34 & 0x100000)) {
        s0 = _MemoryAlloc(0x1560, 0x10, &D_00754220);
        if (s0 != 0) {
            func_003A52F0(s0, 0, 0x1560);
            return cEm00_construct_ad(s0);
        }
    }
    return 0;
}

__attribute__((section(".text.ForwardInitBuffer_313A60")))
void *ForwardInitBuffer_313A60(void) {
    void *s0;
    if (!(D_00747A34 & 0x10000)) {
        s0 = _MemoryAlloc(0x8F0, 0x10, &D_00754C10);
        if (s0 != 0) {
            func_003A52F0(s0, 0, 0x8F0);
            return func_00186738(s0);
        }
    }
    return 0;
}
