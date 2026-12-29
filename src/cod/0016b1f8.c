/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cShopPanel.h"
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
 * closed: buying a technique sets bit 0 (0x16B740), a reel sets bit 1 when slot 9 is not 0x1F
 * (0x16B768); step 3's OK and back clear it (0x16BBC4, 0x16BC34). */
__attribute__((section(".text.func_0016B1F8")))
void func_0016B1F8(ShopPanel *self, unsigned int num)
{
    switch (self->head.step) {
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
            if (self->ent[SHOP_ROW_NAME + self->cursor]->b8B == SHOP_COLOR_ON) {
                self->head.step = 2;
                SHOP_SE(MENU_SE_OK);
                self->gaugeLevel = CONFIRM_YES;
            }
        } else if (D_007474A0.trg & MENU_KEY_BACK) {
            SHOP_SE(MENU_SE_BACK);
            self->head.step = 4;
        }
        break;

    case 2:
        if (D_007474A0.rep & MENU_KEY_RIGHT) {
            SHOP_SE(MENU_SE_MOVE);
            self->gaugeLevel ^= 1;
        }
        if (D_007474A0.rep & MENU_KEY_LEFT) {
            SHOP_SE(MENU_SE_MOVE);
            self->gaugeLevel ^= 1;
        }
        if (D_007474A0.trg & MENU_KEY_OK) {
            SHOP_SE(MENU_SE_OK);
            self->head.step = 1;
            switch (D_003BD930->mode) {
            case 0:
                if (self->gaugeLevel == CONFIRM_YES) {
                    cCoreSave_subGold(&D_00569B70,
                                      self->ent[SHOP_ROW_PRICE + self->cursor]->number);
                    switch (self->kind) {
                    case SHOP_KIND_TECHNIQUE:
                        /* (int *): 002c9b78.c's three take the record index as int * */
                        func_002C9BB0((int *)&D_005FEC58,
                                      self->ent[SHOP_ROW_NUMBER + self->cursor]->number - 1, 1);
                        func_002C90A0(&D_005FEC58, 1);
                        func_002C9950(&D_005FEC58);
                        self->closed |= 1;
                        break;
                    case SHOP_KIND_REEL:
                        {
                            /* A local for retail's xori (0x16B758): with the call in the if,
                             * 2 words differ. */
                            int differs = cCoreSave_getReelSlot(&D_00569B70, 9) != 0x1F;

                            if (differs)
                                self->closed |= 2;
                        }
                        cCoreSave_setGodReel(&D_00569B70,
                                             D_0042AD58[self->rowReel[self->cursor]].reel);
                        break;
                    case SHOP_KIND_2:
                        cCoreSave_addStock(&D_00569B70,
                                           D_0042AB60[self->rowReel[self->cursor]].item, 1);
                        switch (D_0042AB60[self->rowReel[self->cursor]].item) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            cCoreSave_addVitalItem(&D_00569B70,
                                                   D_0042AB60[self->rowReel[self->cursor]].amount);
                            cCoreSave_updateVitalMax(&D_00569B70);
                            Getplayer()->hp = cCoreSave_getVitalMax(&D_00569B70);
                            break;
                        case 7:
                            cCoreSave_addVitalItem(&D_00569B70,
                                                   D_0042AB60[self->rowReel[self->cursor]].amount);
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
                                                     [self->rowReel[self->cursor]].amount);
                            break;
                        case 12:
                        case 13:
                        case 14:
                        case 15:
                            cCoreSave_addReelItem(&D_00569B70,
                                                  D_0042AB60[self->rowReel[self->cursor]].amount);
                            break;
                        case 16:
                            cCoreSave_addComboST(&D_00569B70,
                                                 D_0042AB60[self->rowReel[self->cursor]].amount);
                            func_002C9B78((int *)&D_005FEC58, 0x1A, 1); /* (int *): as above */
                            cCoreSave_setCombo(&D_00569B70, 0, 4, 0x1A, 0);
                            break;
                        case 17:
                            cCoreSave_addComboST(&D_00569B70,
                                                 D_0042AB60[self->rowReel[self->cursor]].amount);
                            func_002C9B78((int *)&D_005FEC58, 0x20, 1); /* (int *): as above */
                            cCoreSave_setCombo(&D_00569B70, 0, 5, 0x20, 0);
                            break;
                        }
                        break;
                    }
                }
                break;
            case 1:
                if (self->gaugeLevel == CONFIRM_YES) {
                    cCoreSave_addGold(&D_00569B70,
                                      self->ent[SHOP_ROW_PRICE + self->cursor]->number, 1);
                    if (self->kind == SHOP_KIND_TECHNIQUE) {
                        /* (int *): as above */
                        func_002C9BF8((int *)&D_005FEC58, self->scroll + self->cursor);
                        func_002C90A0(&D_005FEC58, 2);
                        func_002C9950(&D_005FEC58);
                        if (D_005FEC58.limit < self->scroll + SHOP_ROWS && self->scroll != 0)
                            self->scroll--;
                        {
                            /* One load of limit for both uses (0x16BA7C); without it, 674 for 672
                             * instructions. */
                            unsigned int limit = D_005FEC58.limit;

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
            self->head.step = 1;
        }
        break;

    case 3:
        if (D_007474A0.trg & MENU_KEY_RIGHT) {
            SHOP_SE(MENU_SE_MOVE);
            self->gaugeLevel ^= 1;
        }
        if (D_007474A0.trg & MENU_KEY_LEFT) {
            SHOP_SE(MENU_SE_MOVE);
            self->gaugeLevel ^= 1;
        }
        if (D_007474A0.trg & MENU_KEY_OK) {
            SHOP_SE(MENU_SE_OK);
            self->closed = 0;
            if (self->gaugeLevel == CONFIRM_YES) {
                switch (self->kind) {
                case SHOP_KIND_TECHNIQUE:
                    self->head.result = 1;
                    self->head.state = 0;
                    break;
                case SHOP_KIND_REEL:
                    self->head.state = 0;
                    self->head.result = 2;
                    break;
                }
            } else {
                self->head.step = 4;
            }
        } else if (D_007474A0.trg & MENU_KEY_BACK) {
            SHOP_SE(MENU_SE_BACK);
            self->closed = 0;
            if (self->gaugeLevel == CONFIRM_YES)
                self->gaugeLevel ^= 1;
            else
                self->head.step = 4;
        }
        break;
    }
}
