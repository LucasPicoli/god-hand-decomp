/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDataManager.h"
#include "godhand/cDvd.h"
#include "godhand/cSnd.h"
#include "godhand/classFADE.h"
#include "godhand/cScenario.h"
#include "godhand/cSubScr.h"
#include "godhand/cIDManager.h"
#include "godhand/heapArena.h"
#include "godhand/espSys.h"
#include "godhand/cMovie.h"
#include "godhand/cWorldLight.h"
#include "godhand/cGame.h"
#include "godhand/DispMgr.h"
#include "godhand/cRelSys.h"
#include "godhand/cCamManager.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDoor.h"
#include "godhand/ptrVec.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cNowLoading.h"
#include "godhand/cSaveManager.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cEvent.h"

/* A room id's high byte, its area, as 001fb330.c spells it (retail's lbu at 0x2A6B6C); with
 * room >> 8, 23 words differ (of 274). */
#define ROOM_AREA(room) (((unsigned char *)&(room))[1])

/* The game's scene exit state, by its step: 0 shows the now-loading screen; 1 tears the scene
 * down (background, fade, movies, scenario, func_002C0038 or func_002BF948, sound, player
 * records, attack slots); 2 waits until cSnd_isNoLoopVoice returns 1; 3 and 4 wait a frame
 * each; 5 releases the data, pools and lights and takes the next room. Step 5 then picks the
 * next state: 3 when the save flag 0x4000000 is set and the room is 0; for the boot room it
 * only sets flags 0x8000; 2 when flags598 bit 6 is set and both room areas are non-zero and
 * differ; otherwise 2 when unkB8C bit 0 is set (and clears it), else 3. */
__attribute__((section(".text.func_002A67D0")))
void func_002A67D0(cGame *self)
{
    cDataSlot *slot;
    int i;

    switch (D_005CAC90.unk001[0]) {
    case 0:
        cNowLoading_executeTask(D_003C2558);
        D_005CAC90.unk001[0]++;
        break;
    case 1:
        /* GAMEWORK_AT keeps retail's direct symbol offset; with D_007474A0.flags5E4 written,
         * 20 words differ (of 274) */
        GAMEWORK_AT(flags5E4) &= ~0x2000000;
        Set_bg_mode(1, 0, 0, 0);
        classFADE_kill(&D_00747470);
        cMovie_stopAllTracks(&D_005E79D0);
        func_00305B90(D_007419A0);
        cScenario_release(D_003C2F84);
        if ((D_00569B70.data->flags & 0x4000000) != 0 &&
            ((D_007474A0.room >= 0x40 && D_007474A0.room < 0x43) || D_007474A0.room == 0x4E ||
             D_007474A0.room == 0x4F)) {
            func_002C0038(D_003C264C);
        } else if ((D_00747A24 & 0x4000000) != 0) {
            func_002BF948(D_003C264C);
        }
        func_00296350((cEvent *)D_00586AF0); /* only the address is declared */
        cSnd_quietAll(&D_005FEE00);
        func_002BE818(D_005E8640);
        func_0030F8B0();
        /* (int *): InitZeroAndSetup_12E800 is defined on int * (00100508.c) */
        InitZeroAndSetup_12E800((int *)&D_005CAE50);
        D_00747A2C.stage &= ~0x2000000;
        cCamManager_setPlCamera(&D_00463050, 0);
        NoOp_141620(Cockpit);
        /* (char *): cPlayer_resetWorkRecords is defined on char * (00141628.c) */
        cPlayer_resetWorkRecords((char *)Cockpit);
        Tramp_func_0015FF10_001612A8_1612A8(D_003BD930);
        /* (struct SlotOwner *): its unit's view of the manager */
        SlotOwner_freeSlots((struct SlotOwner *)&D_005FEA60);
        func_002AD108(D_003C2388);
        D_005CAC90.unk001[0]++;
        break;
    case 2:
        func_0030F8B0();
        /* (struct SeqSet *): its unit's view of the sound manager */
        if (cSnd_isNoLoopVoice((struct SeqSet *)&D_005FEE00) == 1) {
            D_005CAC90.unk001[0]++;
        } else {
            func_001FE748(&D_00580D20);
            func_001FE748(&D_005864E0);
        }
        break;
    case 3:
    case 4:
        D_005CAC90.unk001[0]++;
        break;
    case 5:
        cDvd_cancelAll(&D_00583F20);
        cSnd_shutdown(&D_005FEE00);
        cDataManager_clear(&D_00580D20);
        cDataManager_clear(&D_005864E0);
        slot = D_005864E0.slot;
        i = D_005864E0.slotNum;
        if (slot != 0) {
            /* retail's countdown (0x2A6A98); with while (i-- > 0), 271 for 274 instructions */
            while (--i != -1) {
                cDataHolder_systemInit(&slot[i]);
            }
        }
        func_0030F5F0();
        func_00150078();
        Forward149378_1492C8();
        func_002A9528(&D_00754240);
        InitPools_1FDFA8(&D_00574380);
        /* (struct RecPool *): its unit's view of the collision manager */
        RecPool_dispatchUsed((struct RecPool *)&D_005E8040);
        arrayFree(&D_005E8040);
        func_002D73E0(&D_00604700);
        /* cDoorWorld names the three bytes at 0x5B9 (lbu at 0x2A6AF4), hence the casts */
        D_007474A0.unk5B6 = D_007474A0.room;
        D_007474A0.room = D_007474A0.nextRoom;
        ((cDoorWorld *)&D_007474A0)->kindC = ((cDoorWorld *)&D_007474A0)->kindA;
        ((cDoorWorld *)&D_007474A0)->kindA = ((cDoorWorld *)&D_007474A0)->kindB;
        if ((D_00569B70.data->flags & 0x4000000) != 0 && D_007474A0.room == 0) {
            self->state = 3;
            self->unk001[0] = 0;
            self->unk001[1] = 0;
            self->unk001[2] = 0;
        } else if (D_007474A0.room == GAMEWORK_ROOM_NOPLAYER) {
            D_007474A0.flags |= 0x8000;
        } else {
            /* unsigned long gives retail's lw + dsrl (0x2A6B4C); with int, 5 words differ
             * (of 274). Testing the shift without bit, 276 for 274 instructions. */
            unsigned long f = D_007474A0.flags598;
            unsigned long bit = (f >> 6) & 1;

            if (bit && ROOM_AREA(D_007474A0.unk5B6) != ROOM_AREA(D_007474A0.room)
                && ROOM_AREA(D_007474A0.unk5B6) != 0 && ROOM_AREA(D_007474A0.room) != 0) {
                self->state = 2;
                self->unk001[0] = 0;
                self->unk001[1] = 0;
                self->unk001[2] = 0;
            } else {
                /* long (unsigned int) gives retail's lwu + andi (0x2A6BA4); with int, 1 word
                 * differs. Without newGame, 275 for 274 instructions; testing the member
                 * directly, 273. */
                long v = (unsigned int)D_00569B70.data->unkB8C;
                long newGame = v & 1;

                if (newGame == 1) {
                    self->state = 2;
                    D_00569B70.data->unkB8C &= ~1;
                } else {
                    self->state = 3;
                }
                self->unk001[0] = 0;
                self->unk001[1] = 0;
                self->unk001[2] = 0;
            }
        }
        break;
    }
}
