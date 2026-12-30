#include "godhand/heapArena.h"
#include "godhand/criStm.h"
#include "godhand/objFactory.h"
#include "godhand/objCtor.h"
#include "godhand/cObj21C0.h"

__attribute__((section(".text.AllocAndInit8E0_3173B0")))
void *AllocAndInit8E0_3173B0(void){
    void *s0;
    if (D_00747A34 & 0x10000) return 0;
    s0 = _MemoryAlloc(0x8E0, 0x10, &D_00754C10);
    if (s0 == 0) return 0;
    func_003A52F0(s0, 0, 0x8E0);
    return func_0017AAD8(s0);
}

__attribute__((section(".text.AllocAndInit1DB0_317420")))
void *AllocAndInit1DB0_317420(void){
    void *s0;
    if (D_00747A34 & 0x10000) return 0;
    s0 = _MemoryAlloc(0x1DB0, 0x10, &D_00754C10);
    if (s0 == 0) return 0;
    func_003A52F0(s0, 0, 0x1DB0);
    return func_0017B870(s0);
}

__attribute__((section(".text.Setup_0x780_17C4A8_317490")))
void *Setup_0x780_17C4A8_317490(void){
    void *s0;
    if (D_00747A34 & 0x10000) return 0;
    s0 = _MemoryAlloc(0x780, 0x10, &D_00754C10);
    if (s0 == 0) return 0;
    func_003A52F0(s0, 0, 0x780);
    return func_0017C4A8(s0);
}

__attribute__((section(".text.AllocAndInit8A0_317500")))
void *AllocAndInit8A0_317500(void){
    void *s0;
    if (D_00747A34 & 0x10000) return 0;
    s0 = _MemoryAlloc(0x8A0, 0x10, &D_00754C10);
    if (s0 == 0) return 0;
    func_003A52F0(s0, 0, 0x8A0);
    return func_0017C620(s0);
}

__attribute__((section(".text.AllocAndInit6B0_317570")))
void *AllocAndInit6B0_317570(void){
    void *s0;
    if (D_00747A34 & 0x10000) return 0;
    s0 = _MemoryAlloc(0x6B0, 0x10, &D_00754C10);
    if (s0 == 0) return 0;
    func_003A52F0(s0, 0, 0x6B0);
    return func_0017D3D8(s0);
}

__attribute__((section(".text.AllocAndInit680_3175E0")))
void *AllocAndInit680_3175E0(void){
    void *s0;
    if (D_00747A34 & 0x10000) return 0;
    s0 = _MemoryAlloc(0x680, 0x10, &D_00754C10);
    if (s0 == 0) return 0;
    func_003A52F0(s0, 0, 0x680);
    return func_0017D5D0(s0);
}

__attribute__((section(".text.AllocInitObj17E0F8_317650")))
void *AllocInitObj17E0F8_317650(void){
    void *s0;
    if (D_00747A34 & 0x10000) return 0;
    s0 = _MemoryAlloc(0x780, 0x10, &D_00754C10);
    if (s0 == 0) return 0;
    func_003A52F0(s0, 0, 0x780);
    return func_0017E0F8(s0);
}

__attribute__((section(".text.AllocInitObj17E828_3176C0")))
void *AllocInitObj17E828_3176C0(void){
    void *s0;
    if (D_00747A34 & 0x10000) return 0;
    s0 = _MemoryAlloc(0x6B0, 0x10, &D_00754C10);
    if (s0 == 0) return 0;
    func_003A52F0(s0, 0, 0x6B0);
    return func_0017E828(s0);
}

__attribute__((section(".text.AllocInitObj17EA98_317730")))
void *AllocInitObj17EA98_317730(void){
    void *s0;
    if (D_00747A34 & 0x10000) return 0;
    s0 = _MemoryAlloc(0x780, 0x10, &D_00754C10);
    if (s0 == 0) return 0;
    func_003A52F0(s0, 0, 0x780);
    return func_0017EA98(s0);
}

__attribute__((section(".text.AllocInitObj17EC08_3177A0")))
void *AllocInitObj17EC08_3177A0(void){
    void *s0;
    if (D_00747A34 & 0x10000) return 0;
    s0 = _MemoryAlloc(0x600, 0x10, &D_00754C10);
    if (s0 == 0) return 0;
    func_003A52F0(s0, 0, 0x600);
    return func_0017EC08(s0);
}
