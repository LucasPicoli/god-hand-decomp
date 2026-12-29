/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/player.h"
#include "godhand/pl00.h"
#include "godhand/cSaveManager.h"

/* func_002BF948: reload the last checkpoint over the save record, keeping from before the reload
 * the level point, gold, continue counts, unlocked god reels, flag bit 28, combos, skills, enemy
 * kill counts, reel slots, the three system settings and stateBits. paper is set to whether the
 * player holds a sub6A8 object, vital is refilled, and one god item is added if there is none. */
__attribute__((section(".text.func_002BF948")))
void func_002BF948(cSaveSlot *src)
{
    cSaveComboBlock combo;
    cSaveSkillBlock skill;
    cSaveKills kill;
    cSaveKills allKill;
    cSaveReel10 reel;
    short lvl;
    int gold;
    unsigned short cont;
    unsigned short allCont;
    int toggle;
    int active;
    int saved;
    int stateBits;
    unsigned int godReel;
    int flag;
    int paper;
    cCoreSaveData *data;
    pl00 *pl;

    lvl = cCoreSave_getGameLevelPoint(&D_00569B70);
    gold = cCoreSave_getGold(&D_00569B70);
    cont = cCoreSave_getContinueNum(&D_00569B70);
    allCont = cCoreSave_getAllContinueNum(&D_00569B70);
    /* if/else: `flag = (...) != 0` is 204 instructions for 205 */
    if (D_00569B70.data->flags & 0x10000000)
        flag = 1;
    else
        flag = 0;
    godReel = D_00569B70.data->godReel;
    /* the block casts here and after the reload copy each array as one value */
    combo = *(cSaveComboBlock *)D_00569B70.data->combo;
    skill = *(cSaveSkillBlock *)D_00569B70.data->skill;  /* one block */
    kill = *(cSaveKills *)D_00569B70.data->killEmNum;  /* one block */
    allKill = *(cSaveKills *)D_00569B70.data->allKillEmNum;  /* one block */
    reel = *(cSaveReel10 *)D_00569B70.data->reelSlot;
    toggle = D_00569B70.data->soundOutMode;
    active = D_00569B70.data->worldActive;
    saved = D_00569B70.data->savedToggle;
    stateBits = D_00569B70.data->stateBits;
    pl = (pl00 *)Getplayer();           /* sub6A8 is pl00's */
    /* if/else: with `paper = pl->sub6A8 != 0`, 4 words differ */
    if (pl->sub6A8 != 0)
        paper = 1;
    else
        paper = 0;
    cSaveManager_getCheckPoint(src, 0);
    D_00569B70.data->paper = paper;
    cCoreSave_setLevelPoint(&D_00569B70, lvl);
    cCoreSave_setGold(&D_00569B70, gold);
    cCoreSave_setVital(&D_00569B70, cCoreSave_getVitalMax(&D_00569B70));
    cCoreSave_setContinueNum(&D_00569B70, cont);
    D_00569B70.data->allContinueNum = allCont;
    D_00569B70.data->godReel = godReel;
    /* data is read once, before the test: 206 instructions for 205 when each arm reads it */
    data = D_00569B70.data;
    if (flag)
        data->flags |= 0x10000000;
    else
        data->flags &= ~0x10000000;
    if (cCoreSave_getGodItemNum(&D_00569B70) == 0)
        cCoreSave_addGodItem(&D_00569B70, 1);
    *(cSaveComboBlock *)D_00569B70.data->combo = combo;
    *(cSaveSkillBlock *)D_00569B70.data->skill = skill;
    *(cSaveKills *)D_00569B70.data->killEmNum = kill;
    *(cSaveKills *)D_00569B70.data->allKillEmNum = allKill;
    *(cSaveReel10 *)D_00569B70.data->reelSlot = reel;
    D_00569B70.data->soundOutMode = toggle;
    D_00569B70.data->worldActive = active;
    D_00569B70.data->savedToggle = saved;
    D_00569B70.data->stateBits = stateBits;
}
