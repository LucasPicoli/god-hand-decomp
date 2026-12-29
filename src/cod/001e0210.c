/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/globals.h"
#include "godhand/Slot1.h"
#include "godhand/SlotUi.h"

extern int D_00747A2C;
extern void Slot2_blinkMarkTick(int a0);
extern void Slot2_blinkMarksAt4A2(int a0);
extern void Slot2_blinkMarks(int a0);
extern void Slot2_blinkMarksAt4A6(int a0);
extern void Slot2_updateMarkAt4A8(int a0);
extern void func_001E4010(int a0);
extern void Slot2_stepMarkSelector(int a0);
extern void Slot2_updateMarkAt4C0(int a0);
extern void func_001E4610(int a0);
extern void func_001E79E8(int a0);
extern void func_001E7EA0(int a0);
extern void CustomIDWork_SetNumber(int a0, int a1);

__attribute__((section(".text.func_001E0210")))
void func_001E0210(Slot1 *self)
{
    int a0 = (int)self;    /* the body works on the address */
    int v;
    int i = *(int *)(a0 + 0x4);
    short off = *(short *)(D_003BE0B0 + i * 8);
    void (*fn)() = *(void (**)())(D_003BE0B0 + i * 8 + 4);
    fn(a0 + off);
    Slot2_blinkMarkTick(a0);
    Slot2_blinkMarksAt4A2(a0);
    Slot2_blinkMarks(a0);
    Slot2_blinkMarksAt4A6(a0);
    Slot2_updateMarkAt4A8(a0);
    func_001E4010(a0);
    Slot2_stepMarkSelector(a0);
    Slot2_updateMarkAt4C0(a0);
    func_001E4610(a0);
    func_001E79E8(a0 + 0x370);
    func_001E7EA0(a0 + 0x58);
    func_001E7EA0(a0 + 0x160);
    func_001E7EA0(a0 + 0x268);
    v = cCoreSave_getGold(&D_00569B70);
    CustomIDWork_SetNumber(a0 + 0x520, v);
    func_001E73C0(&self->ui);
    func_001E7440((char *)&self->ui);  /* it is defined on char * */
    if (D_00747A2C & 0x200)
        func_001E33B0(self);
}
