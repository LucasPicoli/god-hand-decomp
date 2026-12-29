/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/gameWork.h"
#include "godhand/cSaveManager.h"
#include "godhand/player.h"
#include "godhand/DispMgr.h"
#include "godhand/cVec.h"

/* 0x2C0038, 676 bytes, save: reload the last checkpoint but keep play time, gold, the flags, ring
 * clears and enemy list, combos, skills, reel slots, sound mode, world state, stateBits and the
 * start point and angle. paper is set to whether the player holds a sub6A8 object. */
__attribute__((section(".text.func_002C0038")))
void func_002C0038(cSaveSlot *self)
{
    cSave8 flags;
    SaveRingBlock ring;
    cSaveComboBlock combo;
    cSaveSkillBlock skill;
    cSaveReel10 reel;
    cVec pos;
    int worldTime;
    int gold;
    int emList;
    int stateBits;
    int paper;
    int soundOut;
    int worldActive;
    float angle;

    worldTime = D_00569B70.data->worldTime;
    gold = cCoreSave_getGold(&D_00569B70);
    /* the block casts below and after the reload copy each array or word pair as one value */
    flags = *(cSave8 *)&D_00569B70.data->flags;
    ring = *(SaveRingBlock *)D_00569B70.data->fightingRingClear;
    emList = D_00569B70.data->fightingRingEmListNo;
    combo = *(cSaveComboBlock *)D_00569B70.data->combo;
    skill = *(cSaveSkillBlock *)D_00569B70.data->skill;  /* one block */
    reel = *(cSaveReel10 *)D_00569B70.data->reelSlot;
    soundOut = D_00569B70.data->soundOutMode;
    worldActive = D_00569B70.data->worldActive;
    stateBits = D_00569B70.data->stateBits;
    /* (pl00 *): Getplayer returns the base class; sub6A8 is pl00's */
    paper = ((pl00 *)Getplayer())->sub6A8 != 0;
    /* (cVec *): the start point is three floats in GameWork and retail loads the whole
     * quadword (0x2C0170) */
    CVEC_COPY(pos, (cVec *)D_007474A0.startPos);
    angle = D_007474A0.startAngle;

    cSaveManager_getCheckPoint(self, 0);

    D_00569B70.data->worldTime = worldTime;
    cCoreSave_setGold(&D_00569B70, gold);
    *(cSave8 *)&D_00569B70.data->flags = flags;  /* one block */
    *(SaveRingBlock *)D_00569B70.data->fightingRingClear = ring;
    D_00569B70.data->fightingRingEmListNo = emList;
    *(cSaveComboBlock *)D_00569B70.data->combo = combo;
    *(cSaveSkillBlock *)D_00569B70.data->skill = skill;
    *(cSaveReel10 *)D_00569B70.data->reelSlot = reel;
    D_00569B70.data->soundOutMode = soundOut;
    D_00569B70.data->worldActive = worldActive;
    D_00569B70.data->paper = paper;
    D_00569B70.data->stateBits = stateBits;
    cVec_copy3((cVec *)D_007474A0.startPos, &pos); /* the cast as above */
    D_007474A0.startAngle = angle;
    cCockPlBar_initData(&Cockpit->plBar);
}
