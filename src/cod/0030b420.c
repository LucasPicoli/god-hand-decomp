/* sn-2.95.3-136 matched TU. */

#include "godhand/cCollisionScroll.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cDvd.h"
#include "godhand/cEvent.h"
#include "godhand/cGame.h"
#include "godhand/cMc.h"
#include "godhand/cMovie.h"
#include "godhand/cRelSys.h"
#include "godhand/cScenario.h"
#include "godhand/cSnd.h"
#include "godhand/cTaskManager.h"
#include "godhand/cTaskWork.h"
#include "godhand/cWorldLight.h"
#include "godhand/classFADE.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/heapArena.h"
#include "godhand/libgraph.h"
#include "godhand/newlibStdio.h"
#include "godhand/padWork.h"
#include "godhand/pathTable.h"
#include "godhand/ptrVec.h"
#include "godhand/vblank.h"

/* Soft reset: stop the game's first four tasks, the movies and the queued reads, free what the
 * game loaded, set the managers up again and go back to the boot room. */
__attribute__((section(".text.func_0030B420")))
void func_0030B420(void)
{
    func_003A6A20(D_004504F0);
    sceGsSyncV(0);
    sceGsSyncV(0);
    func_0030F5F0();
    func_00150078();
    Forward149378_1492C8();
    Set_bg_mode(1, 0, 0, 0);
    /* (cTaskWork *): the header keeps works as char *. */
    cTaskWork_kill((cTaskWork *)D_00752C00.works);
    cTaskWork_kill((cTaskWork *)D_00752C00.works + 1);
    cTaskWork_kill((cTaskWork *)D_00752C00.works + 2);
    cTaskWork_kill((cTaskWork *)D_00752C00.works + 3);
    cMovie_stopAllTracks(&D_005E79D0);
    while (!cMovie_isIdle(&D_005E79D0)) {
        sceGsSyncV(0);
    }
    func_002B4A30(&D_005E79D0);
    GAMEWORK_AT(flags) &= ~0x02000000;
    GAMEWORK_AT(flags) &= ~0x2;
    GAMEWORK_AT(flags) &= ~(1 << GAMEWORK_HIDE_UI_BIT);
    GAMEWORK_AT(flags) &= ~0x80;
    GAMEWORK_AT(flags) &= ~0x08000000;
    classFADE_kill(&D_00747470);
    func_002CA040(&D_005FEE00);
    cDvd_cancelAll(&D_00583F20);
    sceGsSyncV(0);
    sceGsSyncV(0);
    cMc_DllRelease(&D_005E6900);
    sceGsSyncV(0);
    func_002C9F58(&D_005FEE00);
    cDvd_init(&D_00583F20);
    MoviePool_init(&D_005E79D0);
    func_002BE818(D_005E8640);
    cEvent_freeData(&D_00586AF0);
    ClearActorList_2C32C0(D_003C2F84);
    InitZeroAndSetup_12E800(&D_005CAE50);
    InitPools_1FDFA8(&D_00574380);
    RecPool_dispatchUsed(&D_005E8040);
    arrayFree(&D_005E8040);
    func_002D73E0(&D_00604700);
    LoadAndWaitReady_1FFBF0(&D_00580D40, D_00450508);
    func_0030ECF8(1);
    D_00753D80 = 0;
    sceGsSyncV(0);
    GAMEWORK_AT(flags) &= ~GAMEWORK_SOFT_RESET;
    GAMEWORK_AT(unk588) |= 0x800000;
    D_007474A0.unk5A0 = 0;
    D_007474A0.room = GAMEWORK_ROOM_NOPLAYER;
    func_002BE200(D_005E8140);
}
