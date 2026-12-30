/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cSaveManager.h"
#include "godhand/cScenario.h"
#include "godhand/player.h"
#include "godhand/DispMgr.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"

/* Load the checkpoint save, then put back what the player keeps over it: position and rotation,
 * flags and settings, the combo, reel and skill tables, and either level points, gold, vital, heat
 * and God items (D_003C2F84->unk1A nonzero) or only the saved vital as hp. */
__attribute__((section(".text.func_002BFC80")))
void func_002BFC80(cSaveSlot *self)
{
    cVec pos;
    cVec posA;
    cVec rot;
    cSave8 flags;
    cSaveComboBlock combo;
    cSaveReel10 reel;
    cSaveSkillBlock skill;
    short levelPoint;
    int gold;
    int paper;
    unsigned int godReel;
    int soundOut;
    int worldActive;
    int savedToggle;
    int stateBits;
    float heat;
    unsigned int itemNum;
    unsigned int i;
    cGameObj *player;
    int hp;
    levelPoint = cCoreSave_getGameLevelPoint(&D_00569B70);
    gold = cCoreSave_getGold(&D_00569B70);
    heat = D_005CB000.cur;
    itemNum = cCoreSave_getGodItemNum(&D_00569B70);
    player = Getplayer();
    hp = player->hp;
    VU0_LQC2_SQC2_MEM(4, &pos, player->pos);
    VU0_LQC2_SQC2_MEM(4, &posA, &player->posA);
    VU0_LQC2_SQC2_MEM(4, &rot, &player->rot);
    flags = *(cSave8 *)&D_00569B70.data->flags;
    godReel = D_00569B70.data->godReel;
    soundOut = D_00569B70.data->soundOutMode;
    worldActive = D_00569B70.data->worldActive;
    savedToggle = D_00569B70.data->savedToggle;
    stateBits = D_00569B70.data->stateBits;
    paper = ((pl00 *)player)->sub6A8 != 0;
    combo = *(cSaveComboBlock *)D_00569B70.data->combo;
    reel = *(cSaveReel10 *)D_00569B70.data->reelSlot;
    skill = *(cSaveSkillBlock *)D_00569B70.data->skill;
    cSaveManager_getCheckPoint(self, 0);
    if (D_003C2F84->unk1A != 0) {
        cCoreSave_setLevelPoint(&D_00569B70, levelPoint);
        cCoreSave_setGold(&D_00569B70, gold);
        cCoreSave_setVital(&D_00569B70, hp);
        cHeatSys_SetHeatGage(&D_005CB000, heat);
        cCoreSave_clearGodItem(&D_00569B70);
        for (i = 0; i < itemNum; i++) {
            cCoreSave_addGodItem(&D_00569B70, 1);
        }
    } else {
        cGameObj_setHpClamped(Getplayer(), cCoreSave_getVital(&D_00569B70));
    }
    *(cSave8 *)&D_00569B70.data->flags = flags;
    cVec_copy3(player->pos, &pos);
    cVec_copy3(&player->posA, &posA);
    cVec_copy3(&player->rot, &rot);
    D_00569B70.data->paper = paper;
    D_00569B70.data->godReel = godReel;
    *(cSaveComboBlock *)D_00569B70.data->combo = combo;
    *(cSaveSkillBlock *)D_00569B70.data->skill = skill;
    *(cSaveReel10 *)D_00569B70.data->reelSlot = reel;
    D_00569B70.data->soundOutMode = soundOut;
    D_00569B70.data->worldActive = worldActive;
    D_00569B70.data->savedToggle = savedToggle;
    D_00569B70.data->stateBits = stateBits;
}
