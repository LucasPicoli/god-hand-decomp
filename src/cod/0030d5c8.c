/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/globals.h"
#include "godhand/player.h"
#include "godhand/heapArena.h"
#include "godhand/cDvd.h"
#include "godhand/cTaskManager.h"
#include "godhand/cTaskWork.h"
#include "godhand/gameWork.h"

extern void FileNameFromObjId(char *buf, int id);

/* sn-2.95.3-136 matched TU. */

__attribute__((section(".text.func_0030D5C8")))
void func_0030D5C8(void) {
    char buf[16];
    int h;
    int v;
    int i;
    PinnedEnt *p;

    {
        int a = D_00747A24;
        a |= GAMEWORK_RESET_HOLD;
        D_00747A24 = a;
        if ((a & 0x40000) == 0) {
            cSnd_LoadStartupBanks(&D_005FEE00);
        }
    }
    {
        int b = D_00747A24;
        D_00747A24 = b & 0xFFFBFFFF;
        h = 0;
        if ((b & 0x2000) == 0) {
        /* (void **): ReadAlloc's out-parameter is void ** (retail PPv); the destinations are
         * GameWork's effData (0x550) and word 0x5A4, reached from flags (D_00747A24, 0x584) */
        h = cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[1],
                           (void **)((char *)&D_00747A24 - 0x34), &D_00754200, 0, 0, 0, 0);
        cDvd_CheckWaitFrame(&D_00583F20, h);
        cDvd_CheckWaitFrame(&D_00583F20, h);
        h = cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[10],
                           (void **)((char *)&D_00747A24 + 0x20), &D_00754200, h, 0, 0, 0);
        }
    }
    {
        int c = D_00747A24;
        c |= 0x2000;
        D_00747A24 = c;
        if ((c & 0x400) == 0) {
        p = D_003C3CC4;
        i = 0;
        if (p->kind != 0xFFFF) {
            do {
                cDvd_CheckWaitFrame(&D_00583F20, h);
                i++;
                FileNameFromObjId(buf, p->kind);
                h = cDvd_ReadAlloc(&D_00583F20, buf, &D_00752C38[p->idx],
                                   &D_00754200, h, 0, 0, 0);
                p = D_003C3CC4 + i;
            } while (p->kind != 0xFFFF);
        }
        cDvd_CheckWaitFrame(&D_00583F20, h);
        }
    }
    if ((D_00747A24 & 0x10000) == 0) {
        D_00752C38[0] = _MemoryAlloc(0x1E6800, 0x40, &D_00754200);
        D_00752C38[1] = _MemoryAlloc(0x19800, 0x40, &D_00754200);
        switch (cCoreSave_getCostumeNo(&D_00569B70)) {
        case 0:
        default:
            func_0030D8E0(0x100);
            break;
        case 1:
            func_0030D8E0(0x102);
            break;
        case 2:
            func_0030D8E0(0x105);
            break;
        case 3:
            func_0030D8E0(0x10F);
            break;
        case 4:
            func_0030D8E0(0x107);
            break;
        case 5:
            func_0030D8E0(0x110);
            break;
        case 6:
            func_0030D8E0(0x10E);
            break;
        case 7:
            func_0030D8E0(0x111);
            break;
        }
    }
    v = D_00747A24;
    v |= 0x10400;
    v &= ~GAMEWORK_RESET_HOLD;
    D_00747A24 = v;
    cTaskWork_exit(D_00752C00.cur);
}
