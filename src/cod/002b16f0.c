/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"

/* sn-2.95.3-136 matched TU. */

extern void CornerPanel_initState0(void *a0);
extern void func_002B17F8(void *a0);
extern void Panel_resetToStartPose(void *a0);
extern void CornerPanel_setPointsState4(void *a0);
extern void CornerPanel_setPointsState5(void *a0);

__attribute__((section(".text.func_002B16F0")))
void func_002B16F0(void *a0)
{
    char *p = (char *)a0;
    char *g = (char *)&D_00747A2C;

    {
        unsigned long f = *(int *)(g + 4);
        unsigned long b = (f >> 1) & 1;
        if (b) {
            return;
        }
    }
    if ((*(int *)(g + 0x58) & 0x8000000) != 0) {
        return;
    }
    switch (*(unsigned char *)(p + 0xA4)) {
    case 0:
        CornerPanel_initState0(p);
        break;
    case 2:
        func_002B17F8(p);
        break;
    case 3:
        Panel_resetToStartPose(p);
        break;
    case 4:
        CornerPanel_setPointsState4(p);
        break;
    case 5:
        CornerPanel_setPointsState5(p);
        break;
    default:
        break;
    }
}
