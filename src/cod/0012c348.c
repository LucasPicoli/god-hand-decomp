/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/gameWork.h"
#include "godhand/padWork.h"

extern void classPAD_WORK_Pad_act_set(char *o, unsigned int v, unsigned int w);

__attribute__((section(".text.func_0012C348")))
void func_0012C348(void *a0, unsigned int a1) {
    if (D_00747A2C.unk00 & 0x8000000) {
        return;
    }
    switch (a1) {
    case 0:
    default:
        /* (char *): D_005E8140 is an unsigned char array here */
        classPAD_WORK_Pad_act_set((char *)D_005E8140, 0x3FF0000, 0x40000 << D_00747A04);
        break;
    case 1:
        /* (char *): D_005E8140 is an unsigned char array here */
        classPAD_WORK_Pad_act_set((char *)D_005E8140, 0x3FF0000, 0x60000 << D_00747A04);
        break;
    case 2:
        /* (char *): D_005E8140 is an unsigned char array here */
        classPAD_WORK_Pad_act_set((char *)D_005E8140, 0x3FF0000, 0xA0000 << D_00747A04);
        break;
    case 3:
        /* (char *): D_005E8140 is an unsigned char array here */
        classPAD_WORK_Pad_act_set((char *)D_005E8140, 0x3FF0000, 0xE0000 << D_00747A04);
        break;
    case 4:
        /* (char *): D_005E8140 is an unsigned char array here */
        classPAD_WORK_Pad_act_set((char *)D_005E8140, 0x3280000, 0x20000 << D_00747A04);
        break;
    }
}
