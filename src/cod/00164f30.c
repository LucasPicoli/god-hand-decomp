/* sn-2.95.3-136 matched TU. */
#include "godhand/cSubScrMenu.h"
#include "godhand/cIDManager.h"
#include "godhand/cCoreSave.h"
#include "godhand/cHeatSys.h"
#include "godhand/cRecordIndex.h"
#include "godhand/player.h"
#include "godhand/cIDBase.h"
#include "godhand/gameWork.h"

#define SUBSCR_MENU_RES     4           /* manager slot and resource of the menu */

/* Restart a display's animation, then set playing again: retail stores it
 * after cIDBase_restartAnim, which already sets it. */
static __inline__ void subscr_restartAndPlay(cIDBaseObj *b)
{
    cIDBase_restartAnim(b);
    b->playing = 1;
}

/* Open the menu. Set the id object up and load the item display. If
 * func_00161500 gets the menu's id resource ("idsubscrmenu"), register it
 * and load the menu, status and level displays and their messages from it;
 * if not, skip that and go on. Either way, build the four displays' entry
 * tables; show the difficulty, the health and heat gauges, the level marks,
 * the god and reel items held and the vital and heat gauge lengths; clear
 * the picture state and reload the first stage photo (D_0041F718[0]); set
 * eight flags5E0 bits; and reload the skill table (func_002C8EF8). Slot 0x14
 * of cSubScrMenu's method table D_0041F6C8. */
__attribute__((section(".text.cSubScrMenu_open")))
void cSubScrMenu_open(cSubScrMenu *self)
{
    int i;
    unsigned short lv;
    cGameObj *pl;
    int godNum;

    Obj0000_Set_Fields_68_6C_From_D_007474A0_1615D0(&self->obj);
    cIDBase_initialize(&self->items, 1, 0xC);
    cIDBase_restartAnim(&self->items);
    if (func_00161500(&self->obj, D_0041F6A0) != 0) {
        cIDManager_setIDData(*D_003C2384, SUBSCR_MENU_RES, self->obj.resHandle);
        cIDBase_initialize(&self->obj.base, SUBSCR_MENU_RES, 0);
        cIDBase_initialize(&self->status, SUBSCR_MENU_RES, 1);
        cIDBase_initialize(&self->level, SUBSCR_MENU_RES, 2);
        cIDBase_setPackedMessData(&self->obj.base, SUBSCR_MENU_RES, 3);
        cIDBase_restartAnim(&self->obj.base);
        subscr_restartAndPlay(&self->status);
        subscr_restartAndPlay(&self->level);
        self->obj.result = 0;
    }
    for (i = 0; i < SUBSCR_MENU_ENT_NUM; i++) {
        self->ent[i] = cIDBase_getIDWork(&self->obj.base, i);
    }
    for (i = 0; i < SUBSCR_MENU_STATUS_NUM; i++) {
        cIDBase_initIDWork(&self->status, i);
        self->statusEnt[i] = cIDBase_getIDWork(&self->status, i);
    }
    for (i = 0; i < SUBSCR_MENU_ITEM_NUM; i++) {
        cIDBase_initIDWork(&self->items, i);
        self->itemEnt[i] = cIDBase_getIDWork(&self->items, i);
    }
    for (i = 0; i < SUBSCR_MENU_LEVEL_NUM; i++) {
        cIDBase_initIDWork(&self->level, i);
        self->levelEnt[i] = cIDBase_getIDWork(&self->level, i);
    }

    self->statusEnt[1]->flags |= IDENT_FLAG_NO_DRAW;
    self->statusEnt[2]->flags |= IDENT_FLAG_NO_DRAW;
    self->statusEnt[3]->flags |= IDENT_FLAG_NO_DRAW;
    self->statusEnt[4]->flags |= IDENT_FLAG_NO_DRAW;
    lv = cCoreSave_getGameLevel(&D_00569B70);
    if (lv == 4) {
        lv = 3;
    } else if (lv == 5) {
        lv = 4;
    }
    lv = lv - 1;
    pl = Getplayer();
    self->statusEnt[lv + 1]->flags &= ~IDENT_FLAG_NO_DRAW;
    /* (float): hp and hpMax are shorts; the gauge is their ratio, not an integer division */
    self->statusEnt[6]->sclX = (float)pl->hp / pl->hpMax;
    self->statusEnt[7]->sclX = cHeatSys_GetHeatRatio(&D_005CB000);
    if (D_005CB000.mode != 0) {
        self->statusEnt[8]->flags &= ~IDENT_FLAG_NO_DRAW;
        self->statusEnt[8]->sclX = self->statusEnt[7]->sclX;
    } else {
        if (self->statusEnt[7]->sclX > 0.9999f) {
            self->statusEnt[8]->flags &= ~IDENT_FLAG_NO_DRAW;
        } else if (D_005CB000.cur >= 240.0f) {
            self->statusEnt[7]->colorBase.word = 0x80808080;
        } else if (D_005CB000.cur >= 120.0f) {
            self->statusEnt[7]->colorBase.word = 0x804E6060;
        } else {
            self->statusEnt[7]->colorBase.word = 0x80744042;
        }
    }

    self->levelEnt[2]->flags |= IDENT_FLAG_NO_DRAW;
    self->levelEnt[3]->flags |= IDENT_FLAG_NO_DRAW;
    self->levelEnt[4]->flags |= IDENT_FLAG_NO_DRAW;
    if (lv == 3) {
        self->levelEnt[1]->flags &= ~IDENT_FLAG_NO_DRAW;
        self->levelEnt[5]->flags |= IDENT_FLAG_NO_DRAW;
        if (self->statusEnt[6]->sclX < 0.8f) {
            self->levelEnt[2]->flags &= ~IDENT_FLAG_NO_DRAW;
        }
        if (self->statusEnt[6]->sclX < 0.5f) {
            self->levelEnt[3]->flags &= ~IDENT_FLAG_NO_DRAW;
        }
        if (self->statusEnt[6]->sclX < 0.25f) {
            self->levelEnt[4]->flags &= ~IDENT_FLAG_NO_DRAW;
        }
    } else {
        self->levelEnt[5]->number = lv + 1;
        self->levelEnt[5]->flags &= ~IDENT_FLAG_NO_DRAW;
        self->levelEnt[1]->flags |= IDENT_FLAG_NO_DRAW;
    }

    godNum = cCoreSave_getGodItemNum(&D_00569B70);
    for (i = 0; i < 6; i++) {
        if (i < godNum) {
            self->itemEnt[i]->flags &= ~IDENT_FLAG_NO_DRAW;
        } else {
            self->itemEnt[i]->flags |= IDENT_FLAG_NO_DRAW;
        }
        if (i < cCoreSave_getReelItem(&D_00569B70)) {
            self->itemEnt[i + 7]->flags &= ~IDENT_FLAG_NO_DRAW;
        } else {
            self->itemEnt[i + 7]->flags |= IDENT_FLAG_NO_DRAW;
        }
    }
    self->statusEnt[0]->posY -= 60.0f;
    self->itemEnt[6]->posY -= 60.0f;
    self->levelEnt[0]->posY -= 60.0f;
    self->statusEnt[5]->sclX =
        (cCoreSave_getVitalMax(&D_00569B70) - 100.0f) / 260.0f * 2.6f + 1.0f;
    /* the heat maximum goes from HEATSYS_MAX_BASE up five steps */
    self->statusEnt[9]->sclX =
        (D_005CB000.max - HEATSYS_MAX_BASE) / (5 * HEATSYS_MAX_STEP) * 1.25f + 1.0f;
    self->data = 0;
    FileHolder_reload(self, D_0041F718[0].file);
    self->flags = 0;
    self->stageSel = 0;
    self->stageShown = 0;
    self->ent[0x16]->msg = 0x2005;
    self->ent[0x13]->number = 0;
    /* Readers of these flags5E0 bits. Each of these makes a clip test return
     * 1 (clipped) before it tests anything: 0x80000000 at 0x1020F0 and
     * 0x107F20, 0x20000000 at 0x1B80C0, 0x08000000 at 0x319848, 0x00200000
     * at 0x1004C8, and FLAGS5E0_ENEMY_CLIP in its 17 tests. 0x10000000
     * makes TransEsp return without drawing (0x2FB350); the getter
     * Obj0000_IsSet_D_00747A80_Bit_10000000_2B8978 reads it too. 0x04000000
     * makes classCFILTER_TAG_Filter_main return at once (0x2A0948). 0x02000000
     * makes func_001410A8 (the Cockpit draw) skip its usual displays and draw
     * only the one at +0x1520 (0x14152C). */
    GAMEWORK_AT(flags5E0) |= 0x04000000;
    GAMEWORK_AT(flags5E0) |= 0x02000000;
    GAMEWORK_AT(flags5E0) |= FLAGS5E0_ENEMY_CLIP;
    GAMEWORK_AT(flags5E0) |= 0x80000000;
    GAMEWORK_AT(flags5E0) |= 0x00200000;
    GAMEWORK_AT(flags5E0) |= 0x20000000;
    GAMEWORK_AT(flags5E0) |= 0x10000000;
    GAMEWORK_AT(flags5E0) |= 0x08000000;
    func_002C8EF8(&D_005FEC58);
}
