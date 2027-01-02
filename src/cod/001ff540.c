/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/cDoor.h"
#include "godhand/globals.h"
#include "godhand/gameWork.h"
#include "godhand/heapArena.h"
#include "godhand/pathTable.h"


__attribute__((section(".text.IsSlotArrayValid_1FF540")))
int IsSlotArrayValid_1FF540(int *a0) {
    int *p;
    int i;
    p = a0 + 9;
    for (i = 0; i < 10; i++) {
        if (cSnd_SeIsLoaded(&D_005FEE00, p[0]) == 0) return 0;
        p++;
    }
    return 1;
}

__attribute__((section(".text.ClearSlotArray_1FF5B8")))
void ClearSlotArray_1FF5B8(int *a0) {
    int *p;
    int i;
    p = a0 + 9;
    for (i = 9; i >= 0; i--) {
        if (p[0] >= 0) {
            a0[2] |= 4;
            cSnd_CheckSeEnd(&D_005FEE00, p[0]);
            p[0] = -1;
        }
        p++;
    }
}

__attribute__((section(".text.InitSlotTable_1FF800")))
int *InitSlotTable_1FF800(int *a0) {
    a0[3] = 0xC00;
    a0[0] = 0;
    a0[2] = 0;
    a0[4] = 0;
    a0[5] = 0;
    func_003A52F0(&D_00580D80, 0, 0x3000);
    return a0;
}

__attribute__((section(".text.AllocSlotEntry_1FFC60")))
char *AllocSlotEntry_1FFC60(PathTable *self, char *name) {
    int s1 = func_00323618((int)name, 0); /* the address as a word */
    int s0 = func_003243C8(s1);
    void *s2 = _MemoryAlloc(s0 << 11, 0x40, &D_00754200);
    func_00323E80(s1, s0, s2);
    while (func_003244C8(s1) != 3) {
        sceGsSyncV(0);
    }
    return s2;
}

__attribute__((section(".text.LoadEntryByValue_1FFD00")))
int LoadEntryByValue_1FFD00(int a0, int a1, int a2) {
    int sp0;
    int v0;
    int s0;
    v0 = FindEntryValue_1FF9C0(&D_00580D40, a1, &sp0, 0);
    if (v0 < 0)
        return v0;
    s0 = func_00323918(0, v0);
    func_00323E80(s0, sp0, a2);
    while (func_003244C8(s0) != 3) {
        sceGsSyncV(0);
    }
    return ADXF_Close(s0);
}

__attribute__((section(".text.SetColorRgba_1FFE60")))
void SetColorRgba_1FFE60(int a0, int a1, int a2, int a3, int t0) {
    if (cDoor_getJumpData(a0, a1 & 0xFF, a2 & 0xFF, a3 & 0xFF, 0, t0 & 0xFF) == 1)
        cDoor_setDoorJump(a0);
}

__attribute__((section(".text.InitSlotParams_200658")))
void InitSlotParams_200658(cDoor *self) {
    func_003A52F0(&GAMEWORK_AT(flags5D8), 0, 8);
    GAMEWORK_AT(flags5E0) = GAMEWORK_AT(flags5E0) & ~0x100000;
    *(float*)((char*)Getplayer() + 0x54C) = 30.0f;
}
