/* include/godhand/cSubScrShopMain.h - the skill shop's main sub-screen.
 *
 * cSubScrShopMain is retail's name (its type-info function func_0016C1E8
 * registers "15cSubScrShopMain"). An id display object (cIDObj head, id
 * resource "idskillshop") with a second display at 0xD0 and the combo input
 * display at 0x210. cSubScrShopMain_open opens it: it takes the sub-screen
 * camera and saves the player's rot in savedRot.
 *
 * func_001612C8 builds it in place inside cSubScr at 0xC40 (addiu at
 * 0x1613C0): the vtable D_0041FDF8 at 0x70, cIDBase at 0xD0 and 0x210, and
 * savedRot zeroed. cSubScr.unkEDC follows at 0xEDC, so the record is at most
 * 0x29C bytes; bought puts its end at 0x287 or later. Field names are ours,
 * taken from the methods that read and write them.
 */
#ifndef GODHAND_CSUBSCRSHOPMAIN_H
#define GODHAND_CSUBSCRSHOPMAIN_H

#include "godhand/cIDObj.h"
#include "godhand/cGameObj.h"
#include "godhand/cCamManager.h"

#define SHOP_ENT_NUM     19             /* entries of the main display */
#define SHOP_SUB_ENT_NUM 37             /* entries of subBase */
#define SHOP_INPUTS      5              /* combo inputs shown at once */
#define SHOP_ID_KIND     10             /* the shop's id set */
#define SHOP_ROWS        6              /* entries shown at once */

/* subEnt indexes; a row's entry is the base plus the row. */
#define SHOP_ROW_NAME    5              /* its b8B is the text colour (0x16A94C) */
#define SHOP_ROW_PRICE   11             /* (0x16A8D0) */
#define SHOP_ROW_NUMBER  24             /* scroll + row + 1 (0x16A5C4) */

#define SHOP_KIND_TECHNIQUE 0           /* draw step func_00169358 */
#define SHOP_KIND_REEL      1           /* draw step func_00169DF8 */
#define SHOP_KIND_ITEM      2           /* draw step func_0016A4D8 */

/* One god reel for sale (D_0042AD58), 0x14 bytes. */
typedef struct ShopReel {
    int reel;                           /* 0x00 god reel number (0x16B79C) */
    char unk04[0x10 - 0x4];
    signed char stage;                  /* 0x10 stage before the one to clear, -1 for none
                                         * (0x168CB0) */
    char unk11[3];
} ShopReel;
typedef char ShopReel_size_check[sizeof(ShopReel) == 0x14 ? 1 : -1];

/* One item for sale (D_0042AB60), 0x1C bytes. Fields as func_0016A4D8 reads them. */
typedef struct ShopItem {
    int item;                           /* 0x00 cCoreSave stock number (0x16B7DC) */
    int needItem;                       /* 0x04 stock number needed first, 0x21 for none
                                         * (0x16A6F8) */
    int msg;                            /* 0x08 name message (0x16A8A8) */
    int helpMsg;                        /* 0x0C (0x16AAF4) */
    int price;                          /* 0x10 (0x16A8D0) */
    int difficulty;                     /* 0x14 hidden above this game difficulty (0x16A6E0) */
    unsigned char amount;               /* 0x18 how much buying it adds (0x16B850) */
    signed char stage;                  /* 0x19 stage before the one to clear, -1 for none
                                         * (0x16A928) */
    char unk1A[2];
} ShopItem;
typedef char ShopItem_size_check[sizeof(ShopItem) == 0x1C ? 1 : -1];

#define SHOP_REELS       31
#define SHOP_ITEMS       18             /* (0x16A64C) */
extern ShopReel D_0042AD58[SHOP_REELS];
extern ShopItem D_0042AB60[SHOP_ITEMS];

typedef struct cSubScrShopMain {
    cIDObj obj;                         /* 0x000 */
    char unk74[0x80 - sizeof(cIDObj)];
    cIDBaseEnt *ent[SHOP_ENT_NUM];      /* 0x080 */
    char unkCC[0xD0 - 0xCC];
    cIDBaseObj subBase;                 /* 0x0D0 */
    char unk118[0x120 - 0x118];
    cIDBaseEnt *subEnt[SHOP_SUB_ENT_NUM]; /* 0x120 */
    signed char kind;                   /* 0x1B4 SHOP_KIND_* (lb at 0x16B6C0) */
    char unk1B5[3];
    int rowNo[SHOP_ROWS];               /* 0x1B8 table entry shown on each row: D_0042AD58 for
                                         * reels (0x16B78C), D_0042AB60 for items (0x16A868) */
    short scroll;                       /* 0x1D0 first entry shown */
    short cursor;                       /* 0x1D2 row the cursor is on */
    signed char answer;                 /* 0x1D4 the yes/no question's: 0 yes, 1 no (0x16B684) */
    char unk1D5[0x1D8 - 0x1D5];
    cGameObj *player;                   /* 0x1D8 */
    cGameObj *jacket;                   /* 0x1DC */
    struct cCamera *camera;             /* 0x1E0 the camera manager's subScr */
    char unk1E4[0x1F0 - 0x1E4];
    cVec savedRot;                      /* 0x1F0 the player's rot when the screen opened */
    char unk200[0x202 - 0x200];
    short reelNum;                      /* 0x202 reels on sale now (counted at 0x168CE8) */
    short itemNum;                      /* 0x204 items on sale now (counted at 0x168DFC) */
    char unk206[0x210 - 0x206];
    cIDBaseObj inputBase;               /* 0x210 entry 0 drawn once per shown input */
    char unk258[0x260 - 0x258];
    short inputTimer[SHOP_INPUTS];      /* 0x260 frames each shown input stays up */
    char unk26A[2];
    int input[SHOP_INPUTS];             /* 0x26C input shown in each slot */
    char unk280[0x282 - 0x280];
    short unk282;                       /* 0x282 */
    char unk284[0x286 - 0x284];
    unsigned char bought;               /* 0x286 bit 0: a technique, bit 1: a reel; cleared by
                                         * step 3 */
} cSubScrShopMain;

/* Input step of the three shop lists; num is the number of entries (0016b1f8.c). */
void func_0016B1F8(cSubScrShopMain *self, unsigned int num);
/* func_0016B1F8 on the reel list (0016b1f8.c). */
void func_0016BCA0(cSubScrShopMain *self);
/* func_0016B1F8 on the item list (0016b1f8.c). */
void func_0016BCC0(cSubScrShopMain *self);

typedef char cSubScrShopMain_subBase_check[(int)&((cSubScrShopMain *)0)->subBase == 0xD0 ? 1 : -1];
typedef char
    cSubScrShopMain_savedRot_check[(int)&((cSubScrShopMain *)0)->savedRot == 0x1F0 ? 1 : -1];
typedef char cSubScrShopMain_reelNum_check[(int)&((cSubScrShopMain *)0)->reelNum == 0x202 ? 1 : -1];
typedef char
    cSubScrShopMain_inputBase_check[(int)&((cSubScrShopMain *)0)->inputBase == 0x210 ? 1 : -1];
typedef char cSubScrShopMain_input_check[(int)&((cSubScrShopMain *)0)->input == 0x26C ? 1 : -1];
typedef char cSubScrShopMain_bought_check[(int)&((cSubScrShopMain *)0)->bought == 0x286 ? 1 : -1];

#endif
