/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/criStm.h"
#include "godhand/cRelSys.h"
#include "godhand/cDamageManage.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/heapArena.h"
#include "godhand/cCamManager.h"
#include "godhand/player.h"
#include "godhand/cIDManager.h"
#include "godhand/gameWork.h"
#include "godhand/cCoreSave.h"
#include "godhand/ColiseumEmSelect.h"
#include "godhand/ColiseumBattle.h"
#include "godhand/cMovie.h"
#include "godhand/cWorldLight.h"
#include "godhand/DispMgr.h"
#include "godhand/cCockLoading.h"
#include "godhand/cDataManager.h"
#include "godhand/cScenario.h"
#include "godhand/cSubScr.h"
#include "godhand/espSys.h"
#include "godhand/cEmManage.h"
#include "godhand/cEmSetParam.h"
#include "godhand/cGame.h"
#include "godhand/bitWord.h"
#include "godhand/roomStart.h"
#include "godhand/cActionButton.h"
#include "godhand/cMessage.h"
#include "godhand/cFont.h"
#include "godhand/cNowLoading.h"
#include "godhand/cOmSetParam.h"
#include "godhand/cTaskManager.h"
#include "godhand/cTaskWork.h"
#include "godhand/newlibString.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cMessDrawFontCode.h"
#include "godhand/cRoomSave.h"
#include "godhand/cSaveManager.h"
#include "godhand/cDamageUnit.h"

/* Our guess at a cCamManager method: retail forms the manager's address, then adds 0xFF4
 * (0x2A64CC, 0x2A64D4). */
static __inline__ void cam_setArea(cCamManager *cam, void *data)
{
    /* (int): cAreaCamManager_SetData's definition takes ints */
    cAreaCamManager_SetData((int)&cam->areaCam, (int)data);
}

/* Initialise a stage room: pin shared data once, load the player model if needed, reset the scene
 * subsystems, spawn the room's items, enemies and objects, set its area cameras and lights, end the
 * loading task and clear the transition flags. */
__attribute__((section(".text.func_002A5EC0")))
void func_002A5EC0(cGame *self)
{
    unsigned char no;
    int i;
    int set;
    GameSys *sys;
    GameWork *work;

    /* A cast at a call below means the definition takes another type than the global is declared
     * with here (our guess that both describe the same object). */
    func_003A52F0(&D_007474A0.flags5D8, 0, 8);
    func_003A52F0(&D_007474A0.flags5E0, 0, 4);
    func_003A52F0(D_007474A0.unk5EC, 0, 8);
    if (GAMEWORK_AT(debugFlags) & 0x800) {
        if (D_007474A0.flags & 0x200)
            Cockpit->nowLoading.unkBE = 0x3101;
    }
    if (!(GAMEWORK_AT(flags) & 0x4000000))
        self->unk004 = 0;
    if (D_007474A0.room != 0x20) {
        /* loaded once (0x2A5F90) for bit 7 here and the wait's first 0x400 test (0x2A5FA4) */
        int fl = GAMEWORK_AT(flags);
        if (!TestBitOf(fl, 7)) {
            while (!(GAMEWORK_AT(flags) & 0x400))
                cTaskWork_sleep(D_00752C00.cur, 1);
            cDataManager_addPinnedData(&D_00580D20, 0x100, D_00752C38[0]);
            cDataManager_addPinnedData(&D_00580D20, 0x101, D_00752C38[1]);
            {
                PinnedEnt *e = D_003C3CC4;
                i = 1;
                while (e->kind != 0xFFFF) {
                    cDataManager_addPinnedData(&D_00580D20, e->kind, D_00752C38[e->idx]);
                    e = &D_003C3CC4[i++];
                }
            }
            GAMEWORK_AT(flags) |= 0x80;
        }
    }
    if (!TestBitOf(GAMEWORK_AT(flags), 4))
        cNowLoading_executeTask(D_003C2558);
    no = cCoreSave_getCostumeNo(&D_00569B70);
    if (no != cCoreSave_getPrevCostumeNo(&D_00569B70) || (GAMEWORK_AT(unk588) & 0x800000)
        || TestBitOf(GAMEWORK_AT(flags), 6)) {
        switch (no) {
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
        cCoreSave_resetCostumeNo(&D_00569B70, no);
    }
    D_007474A0.playerObj = 0;
    D_007474A0.unk5F8 = 0;
    func_002D9BC8(D_0061A990);
    /* (struct RoomObjList *): func_002C32F0 has its own type for the scenario object */
    func_002C32F0((struct RoomObjList *)D_003C2F84);
    /* (char *): ForwardVtableCall_138210 takes the camera as bytes */
    ForwardVtableCall_138210((char *)D_005CAFF0);
    func_002CA8C8(&D_005FEE00);
    func_002BF150(D_003C2648);
    while (!cMovie_isIdle(&D_005E79D0))
        cTaskWork_sleep(D_00752C00.cur, 1);
    InitEspWork();
    InitEmitterWork();
    func_002A6C78(self);
    func_002A94F0(&D_00754220);
    func_0031CC48();
    System_initPools(self, D_007474A0.room);
    func_002BE708(D_005E8640, D_007474A0.room);
    ClearInputState_2C33D8(D_003C2F84);
    func_002CABE8(&D_005FEE00);
    func_002B8B50(&D_005E8040);
    /* (struct EspSys *): espSys.h declares the effect system as bytes */
    func_00305A68((struct EspSys *)D_007419A0);
    func_002993A0(D_00586C00);
    func_002D6F40(&D_00604700);
    func_001509A0(D_004664A0);
    /* (char *): cHookList_callAll takes the display manager as bytes */
    cHookList_callAll((char *)Cockpit);
    func_001FDF88(&D_00574380);
    func_00134690(&D_00462FC0);
    func_002A71B0();
    func_0031D1B0();
    func_0012E670(&D_005CAE50);
    func_00307A60(D_00747B20);
    func_0031C4E0();
    D_007474A0.flags598 &= ~0x40;
    D_007474A0.flags5E4 &= ~0x8000;
    /* (char *): func_002BF8F8 takes the checkpoint buffer as bytes */
    func_002BF8F8((char *)D_003C264C);
    D_007474A0.unk5D4 = 0x14;
    /* (int): the header plus an offset, as 002a5bb8.c forms its blocks */
    func_00150C10((struct BankCursor *)D_004664A0,
                  (char *)(D_007474A0.effData->unk10 + (int)D_007474A0.effData), 1);
    /* (struct Thing *): func_0015FEE0 has its own type for the cSubScr */
    func_0015FEE0((struct Thing *)D_003BD930);
    func_00299860(D_00586C00);
    cFont_setMessageTextures(D_003C2380.font);
    /* (struct MsgMgr *): the header that declares D_003C23A4 gives it another type */
    cMessage_initWinList((struct MsgMgr *)D_003C23A4);
    /* (struct AtMgr *): func_002C0F90 has its own type for the cSceAtManager */
    func_002C0F90((struct AtMgr *)&D_005FEA60);
    /* (struct ActionButtonMgr *): the reset takes its own type for the manager */
    cActionButton_resetEntries((struct ActionButtonMgr *)&D_00568288);
    Obj0000_Set_Short_00_1FFE08(D_00583EC0);
    if (D_007474A0.room != 0x20)
        func_00290230(&D_005864F0);
    cCoreSave_spawnItems(&D_00569B70);
    if (!(D_007474A0.unk590 & 0x10000000)) {
        cEmSetParam_roomInit(&D_00586AB0);
        set = 0;
        if ((D_00569B70.data->flags & 0x4000000) && D_007474A0.room - 0x4E < 2U) {
            /* the whole record is copied (from 0x2A63EC), then one field read */
            ColiseumRing e = D_00568240.pick;
            set = e.ringNo + 8;
        }
        cEmSetParam_setEmData(&D_00586AB0, SearchData(D_007474A0.pack, D_0044AD68, set));
    }
    /* sys and work, the block at 0x58C and the GameWork around it: retail reads unk04, flags598 and
     * the first pack through D_00747A2C (0x2A6474), then forms D_007474A0 from it (0x2A64AC) */
    sys = &D_00747A2C;
    if (!(sys->unk04 & 0x8000000)) {
        cOmSetParam om;
        func_002A7308(&om);
        cOmSetParam_setOmData(&om, SearchData(sys->pack, D_0044AD70, 0));
    }
    work = GAMESYS_WORK(sys);
    cam_setArea(&D_00463050, SearchData(work->pack, D_0044AD78, 0));
    ResetActorState_2C3440(D_003C2F84);
    func_0031BE78(self->path);
    if (!(sys->flags598 & 0x80000))
        func_0031C1D0(self->path, SearchData(work->pack, D_0044AD80, 0));
    self->rate = 0.5f;
    work->unk569 = 2;
    self->state = 4;
    {
        /* loaded once (0x2A653C) for both tests */
        int fl = work->flags;
        if (!TestBitOf(fl, 4) && !(fl & 0x100))
            cNowLoading_exitTask(D_003C2558);
    }
    GAMEWORK_AT(flags) &= ~0x10;
    GAMEWORK_AT(flags) &= ~0x100;
    cWorldLight_Light_curent_set(&D_00604700, 0);
    cSnd_BgmStageChange(&D_005FEE00);
    self->subScrWait = 0xF;
    if (D_007474A0.room != 0x20)
        Getplayer()->hitFlash = 30.0f;
    if ((D_007474A0.debugFlags & 0x800) && (GAMEWORK_AT(flags) & 0x200))
        Cockpit->nowLoading.unkBE = -1;
    GAMEWORK_AT(flags) &= ~0x200;
    GAMEWORK_AT(flags) &= ~0x40;
    GAMEWORK_AT(flags) &= ~0x4000000;
    GAMEWORK_AT(flags) &= ~0x2;
    GAMEWORK_AT(unk588) &= ~0x800000;
    GAMEWORK_AT(flags) &= ~0x1000000;
    GAMEWORK_AT(flags5E0) &= ~0x2000000;
}
