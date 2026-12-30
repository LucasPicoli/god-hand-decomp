/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cSubScrShopMain.h"
#include "godhand/cSnd.h"
#include "godhand/cSubScr.h"
#include "godhand/gameWork.h"
#include "godhand/menuKey.h"
#include "godhand/player.h"

#define SHOP_COLOR_ON     6
#define CONFIRM_YES       0

#define SHOP_SE(no) cSnd_SeCall_2CB8A0(&D_005FEE00, 0, (no), -1, -1, 0, 0)

/* Input step of the shop panels (num is the number of entries in the list).
 * Step 1: up and down move the cursor and scroll, left and right page; OK on a lit entry (b8B is
 * SHOP_COLOR_ON) goes to step 2; back goes to step 4.
 * Step 2, yes/no: left or right toggles. OK returns to step 1 and, on yes, buys the entry
 * (mode 0) or, in mode 1, adds its price to the gold and, for a technique, removes it from the
 * list; other modes and a no do nothing. Back returns to step 1.
 * Step 3, a second yes/no on leaving: OK with yes sets result and state for a technique or reel
 * panel (another kind stays in step 3), with no goes to step 4; back moves yes to no, else goes
 * to step 4.
 * bought: buying a technique sets bit 0 (0x16B740), a reel sets bit 1 when slot 9 is not 0x1F
 * (0x16B768); step 3's OK and back clear it (0x16BBC4, 0x16BC34). */
#define SHOP_REEL_NONE 0x1F             /* an empty god reel slot */

/* 1 when god reel slot holds a reel. A helper is our guess: retail builds the compare as a value
 * (xori at 0x16B758) before it branches on it. */
static __inline__ int reelSlotFilled(int slot)
{
    return cCoreSave_getReelSlot(&D_00569B70, slot) != SHOP_REEL_NONE;
}

__attribute__((section(".text.func_0016B1F8")))
void func_0016B1F8(cSubScrShopMain *self, unsigned int num)
{
    switch (self->obj.step) {
    case 1:
        if (D_007474A0.rep & MENU_KEY_DOWN) {
            SHOP_SE(MENU_SE_MOVE);
            if (++self->cursor >= SHOP_ROWS) {
                self->cursor = SHOP_ROWS - 1;
                self->scroll++;
                if (num < self->scroll + SHOP_ROWS) {
                    self->cursor = 0;
                    self->scroll = 0;
                }
            }
            if (self->cursor >= num) {
                self->cursor = 0;
                self->scroll = 0;
            }
        } else if (D_007474A0.rep & MENU_KEY_UP) {
            SHOP_SE(MENU_SE_MOVE);
            if (--self->cursor < 0) {
                self->cursor = 0;
                if (--self->scroll < 0) {
                    self->cursor = SHOP_ROWS - 1;
                    self->scroll = num - SHOP_ROWS;
                }
            }
            if (self->cursor >= num) {
                if (num == 0)
                    self->cursor = 0;
                else
                    self->cursor = num - 1;
                self->scroll = 0;
            }
        } else if (D_007474A0.rep & MENU_KEY_RIGHT) {
            SHOP_SE(MENU_SE_MOVE);
            self->scroll += SHOP_ROWS;
            if (num < self->scroll + SHOP_ROWS) {
                if (self->cursor != SHOP_ROWS - 1 && self->scroll != num - SHOP_ROWS) {
                    self->cursor = SHOP_ROWS - 1;
                    self->scroll = num - SHOP_ROWS;
                } else if (num < self->scroll + SHOP_ROWS) {
                    self->cursor = 0;
                    self->scroll = 0;
                }
            }
            if (self->cursor >= num) {
                self->cursor = 0;
                self->scroll = 0;
            }
        } else if (D_007474A0.rep & MENU_KEY_LEFT) {
            SHOP_SE(MENU_SE_MOVE);
            self->scroll -= SHOP_ROWS;
            if (self->scroll < 0) {
                if (self->cursor != 0) {
                    self->cursor = 0;
                    self->scroll = 0;
                } else {
                    self->cursor = SHOP_ROWS - 1;
                    self->scroll = num - SHOP_ROWS;
                }
            }
            if (self->cursor >= num) {
                if (num == 0)
                    self->cursor = 0;
                else
                    self->cursor = num - 1;
                self->scroll = 0;
            }
        } else if (D_007474A0.trg & MENU_KEY_OK) {
            if (self->subEnt[SHOP_ROW_NAME + self->cursor]->b8B == SHOP_COLOR_ON) {
                self->obj.step = 2;
                SHOP_SE(MENU_SE_OK);
                self->answer = CONFIRM_YES;
            }
        } else if (D_007474A0.trg & MENU_KEY_BACK) {
            SHOP_SE(MENU_SE_BACK);
            self->obj.step = 4;
        }
        break;

    case 2:
        if (D_007474A0.rep & MENU_KEY_RIGHT) {
            SHOP_SE(MENU_SE_MOVE);
            self->answer ^= 1;
        }
        if (D_007474A0.rep & MENU_KEY_LEFT) {
            SHOP_SE(MENU_SE_MOVE);
            self->answer ^= 1;
        }
        if (D_007474A0.trg & MENU_KEY_OK) {
            SHOP_SE(MENU_SE_OK);
            self->obj.step = 1;
            switch (D_003BD930->mode) {
            case 0:
                if (self->answer == CONFIRM_YES) {
                    cCoreSave_subGold(&D_00569B70,
                                      self->subEnt[SHOP_ROW_PRICE + self->cursor]->number);
                    switch (self->kind) {
                    case SHOP_KIND_TECHNIQUE:
                        func_002C9BB0(&D_005FEC58,
                                      self->subEnt[SHOP_ROW_NUMBER + self->cursor]->number - 1, 1);
                        func_002C90A0(&D_005FEC58, 1);
                        func_002C9950(&D_005FEC58);
                        self->bought |= 1;
                        break;
                    case SHOP_KIND_REEL:
                        if (reelSlotFilled(9))
                            self->bought |= 2;
                        cCoreSave_setGodReel(&D_00569B70,
                                             D_0042AD58[self->rowNo[self->cursor]].reel);
                        break;
                    case SHOP_KIND_ITEM:
                        cCoreSave_addStock(&D_00569B70,
                                           D_0042AB60[self->rowNo[self->cursor]].item, 1);
                        switch (D_0042AB60[self->rowNo[self->cursor]].item) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            cCoreSave_addVitalItem(&D_00569B70,
                                                   D_0042AB60[self->rowNo[self->cursor]].amount);
                            cCoreSave_updateVitalMax(&D_00569B70);
                            Getplayer()->hp = cCoreSave_getVitalMax(&D_00569B70);
                            break;
                        case 7:
                            cCoreSave_addVitalItem(&D_00569B70,
                                                   D_0042AB60[self->rowNo[self->cursor]].amount);
                            cCoreSave_addTensionItem(&D_00569B70, 1);
                            cCoreSave_updateVitalMax(&D_00569B70);
                            Getplayer()->hp = cCoreSave_getVitalMax(&D_00569B70);
                            break;
                        case 8:
                        case 9:
                        case 10:
                        case 11:
                            cCoreSave_addTensionItem(&D_00569B70,
                                                     D_0042AB60
                                                     [self->rowNo[self->cursor]].amount);
                            break;
                        case 12:
                        case 13:
                        case 14:
                        case 15:
                            cCoreSave_addReelItem(&D_00569B70,
                                                  D_0042AB60[self->rowNo[self->cursor]].amount);
                            break;
                        case 16:
                            cCoreSave_addComboST(&D_00569B70,
                                                 D_0042AB60[self->rowNo[self->cursor]].amount);
                            func_002C9B78(&D_005FEC58, 0x1A, 1);
                            cCoreSave_setCombo(&D_00569B70, 0, 4, 0x1A, 0);
                            break;
                        case 17:
                            cCoreSave_addComboST(&D_00569B70,
                                                 D_0042AB60[self->rowNo[self->cursor]].amount);
                            func_002C9B78(&D_005FEC58, 0x20, 1);
                            cCoreSave_setCombo(&D_00569B70, 0, 5, 0x20, 0);
                            break;
                        }
                        break;
                    }
                }
                break;
            case 1:
                if (self->answer == CONFIRM_YES) {
                    cCoreSave_addGold(&D_00569B70,
                                      self->subEnt[SHOP_ROW_PRICE + self->cursor]->number, 1);
                    if (self->kind == SHOP_KIND_TECHNIQUE) {
                       
                        func_002C9BF8(&D_005FEC58, self->scroll + self->cursor);
                        func_002C90A0(&D_005FEC58, 2);
                        func_002C9950(&D_005FEC58);
                        if (cRecordIndex_getLimit(&D_005FEC58) < self->scroll + SHOP_ROWS
                            && self->scroll != 0)
                            self->scroll--;
                        {
                            /* One load of limit for both uses (0x16BA7C); without it, 674 for 672
                             * instructions. */
                            unsigned int limit = cRecordIndex_getLimit(&D_005FEC58);

                            if (self->cursor >= limit) {
                                self->cursor = limit - 1;
                                if (self->cursor < 0)
                                    self->cursor = 0;
                                self->scroll = 0;
                            }
                        }
                    }
                }
                break;
            }
        }
        if (D_007474A0.trg & MENU_KEY_BACK) {
            SHOP_SE(MENU_SE_BACK);
            self->obj.step = 1;
        }
        break;

    case 3:
        if (D_007474A0.trg & MENU_KEY_RIGHT) {
            SHOP_SE(MENU_SE_MOVE);
            self->answer ^= 1;
        }
        if (D_007474A0.trg & MENU_KEY_LEFT) {
            SHOP_SE(MENU_SE_MOVE);
            self->answer ^= 1;
        }
        if (D_007474A0.trg & MENU_KEY_OK) {
            SHOP_SE(MENU_SE_OK);
            self->bought = 0;
            if (self->answer == CONFIRM_YES) {
                switch (self->kind) {
                case SHOP_KIND_TECHNIQUE:
                    self->obj.result = 1;
                    self->obj.state = 0;
                    break;
                case SHOP_KIND_REEL:
                    self->obj.state = 0;
                    self->obj.result = 2;
                    break;
                }
            } else {
                self->obj.step = 4;
            }
        } else if (D_007474A0.trg & MENU_KEY_BACK) {
            SHOP_SE(MENU_SE_BACK);
            self->bought = 0;
            if (self->answer == CONFIRM_YES)
                self->answer ^= 1;
            else
                self->obj.step = 4;
        }
        break;
    }
}

/* Input step of the reel list. */
__attribute__((section(".text.func_0016BCA0")))
void func_0016BCA0(cSubScrShopMain *self)
{
    func_0016B1F8(self, self->reelNum);
}

/* Input step of the item list. */
__attribute__((section(".text.func_0016BCC0")))
void func_0016BCC0(cSubScrShopMain *self)
{
    func_0016B1F8(self, self->itemNum);
}
