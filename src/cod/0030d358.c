/* sn-2.95.3-136 matched TU. */
#include "godhand/heapArena.h"
#include "godhand/gameWork.h"
#include "godhand/cSnd.h"
#include "godhand/cDvd.h"
#include "godhand/cTaskWork.h"
#include "godhand/cIDManager.h"
#include "godhand/globals.h"
#include "godhand/cTaskManager.h"
#include "godhand/cMessDrawFontCode.h"

struct FontWork;
struct MenuObj;

extern void func_002A4970(struct FontWork *font);
extern void cMenu_loadDataTables(struct MenuObj *self);
extern void cMc_taskBody(void);
extern void func_002A5998(void);
extern void func_0030D5C8(void);

/* For the two fields passed by address. Written out as &D_007474A0.<field>, sysData alone makes
 * the function 156 for 155 instructions, langData alone 147; a local pointer for both, 147. */
static __inline__ GameWork *game(void)
{
    return &D_007474A0;
}

/* Boot step: set flags 0x44000 (0x30D378) and load sound banks 0 and 3 and the first BGM
 * (0x30D3A8). Read the system data file (0x30D3D8), wait for it, then read the data file for
 * language (0x30D4C0) and wait again; a language outside 0 to 6 reads nothing (0x30D3F8) and the
 * second wait is on the system file's handle again. Set up the font (0x30D4E4) and the menu
 * tables (0x30D4F0), point *D_003C2384 at the system's id manager (0x30D510), initialise it
 * from the language file's "IDD" entry (0x30D514, 0x30D520) and set flag 0x80000 (0x30D53C).
 * Start cMc_taskBody (0x30D550), or func_002A5998 and func_0030D5C8 when flags598 is negative
 * (0x30D538), and end this task (0x30D598). */
__attribute__((section(".text.func_0030D358")))
void func_0030D358(void)
{
    int handle;

    /* A plain D_007474A0.flags is 148 for 155 instructions, D_00747A24 149. */
    GAMEWORK_AT(flags) |= 0x44000;
    cSnd_LoadStartupBanks(&D_005FEE00);
    handle = cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[2], &game()->sysData, &D_00754200, 0, 0, 0, 0);
    cDvd_CheckWaitFrame(&D_00583F20, handle);
    /* Retail takes names 7, 6, 9 and 8 for languages 3 to 6 (0x30D468, 0x30D47C, 0x30D490,
     * 0x30D4A0). */
    switch (D_007474A0.language) {
    case 0:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[3], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 1:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[4], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 2:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[5], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 3:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[7], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 4:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[6], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 5:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[9], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 6:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[8], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    }
    cDvd_CheckWaitFrame(&D_00583F20, handle);
    /* (struct FontWork *): 002a4970.c has its own view of cFont. (struct MenuObj *):
     * cMessDrawFontCode.h declares D_003C23A4 int */
    func_002A4970((struct FontWork *)D_003C2380.font);
    cMenu_loadDataTables((struct MenuObj *)D_003C23A4);
    *D_003C2384 = D_003C2388;
    cIDManager_systemInit(D_003C2388, SearchData(D_007474A0.langData, D_00450540, 0));
    D_007474A0.flags |= 0x80000;
    if (D_007474A0.flags598 >= 0) {
        cTaskManager_execute(&D_00752C00, cMc_taskBody, 2);
    } else {
        cTaskManager_execute(&D_00752C00, func_002A5998, 0);
        cTaskManager_execute(&D_00752C00, func_0030D5C8, 2);
    }
    cTaskWork_exit(D_00752C00.cur);
}
