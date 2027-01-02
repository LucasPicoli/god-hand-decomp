/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/gameWork.h"
#include "godhand/cSaveManager.h"
#include "godhand/roomStart.h"
#include "godhand/player.h"
#include "godhand/DispMgr.h"
#include "godhand/cVec.h"
#include "godhand/bitWord.h"

/* Reloads the last checkpoint but keeps the combos, skills, reel slots, sound mode, world state,
 * stateBits and the player's position, posA and rotation. paper is set to whether the player
 * holds a sub6A8 object. Unless bit 4 of D_00568240's flags is set, the vital is set with argument
 * 1. Then the player's hp is the saved vital, at most hpMax, and the life bar is initialised. */
__attribute__((section(".text.func_002C02E8")))
void func_002C02E8(cSaveSlot *self)
{
    cSaveComboBlock combos;
    cSaveSkillBlock skills;
    cSaveReel10 reels;
    cVec pos;
    cVec posA;
    cVec rot;
    int stateBits;
    int soundOut;
    int worldActive;
    int paper;
    int flags;
    pl00 *player;

    /* the block casts here and after the reload copy each array as one value */
    combos = *(cSaveComboBlock *)D_00569B70.data->combo;
    skills = *(cSaveSkillBlock *)D_00569B70.data->skill; /* one block */
    reels = *(cSaveReel10 *)D_00569B70.data->reelSlot;
    soundOut = D_00569B70.data->soundOutMode;
    worldActive = D_00569B70.data->worldActive;
    stateBits = D_00569B70.data->stateBits;
    player = (pl00 *)Getplayer(); /* (pl00 *): it returns the base class; sub6A8 is pl00's */
    /* With paper = player->sub6A8 != 0, 8 words differ (of 177). */
    paper = 0;
    if (player->sub6A8 != 0)
        paper = 1;
    VU0_LQC2_SQC2_MEM(4, &pos, player->base.pos);
    VU0_LQC2_SQC2_MEM(4, &posA, &player->base.posA);
    VU0_LQC2_SQC2_MEM(4, &rot, &player->base.rot);

    cSaveManager_getCheckPoint(self, 0);

    *(cSaveComboBlock *)D_00569B70.data->combo = combos;
    *(cSaveSkillBlock *)D_00569B70.data->skill = skills;
    *(cSaveReel10 *)D_00569B70.data->reelSlot = reels;
    D_00569B70.data->soundOutMode = soundOut;
    D_00569B70.data->worldActive = worldActive;
    D_00569B70.data->paper = paper;
    D_00569B70.data->stateBits = stateBits;
    /* TestBit takes an int by address and the field is unsigned, so the word is copied first. The
     * copy is our guess: with the field's address cast to int * instead, 8 words differ (of
     * 177). */
    flags = D_00568240.flags;
    if (!TestBit(&flags, 4)) {
        cCoreSave_setVital(&D_00569B70, 1);
    }
    cGameObj_setHpClamped(Getplayer(), cCoreSave_getVital(&D_00569B70));
    cVec_copy3(player->base.pos, &pos);
    cVec_copy3(&player->base.posA, &posA);
    cVec_copy3(&player->base.rot, &rot);
    cCockPlBar_initData(&Cockpit->plBar);
}
